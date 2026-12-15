#pragma once
#include <stdint.h>
#include "ascii_font.h"

// 字形访问：超出范围的字符回落到空格（原来 fontIndex 的兜底行为）
static inline const uint8_t *fontGlyph(char c) {
  uint8_t u = (uint8_t)c;
  if (u < ASCII_FIRST || u >= ASCII_FIRST + ASCII_COUNT) return ASCII_GLYPHS[0];
  return ASCII_GLYPHS[u - ASCII_FIRST];
}
