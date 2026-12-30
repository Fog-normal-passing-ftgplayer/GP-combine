#include "addons/wireless_receiver.h"
#include "addons/nrf24.h"
#include "inputmodes.h"
#include "NeoPico.h"
#include "storagemanager.h"
#include "gamepad.h"
#include "system.h"
#include "tusb.h"
#include "hardware/spi.h"
#include "hardware/gpio.h"
#include "version.h"
#include <cstdio>

NRF24 radio;

#if WIRELESS_RX_RGB_LED_PIN >= 0
static NeoPico rxNeo;
static uint32_t rxNeoFrame[100] = {0};

static void rxNeoSetColor(uint8_t r, uint8_t g, uint8_t b) {
    rxNeoFrame[0] = ((uint32_t)g << 16) | ((uint32_t)r << 8) | b;
    rxNeo.SetFrame(rxNeoFrame);
    rxNeo.Show();
}
#endif

bool WirelessReceiverAddon::available() {
    return WIRELESS_RECEIVER_ENABLED;
}

// 把接收器版本写进 ACK 载荷；ACK 发出后 FIFO 就空了，收到包要再补一次
static void pushAckVersion() {
    static uint8_t maj = 0, min = 0, pat = 0;
    static bool parsed = false;
    if (!parsed) {
        parsed = true;
        sscanf(GP2040VERSION, "%hhu.%hhu.%hhu", &maj, &min, &pat);
    }
    uint8_t ack[4] = {maj, min, pat, 0xA5};
    radio.writeAckPayload(ack, sizeof(ack));
}

void WirelessReceiverAddon::setup() {
    // SPI0 pins for the radio
    gpio_set_function(WIRELESS_RX_SCK_PIN, GPIO_FUNC_SPI);
    gpio_set_function(WIRELESS_RX_MOSI_PIN, GPIO_FUNC_SPI);
    gpio_set_function(WIRELESS_RX_MISO_PIN, GPIO_FUNC_SPI);
    radio.begin(spi0, WIRELESS_RX_CSN_PIN, WIRELESS_RX_CE_PIN);

    paired = Storage::getInstance().getGamepadOptions().wirelessPaired;
    rxButtons = 0;
    rxDpad = 0;
    rxlx = GAMEPAD_JOYSTICK_MID; rxly = GAMEPAD_JOYSTICK_MID;
    rxrx = GAMEPAD_JOYSTICK_MID; rxry = GAMEPAD_JOYSTICK_MID;
    rxlt = 0; rxrt = 0;
    lastPacketTime = 0;
    lastRadioReinit = 0;
    pendingMode = 0;
    pendingModeCount = 0;
    lastSeq = 0;
    haveSeq = false;
    rxPackets = 0;
    lostPackets = 0;
    dupPackets = 0;
    bootselCount = 0;
    // 注意：这里**不能**调 tud_disconnect()。addon setup 跑在 tud_init() 之前，
    // 而 RP2040 的 dcd_disconnect() 会读写还处于复位状态的 usb_hw（硬件置位/清零别名
    // 是读-改-写），总线会直接锁死 → 整机黑屏、USB 完全不出现。改到 preprocess() 里做。
    usbHidden = false;
radio.startListening();
    // ACK 载荷 = 接收器版本号（ESP32 的关于页用）：major/minor/patch + 0xA5 标记
    pushAckVersion();

#if WIRELESS_RX_RGB_LED_PIN >= 0
    // RP2040-Zero 板载 WS2812 状态灯（pio1 空闲）
    rxNeo.Setup(WIRELESS_RX_RGB_LED_PIN, 1, LED_FORMAT_GRB, pio1, 0);
    rxNeo.Off();
    // 开机三闪：证明"固件是 Zero 版 + 状态灯可用"，闪完才进入状态显示
    for (int i = 0; i < 3; i++) {
        rxNeoSetColor(80, 80, 80);
        sleep_ms(80);
        rxNeo.Off();
        sleep_ms(120);
    }
#else
    gpio_init(WIRELESS_RX_LED_PIN);
    gpio_set_dir(WIRELESS_RX_LED_PIN, GPIO_OUT);
    gpio_put(WIRELESS_RX_LED_PIN, 0);
    for (int i = 0; i < 3; i++) {
        gpio_put(WIRELESS_RX_LED_PIN, 1);
        sleep_ms(80);
        gpio_put(WIRELESS_RX_LED_PIN, 0);
        sleep_ms(120);
    }
#endif
    lastLedToggle = 0;
    ledOn = false;
}

void WirelessReceiverAddon::handlePacket(const uint8_t *pkt) {
    uint8_t mode = pkt[0];
    uint8_t seq = pkt[1];
    GamepadOptions &opts = Storage::getInstance().getGamepadOptions();

    // 0xFE = 控制命令（当前只有「重启进 USB BOOTSEL」）。
    // magic "BOOT" + 连续 3 包才执行，避免空中的杂包误触发；
    // System::reboot(BootMode::USB) 会在下次启动时走 reset_usb_boot()，
    // PC 上出现 RPI-RP2 盘，直接拖 UF2 即可。
    if (mode == 0xFE) {
        if (pkt[2] == 'B' && pkt[3] == 'O' && pkt[4] == 'O' && pkt[5] == 'T') {
            // 命令包也占一个 seq，记下来，免得重启/继续时把这段算成丢包
            lastSeq = seq;
            haveSeq = true;
            if (bootselCount < 3) bootselCount++;
            if (bootselCount >= 3) {
                System::reboot(System::BootMode::USB);
            }
        }
        return;
    }
    bootselCount = 0;

    // 模式合法性校验：非法值（空中干扰/异常包）绝不能存进配置，否则重启后卡死。
    // 不能写死数值上限：v0.8.0 上游新增了 SINPUT(17) / SWITCH2_PRO(19)，旧写法
    // `mode > 16` 会把这两个合法模式当杂包整包丢弃 —— 接收端永远确认不了模式，
    // 既不配对也不切模式，表现就是连不上/断连。是否合法以上游 InputMode 属性表
    // 为准：以后枚举再加模式自动放行，reserved 的编号（16/18）自动挡掉。
    if (mode != 0xFF && inputModeAttributes((InputMode)mode) == nullptr) {
        return;
    }

    // 包序号去重（发送端每发一包 seq++）：
    // nRF24 的 auto-ACK 重传可能把同一包投递两次，状态完全一样，丢掉即可；
    // 不丢的话它会重复推进下面的模式确认计数。
    // d > 0 的跳变 = 中间有包没送到（MAX_RT），累计到 lostPackets；
    // d < 0 只可能是发送端重启/序号回绕，直接接受，不算丢包。
    if (haveSeq) {
        int8_t d = (int8_t)(seq - lastSeq);
        if (d == 0) {
            dupPackets++;
            lastPacketTime = to_ms_since_boot(get_absolute_time());
            return;
        }
        if (d > 0) lostPackets += (uint8_t)(d - 1);
    }
    lastSeq = seq;
    haveSeq = true;
    rxPackets++;
    lastPacketTime = to_ms_since_boot(get_absolute_time());

    // 0xFF = 发送端还没拿到 Pico 的真实输入模式：不配对、不切模式，只缓存输入
    if (mode == 0xFF) {
        rxButtons = pkt[2] | ((uint16_t)pkt[3] << 8);
        rxDpad = pkt[4];
        rxlx = pkt[5] | ((uint16_t)pkt[6] << 8);
        rxly = pkt[7] | ((uint16_t)pkt[8] << 8);
        rxrx = pkt[9] | ((uint16_t)pkt[10] << 8);
        rxry = pkt[11] | ((uint16_t)pkt[12] << 8);
        rxlt = pkt[13];
        rxrt = pkt[14];
        return;
    }

    // 配对 / 切模式都要写 flash + 重启。链路抖一下就可能收到一个模式字节不对的包，
    // 收到就立刻重启会让手柄在 PC 上反复消失/出现（时连时断），所以两种动作都要求
    // 连续 WIRELESS_MODE_CONFIRM_PACKETS 个包报同一个模式才真的执行。
    if (!paired || mode != (uint8_t)opts.inputMode) {
        if (mode == pendingMode) {
            if (pendingModeCount < WIRELESS_MODE_CONFIRM_PACKETS) pendingModeCount++;
        } else {
            pendingMode = mode;
            pendingModeCount = 1;
        }
        if (pendingModeCount >= WIRELESS_MODE_CONFIRM_PACKETS) {
            if (!paired) {
                // first valid packet: pair, remember the mode, reboot into it
                opts.wirelessPaired = true;
                paired = true;
            }
            // sender switched input mode: reboot into the new mode
            opts.inputMode = (InputMode)mode;
            Storage::getInstance().save(true);
            sleep_ms(400); // let the deferred flash write finish
            System::reboot(System::BootMode::DEFAULT);
        }
        return;
    }
    pendingModeCount = 0; // 模式一致：清掉待确认计数

    // cache the received state
    rxButtons = pkt[2] | ((uint16_t)pkt[3] << 8);
    rxDpad = pkt[4];
    rxlx = pkt[5] | ((uint16_t)pkt[6] << 8);
    rxly = pkt[7] | ((uint16_t)pkt[8] << 8);
    rxrx = pkt[9] | ((uint16_t)pkt[10] << 8);
    rxry = pkt[11] | ((uint16_t)pkt[12] << 8);
    rxlt = pkt[13];
    rxrt = pkt[14];
}

void WirelessReceiverAddon::preprocess() {
    // 关键：addon 的 preprocess()/process() 在 GP2040::setup() 里
    // （getButtonMappedBootAction）就会被调用一次，而那一次早于
    // main.cpp 的 multicore_launch_core1() 和 run() 里的 tud_init()：
    //   * 碰 usb_hw（tud_disconnect）会锁死 APB 总线
    //   * 走配对 → save(true) → 50ms 后定时刷 flash → multicore_lockout 等 core1
    //     → core1 还没启动，永久卡死（整机黑屏 + USB 消失）
    // tud_inited() 为真 = 主循环已经跑起来，这一整套才是安全的。
    if (!tud_inited()) {
        return;
    }
    // 未配对时藏掉 USB 身份。注意 preprocess() 在 GP2040::setup() 的
    // getButtonMappedBootAction() 里也会被调用一次，那次早于 tud_init()——
    // 此时碰 usb_hw（dcd_disconnect 读写的是处于复位的 USB 控制器）会锁死总线，
    // 表现为整机黑屏 + USB 完全不出现。必须等 tud_inited() 之后再调。
    if (!paired && !usbHidden && tud_inited()) {
        usbHidden = true;
        tud_disconnect();
    }
    uint8_t pkt[NRF24_PAYLOAD];
    bool got = false;
    while (radio.readPacket(pkt)) {
        got = true;
        handlePacket(pkt);
        pushAckVersion();   // ACK 载荷被上一个 ACK 用掉了，补一份给下个包
    }
    // 看门狗：长时间无包则重新初始化射频，自动恢复卡死
    uint32_t now = to_ms_since_boot(get_absolute_time());
    if (!got && now - lastPacketTime > 1000 && now - lastRadioReinit > 3000) {
        lastRadioReinit = now;
        radio.begin(spi0, WIRELESS_RX_CSN_PIN, WIRELESS_RX_CE_PIN);
        radio.startListening();
        haveSeq = false;   // 重 init 后不要拿旧序号算丢包
    }
    // gamepad->read() clears the state every frame, so re-inject the cached
    // state each preprocess; release everything after 1000ms without a packet
    if (paired && now - lastPacketTime < 1000) {
        Gamepad *g = Storage::getInstance().GetGamepad();
        g->state.buttons = rxButtons;
        g->state.dpad = rxDpad;
        g->state.lx = rxlx;
        g->state.ly = rxly;
        g->state.rx = rxrx;
        g->state.ry = rxry;
        g->state.lt = rxlt;
        g->state.rt = rxrt;
    }
}

void WirelessReceiverAddon::process() {
    uint32_t now = to_ms_since_boot(get_absolute_time());
#if WIRELESS_RX_RGB_LED_PIN >= 0
    bool packetsRecent = (now - lastPacketTime) < 1000;
    if (now - lastLedToggle >= (paired ? 5000 : 300)) {
        lastLedToggle = now;
        if (paired) {
            rxNeoSetColor(0, 200, 0);      // 已配对：绿色常亮
        } else {
            ledOn = !ledOn;
            if (ledOn) {
                // 蓝色闪 = 收得到包但发送端一直在发 0xFF（没拿到 Pico 输入模式）
                // 红色闪 = 一个包都收不到（射频/供电/接线）
                rxNeoSetColor(packetsRecent ? 0 : 200, 0, packetsRecent ? 200 : 0);
            } else {
                rxNeo.Off();
            }
        }
    }
#else
    if (now - lastLedToggle >= (paired ? 5000 : 300)) {
        lastLedToggle = now;
        ledOn = !ledOn;
        gpio_put(WIRELESS_RX_LED_PIN, paired ? 1 : ledOn);
    }
#endif
}
