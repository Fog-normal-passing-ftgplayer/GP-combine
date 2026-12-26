#pragma once
// GP-Fusion 用户按键布局 — 由 GP-Combine 配置助手自动生成，请勿手改。
#include "menu.h"

#define USER_LAYOUT 1
#define USER_SHOW_LEVER 1

static const LayoutBtn USER_MOVE[] = {
  {0x00000004, 35, 55, 20, "L", 1, 0},
  {0x00000002, 72, 55, 20, "D", 1, 0},
  {0x00000008, 109, 81, 20, "R", 1, 0},
  {0x00000001, 127, 135, 20, "U", 1, 0},
};

static const LayoutBtn USER_CLUSTER[] = {
  {0x00000004, 147, 60, 20, "B3", 0, 0},
  {0x00000008, 195, 45, 20, "B4", 0, 0},
  {0x00000020, 243, 45, 20, "R1", 0, 0},
  {0x00000010, 285, 60, 20, "L1", 0, 0},
  {0x00000001, 147, 108, 20, "B1", 0, 0},
  {0x00000002, 195, 93, 20, "B2", 0, 0},
  {0x00000080, 243, 93, 20, "R2", 0, 0},
  {0x00000040, 285, 108, 20, "L2", 0, 0},
  {0x00000100, 162, 146, 13, "S1", 0, 0},
};

#define USER_LEVER_X 71
#define USER_LEVER_Y 87
#define USER_LEVER_RING 25
#define USER_LEVER_KNOB 10

// 状态栏元素位置（逻辑坐标；wifi 用的是圆心，和固件 drawMiniWireless 一致）
#define USER_STATUS_TEXT_X 71
#define USER_STATUS_TEXT_Y 1
#define USER_STATUS_BATT_X 3
#define USER_STATUS_BATT_Y 3
#define USER_STATUS_WIFI_X 35
#define USER_STATUS_WIFI_Y 12
