#pragma once
// GP-COMBINE ARCADE BOOT — 5s, orange, 5x7 pixel font, shared by 240/170/172.
// Ported from /home/bit/startup.txt (320x180 reference).
#include <math.h>
#include <stdio.h>
#include <string.h>

static const char BOOT_FONT_CHARS[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-+!.: v";
static const uint8_t BOOT_FONT_ROWS = 7;
static const uint8_t BOOT_FONT_W = 5;
static const uint8_t BOOT_FONT[][BOOT_FONT_ROWS] = {
  {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}, // A
  {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}, // B
  {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}, // C
  {0x1E,0x11,0x11,0x11,0x11,0x11,0x1E}, // D
  {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}, // E
  {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}, // F
  {0x0E,0x11,0x10,0x17,0x11,0x11,0x0E}, // G
  {0x11,0x11,0x11,0x1F,0x11,0x11,0x11}, // H
  {0x1F,0x04,0x04,0x04,0x04,0x04,0x1F}, // I
  {0x07,0x02,0x02,0x02,0x02,0x12,0x0C}, // J
  {0x11,0x12,0x14,0x18,0x14,0x12,0x11}, // K
  {0x10,0x10,0x10,0x10,0x10,0x10,0x1F}, // L
  {0x11,0x1B,0x15,0x15,0x11,0x11,0x11}, // M
  {0x11,0x19,0x15,0x15,0x13,0x11,0x11}, // N
  {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}, // O
  {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}, // P
  {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}, // Q
  {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}, // R
  {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}, // S
  {0x1F,0x04,0x04,0x04,0x04,0x04,0x04}, // T
  {0x11,0x11,0x11,0x11,0x11,0x11,0x0E}, // U
  {0x11,0x11,0x11,0x11,0x11,0x0A,0x04}, // V
  {0x11,0x11,0x11,0x15,0x15,0x1B,0x11}, // W
  {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}, // X
  {0x11,0x11,0x0A,0x04,0x04,0x04,0x04}, // Y
  {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}, // Z
  {0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}, // 0
  {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}, // 1
  {0x0E,0x11,0x01,0x02,0x04,0x08,0x1F}, // 2
  {0x1E,0x01,0x01,0x0E,0x01,0x01,0x1E}, // 3
  {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}, // 4
  {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}, // 5
  {0x0E,0x10,0x10,0x1E,0x11,0x11,0x0E}, // 6
  {0x1F,0x01,0x02,0x04,0x04,0x04,0x04}, // 7
  {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}, // 8
  {0x0E,0x11,0x11,0x0F,0x01,0x01,0x0E}, // 9
  {0x00,0x00,0x00,0x1F,0x00,0x00,0x00}, // -
  {0x00,0x04,0x04,0x1F,0x04,0x04,0x00}, // +
  {0x04,0x04,0x04,0x04,0x04,0x00,0x04}, // !
  {0x00,0x00,0x00,0x00,0x00,0x00,0x04}, // .
  {0x00,0x04,0x04,0x00,0x04,0x04,0x00}, // :
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00}, // space
  {0x00,0x00,0x11,0x11,0x11,0x0A,0x04}, // v (lowercase)
};

#define BOOT_VW 320
#define BOOT_VH 180
#define BOOT_LOGO_TEXT "GP-COMBINE"
#ifndef SCR_W
#  define SCR_W 240
#endif
#ifndef SCR_H
#  define SCR_H 135
#endif

#if (SCR_W == 240)
#  define BOOT_XS_NUM 3
#  define BOOT_XS_DEN 4
#  define BOOT_LOGO_SCALE 3
#  define BOOT_Y_OFF 0
#else
#  define BOOT_XS_NUM 1
#  define BOOT_XS_DEN 1
#  define BOOT_LOGO_SCALE 4
#  define BOOT_Y_OFF ((SCR_H - BOOT_VH) / 2)
#endif

#define BOOT_AMBER      RGB565(255, 180, 0)
#define BOOT_REDORANGE  RGB565(255, 70, 0)
#define BOOT_PALE       RGB565(255, 210, 130)
#define BOOT_WHITE      RGB565(255, 240, 220)
#define BOOT_DIM        RGB565(160, 105, 55)
#define BOOT_DARK       RGB565(10, 6, 2)

static int bootShakeX = 0, bootShakeY = 0;

static inline int bootVX(int x) { return (x * BOOT_XS_NUM) / BOOT_XS_DEN; }
static inline int bootVY(int y) { return (y * BOOT_XS_NUM) / BOOT_XS_DEN + BOOT_Y_OFF; }
static inline void bootSet(int x, int y, uint16_t c) { lfbSet(x + bootShakeX, y + bootShakeY, c); }
static inline void bootRect(int x, int y, int w, int h, uint16_t c) { lfbRect(x + bootShakeX, y + bootShakeY, w, h, c); }

static inline uint16_t bootMix(uint16_t dst, uint16_t src, uint8_t a) {
  int ar = (dst >> 11) & 31, ag = (dst >> 5) & 63, ab = dst & 31;
  int br = (src >> 11) & 31, bg = (src >> 5) & 63, bb = src & 31;
  ar += ((br - ar) * a) / 255;
  ag += ((bg - ag) * a) / 255;
  ab += ((bb - ab) * a) / 255;
  return (uint16_t)((ar << 11) | (ag << 5) | ab);
}
static inline void bootBlendPixel(int x, int y, uint16_t c, uint8_t a) {
  if (x < 0 || x >= SCR_W || y < 0 || y >= SCR_H) return;
  lfb[y * SCR_W + x] = bootMix(lfb[y * SCR_W + x], c, a);
}
static void bootBlendAll(uint16_t c, uint8_t a) {
  int n = SCR_W * SCR_H;
  for (int i = 0; i < n; i++) lfb[i] = bootMix(lfb[i], c, a);
}

// ---- 5x7 pixel font ----
static int bootFontIdx(char c) {
  const char *p = strchr(BOOT_FONT_CHARS, c);
  return p ? (int)(p - BOOT_FONT_CHARS) : 41;
}
static int bootTextW(const char *s, int scale) {
  return (int)strlen(s) * (BOOT_FONT_W + 1) * scale - scale;
}
static void bootGlyph(int x, int y, char c, int scale, uint16_t color) {
  const uint8_t *g = BOOT_FONT[bootFontIdx(c)];
  for (int r = 0; r < BOOT_FONT_ROWS; r++) {
    uint8_t bits = g[r];
    for (int col = 0; col < BOOT_FONT_W; col++) {
      if (bits & (1 << (BOOT_FONT_W - 1 - col))) {
        for (int dy = 0; dy < scale; dy++)
          for (int dx = 0; dx < scale; dx++)
            bootSet(x + col * scale + dx, y + r * scale + dy, color);
      }
    }
  }
}
static void bootGlyphGlow(int x, int y, char c, int scale, uint16_t color, uint16_t glow) {
  bootGlyph(x - scale, y, c, scale, glow);
  bootGlyph(x + scale, y, c, scale, glow);
  bootGlyph(x, y - scale, c, scale, glow);
  bootGlyph(x, y + scale, c, scale, glow);
  bootGlyph(x, y, c, scale, color);
}
static void bootText(int x, int y, const char *s, int scale, uint16_t color) {
  while (*s) {
    bootGlyph(x, y, *s++, scale, color);
    x += (BOOT_FONT_W + 1) * scale;
  }
}
static void bootTextCentered(int cx, int y, const char *s, int scale, uint16_t color) {
  bootText(cx - bootTextW(s, scale) / 2, y, s, scale, color);
}

// ---- pixel primitives (virtual 320x180 coords) ----
static void bootVCircle(int cx, int cy, int r, uint16_t c) {
  if (r <= 0) return;
  int ncx = bootVX(cx), ncy = bootVY(cy);
  int nr = (r * BOOT_XS_NUM + BOOT_XS_DEN - 1) / BOOT_XS_DEN;
  if (nr < 1) nr = 1;
  for (int y = -nr; y <= nr; y++) {
    float dy = (float)y + 0.5f;
    float d2 = (float)nr * nr - dy * dy;
    if (d2 <= 0) continue;
    int w = (int)sqrtf(d2);
    bootRect(ncx - w, ncy + y, w * 2, 1, c);
  }
}
static void bootVEllipse(int cx, int cy, int rx, int ry, uint16_t c) {
  if (rx <= 0 || ry <= 0) return;
  int ncx = bootVX(cx), ncy = bootVY(cy);
  int nrx = (rx * BOOT_XS_NUM + BOOT_XS_DEN - 1) / BOOT_XS_DEN;
  int nry = (ry * BOOT_XS_NUM + BOOT_XS_DEN - 1) / BOOT_XS_DEN;
  if (nrx < 1) nrx = 1;
  if (nry < 1) nry = 1;
  for (int y = -nry; y <= nry; y++) {
    float dy = ((float)y + 0.5f) / nry;
    float d = 1.0f - dy * dy;
    if (d <= 0) continue;
    int w = (int)(nrx * sqrtf(d));
    bootRect(ncx - w, ncy + y, w * 2, 1, c);
  }
}
static void bootVRing(int cx, int cy, int r, int th, uint16_t c) {
  if (r <= 1) return;
  int ncx = bootVX(cx), ncy = bootVY(cy);
  int nr = (r * BOOT_XS_NUM + BOOT_XS_DEN - 1) / BOOT_XS_DEN;
  int nth = (th * BOOT_XS_NUM + BOOT_XS_DEN - 1) / BOOT_XS_DEN;
  if (nr < 2) return;
  if (nth < 1) nth = 1;
  int r1 = nr - nth; if (r1 < 0) r1 = 0;
  for (int y = -nr; y <= nr; y++) {
    float dy = (float)y + 0.5f;
    float d2 = (float)nr * nr - dy * dy;
    if (d2 <= 0) continue;
    float w2f = sqrtf(d2);
    int xa2 = ncx - (int)w2f, xb2 = ncx + (int)w2f;
    float d1 = (float)r1 * r1 - dy * dy;
    if (d1 > 0) {
      int w1 = (int)sqrtf(d1);
      int xa1 = ncx - w1, xb1 = ncx + w1;
      if (xa1 > xa2) bootRect(xa2, ncy + y, xa1 - xa2, 1, c);
      if (xb2 > xb1) bootRect(xb1, ncy + y, xb2 - xb1, 1, c);
    } else {
      bootRect(xa2, ncy + y, xb2 - xa2, 1, c);
    }
  }
}

// ---- background: dark radial orange + deterministic stars ----
static uint32_t bootHash(uint32_t x) {
  x ^= x >> 16;
  x *= 0x7feb352dU;
  x ^= x >> 15;
  x *= 0x846ca68bU;
  x ^= x >> 16;
  return x;
}
static void bootSetShake(float t) {
  float amp = 0.0f;
  if (t > 0.20f && t < 0.90f) {
    float p = (t - 0.20f) / 0.70f;
    amp = 1.6f * p * p * p;
  }
  if (t >= 0.90f) {
    float p = (t - 0.90f) / 0.48f;
    if (p < 1.0f) amp = 7.5f * (1.0f - p) * (1.0f - p);
  }
  if (t > 1.05f && t < 2.70f) {
    float a = 0.6f;
    if (a > amp) amp = a;
  }
  if (amp <= 0.01f) { bootShakeX = bootShakeY = 0; return; }
  bootShakeX = (int)roundf(sinf(t * 97.3f) * sinf(t * 53.1f) * amp);
  bootShakeY = (int)roundf(sinf(t * 83.7f) * sinf(t * 41.3f) * amp);
}
static void bootBackground(float t) {
  const uint16_t starCol = RGB565(255, 190, 120);
  for (int vy = 0; vy < BOOT_VH; vy++) {
    float dy = ((vy + 0.5f) / BOOT_VH) * 2.0f - 1.0f;
    int ny = bootVY(vy);
    for (int vx = 0; vx < BOOT_VW; vx++) {
      float dx = ((vx + 0.5f) / BOOT_VW) * 2.0f - 1.0f;
      float d = sqrtf(dx * dx + dy * dy);
      if (d > 1.0f) d = 1.0f;
      float tt = 1.0f - d, t2 = tt * tt;
      int r = 4 + (int)(30 * t2), g = 2 + (int)(14 * t2), b = 1 + (int)(4 * t2);
      bootSet(bootVX(vx), ny, RGB565(r, g, b));
    }
  }
  for (int i = 0; i < 70; i++) {
    uint32_t h = bootHash((uint32_t)i * 2654435761u + 0x9E3779B9u);
    int x = (int)(h % BOOT_VW);
    int y = (int)((h >> 16) % BOOT_VH);
    float sp = 0.6f + ((h >> 8) & 0xFF) / 100.0f;
    float ph = ((h >> 4) & 0x3FF) / 100.0f;
    float a = sinf(t * sp + ph);
    if (a < 0.0f) a = 0.0f;
    uint8_t alpha = (uint8_t)((0.10f + 0.40f * a) * 255.0f);
    int nx = bootVX(x) + bootShakeX, ny = bootVY(y) + bootShakeY;
    bootBlendPixel(nx, ny, starCol, alpha);
    if (((h >> 24) & 0xFF) < 18) bootBlendPixel(nx + 1, ny, starCol, alpha);
  }
}
static void bootScanlines() {
  for (int y = 0; y < SCR_H; y += 3) {
    uint16_t *row = &lfb[y * SCR_W];
    for (int x = 0; x < SCR_W; x++) row[x] = bootMix(row[x], RGB565(0, 0, 0), 40);
  }
}

// ---- charge / wave / flash ----
static void bootCharge(float t) {
  const float cs = 0.20f, rel = 0.90f;
  float p = (t - cs) / (rel - cs);
  if (p < 0.0f || p > 1.15f) return;
  float pp = p;
  if (pp < 0.0f) pp = 0.0f;
  if (pp > 1.0f) pp = 1.0f;
  int cx = 160, cy = 90;
  int r = 2 + (int)(13.0f * powf(pp, 2.6f));
  bootVCircle(cx, cy, (int)(r * 3.4f), RGB565(40, 14, 4));
  bootVCircle(cx, cy, (int)(r * 2.3f), RGB565(80, 28, 6));
  bootVCircle(cx, cy, (int)(r * 1.6f), RGB565(160, 60, 8));
  bootVCircle(cx, cy, (int)(r * 1.05f), RGB565(255, 130, 20));
  bootVCircle(cx, cy, (int)(r * 0.52f), BOOT_WHITE);
  for (int i = 0; i < 72; i++) {
    float ang = i * 2.39996f + t * 0.55f;
    float ph = fmodf(i * 0.1371f + pp * 1.7f, 1.0f);
    float rad = 18.0f + 66.0f * (1.0f - ph);
    int x = cx + (int)(cosf(ang) * rad);
    int y = cy + (int)(sinf(ang) * rad * 0.86f);
    uint8_t a = (uint8_t)(powf(ph, 2.0f) * 0.95f * 255.0f);
    int nx = bootVX(x) + bootShakeX, ny = bootVY(y) + bootShakeY;
    bootBlendPixel(nx, ny, RGB565(255, 200, 120), a);
    bootBlendPixel(nx + 1, ny, RGB565(255, 200, 120), a);
  }
  float ringPeriod = 0.26f;
  float rt = fmodf(t - cs, ringPeriod) / ringPeriod;
  int rr = 5 + (int)(rt * 88.0f);
  bootVRing(cx, cy, rr, 2, RGB565(255, 150, 60));
  if (pp > 0.75f) {
    float f = (pp - 0.75f) / 0.25f;
    int len = (int)(24.0f * f);
    if (len > 0) {
      bootRect(bootVX(cx - len), bootVY(cy), bootVX(len * 2), 1, RGB565(255, 230, 180));
      bootRect(bootVX(cx), bootVY(cy - len), 1, bootVY(len * 2), RGB565(255, 230, 180));
    }
  }
}
static void bootWave(float t) {
  const float rel = 0.90f;
  if (t < rel) return;
  float dt = t - rel;
  float x = 160.0f + dt * 430.0f;
  if (x > BOOT_VW + 120.0f) return;
  float r = 14.0f;
  if (dt * 45.0f < 13.0f) r = 14.0f + dt * 45.0f; else r = 27.0f;
  float cy = 90.0f + sinf(dt * 26.0f) * 1.2f;
  for (int i = 8; i >= 1; i--) {
    float tx = x - i * r * 0.42f;
    float s = 1.0f - i * 0.085f;
    bootVEllipse((int)tx, (int)cy, (int)(r * 1.5f * s), (int)(r * 1.0f * s), RGB565(120, 45, 10));
  }
  bootVEllipse((int)x, (int)cy, (int)(r * 1.62f), (int)(r * 1.20f), RGB565(80, 30, 6));
  bootVEllipse((int)x, (int)cy, (int)(r * 1.16f), (int)(r * 0.96f), RGB565(160, 60, 10));
  bootVEllipse((int)x, (int)cy, (int)(r * 0.78f), (int)(r * 0.68f), RGB565(255, 140, 30));
  bootVEllipse((int)x, (int)cy, (int)(r * 0.42f), (int)(r * 0.38f), BOOT_WHITE);
  if (dt < 0.42f) {
    float k = dt / 0.42f;
    bootVRing(160, 90, 16 + (int)(k * 150.0f), 2, RGB565(255, 160, 70));
  }
  if (dt < 0.40f) {
    for (int i = 0; i < 9; i++) {
      int yy = 42 + i * 12;
      int len = 18 + (i % 3) * 16;
      int sx = (int)x - 40 - (i % 4) * 26;
      bootRect(bootVX(sx - len), yy, bootVX(len), 1, RGB565(200, 120, 60));
    }
  }
}
static void bootFlash(float t) {
  const float rel = 0.90f;
  if (t >= rel && t < rel + 0.38f) {
    float p = (t - rel) / 0.38f;
    float a = powf(1.0f - p, 2.2f) * 0.92f;
    bootBlendAll(RGB565(255, 235, 200), (uint8_t)(a * 255.0f));
  }
}

// ---- arcade command rows: uses the system's own 8-dir arrows ----
struct BootCmd { const uint8_t *seq; uint8_t n; char btn; uint16_t color; float t0; int y; };
static const uint8_t BOOT_CMD0[] = { 0x02, 0x0A, 0x08 };
static const uint8_t BOOT_CMD1[] = { 0x08, 0x02, 0x0A };
static const uint8_t BOOT_CMD2[] = { 0x02, 0x06, 0x04 };
static const uint8_t BOOT_CMD3[] = { 0x04, 0x06, 0x02, 0x0A, 0x08 };
static const BootCmd BOOT_CMDS[] = {
  { BOOT_CMD0, 3, 'P', BOOT_ORANGE,   1.10f,  42 },
  { BOOT_CMD1, 3, 'P', BOOT_AMBER,    1.40f,  82 },
  { BOOT_CMD2, 3, 'K', BOOT_REDORANGE,1.70f, 122 },
  { BOOT_CMD3, 5, 'P', BOOT_PALE,     2.00f, 156 },
};
static void bootDrawCommand(const BootCmd &c, int vx, int vy) {
  int n = c.n;
  int total = n * 22 - 2 + 8 + 10 + 6 + 20;
  int x = vx - total / 2;
  int y = bootVY(vy);
  for (int i = 0; i < n; i++) {
    drawSmallArrow(bootVX(x) + 7, y, c.seq[i], c.color);
    x += 22;
  }
  x -= 2;
  x += 8;
  bootGlyph(bootVX(x), y - 6, '+', 2, c.color);
  x += 10 + 6;
  int bx = x + 10;
  bootVCircle(bx, vy, 10, c.color);
  bootVCircle(bx, vy, 8, BOOT_DARK);
  bootGlyph(bootVX(bx) - 5, y - 7, c.btn, 2, BOOT_WHITE);
}
static void bootCommands(float t) {
  for (int i = 0; i < 4; i++) {
    const BootCmd &c = BOOT_CMDS[i];
    float p = (t - c.t0) / 0.65f;
    if (p < 0.0f || p > 1.0f) continue;
    int vx = (int)(340.0f - p * 520.0f);
    int vy = c.y + (int)(sinf(p * 7.0f + c.t0 * 5.0f) * 5.0f);
    bootDrawCommand(c, vx, vy);
  }
}

// ---- logo + version + subtitle ----
static float bootEaseOutBack(float x) {
  const float c1 = 1.70158f, c3 = c1 + 1.0f;
  return 1.0f + c3 * powf(x - 1.0f, 3.0f) + c1 * powf(x - 1.0f, 2.0f);
}
static void bootLogo(float t) {
  const float start = 2.80f;
  if (t < start) return;
  int s = BOOT_LOGO_SCALE;
  int total = 236;
  int startX = (BOOT_VW - total) / 2;
  int baseY = 62;
  float sweepP = (t - (start + 0.95f)) / 0.70f;
  bool sweeping = (sweepP > 0.0f && sweepP < 1.0f);
  float sweepX = 42.0f - 40.0f + sweepP * (236.0f + 80.0f);
  float pulse = 0.5f + 0.5f * sinf((t - start) * 3.2f);
  for (int i = 0; i < 10; i++) {
    float ti = start + i * 0.055f;
    float p = (t - ti) / 0.34f;
    if (p <= 0.0f) continue;
    float e = bootEaseOutBack(p > 1.0f ? 1.0f : p);
    int y = baseY - (int)(72.0f * (1.0f - e));
    int x = startX + i * 24;
    uint16_t col = BOOT_ORANGE;
    if (sweeping) {
      float boost = 1.0f - fabsf((float)(x + 10) - sweepX) / 42.0f;
      if (boost < 0.0f) boost = 0.0f;
      if (boost > 0.0f) col = RGB565(255, (int)(122 + 120 * boost), (int)(200 * boost));
    }
    if (p < 1.0f) col = BOOT_WHITE;
    uint16_t glow = RGB565((int)(150 + 30 * pulse), (int)(60 + 20 * pulse), 10);
    bootGlyphGlow(bootVX(x), bootVY(y), BOOT_LOGO_TEXT[i], s, col, glow);
  }
  float vp = (t - 4.00f) / 0.25f;
  if (vp > 0.0f) {
    char ver[10];
    snprintf(ver, sizeof(ver), "v%s", GPC_FW_VERSION);
    bootTextCentered(SCR_W / 2, bootVY(94), ver, 2, BOOT_AMBER);
  }
  float sp = (t - 4.10f) / 0.35f;
  if (sp > 0.0f) {
    bootTextCentered(SCR_W / 2, bootVY(112), "ARCADE SYSTEM", 2, BOOT_DIM);
  }
}
static void bootRst(float t) {
  if (t < 0.10f || t >= 4.95f) return;
  char rst[24];
  snprintf(rst, sizeof(rst), "RST:%s", resetReasonShort(bootResetReason));
  bool bad = (strcmp(bootResetReason, "BROWNOUT") == 0);
  bootText(8, 8, rst, 2, bad ? RGB565(255, 90, 90) : BOOT_DIM);
}

void renderBootAnim(float t) {
  float sec = t * (BOOT_ANIM_MS / 1000.0f);
  bootSetShake(sec);
  int n = SCR_W * SCR_H;
  for (int i = 0; i < n; i++) lfb[i] = 0;
  bootBackground(sec);
  bootCharge(sec);
  bootWave(sec);
  bootCommands(sec);
  bootLogo(sec);
  bootFlash(sec);
  bootRst(sec);
  if (sec > 4.60f) {
    uint8_t a = (uint8_t)((sec - 4.60f) / 0.40f * 255.0f);
    bootBlendAll(RGB565(0, 0, 0), a);
  }
  bootScanlines();
}
