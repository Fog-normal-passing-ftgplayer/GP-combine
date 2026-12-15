#!/usr/bin/env python3
"""Generate ascii_font.h: DTM-Mono (Determination Mono) ASCII glyphs, 1bpp.

用法：python3 ascii_font_gen.py [otf路径] [字号]
默认读 ~/下载/Determination/DTM-Mono-1.otf，字号 13（advance≈8px，和原来的
3x5@2x 占位一致，不动布局）。
"""
import os
import sys
from PIL import Image, ImageDraw, ImageFont

FONT_PATH = sys.argv[1] if len(sys.argv) > 1 else os.path.expanduser(
    "~/下载/Determination/DTM-Mono-1.otf")
SIZE = int(sys.argv[2]) if len(sys.argv) > 2 else 13
FIRST, LAST = 0x20, 0x7E
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "ascii_font.h")

font = ImageFont.truetype(FONT_PATH, SIZE)
ascent, descent = font.getmetrics()
ADV = int(round(font.getlength("A")))
W = ADV

# 先量所有字形的实际墨迹范围，裁掉上下空白（不然每行都带着 16px 的行高）
top, bot = 10**9, -1
for code in range(FIRST, LAST + 1):
    img = Image.new("1", (W, ascent + descent), 0)
    ImageDraw.Draw(img).text((0, 0), chr(code), font=font, fill=1)
    for y in range(img.height):
        if any(img.getpixel((x, y)) for x in range(W)):
            top = min(top, y); bot = max(bot, y)
H = bot - top + 1
print("ink rows: %d..%d -> H=%d" % (top, bot, H))

glyphs = []
for code in range(FIRST, LAST + 1):
    img = Image.new("1", (W, H), 0)
    d = ImageDraw.Draw(img)
    d.text((0, -top), chr(code), font=font, fill=1)
    rows = []
    for y in range(H):
        byte = 0
        for x in range(W):
            if img.getpixel((x, y)):
                byte |= 0x80 >> (x & 7)
        rows.append(byte)
    glyphs.append(rows)

with open(OUT, "w") as f:
    f.write("#pragma once\n#include <stdint.h>\n\n")
    f.write("// DTM-Mono (Determination Mono) %dpx, 1bpp, MSB=leftmost\n" % SIZE)
    f.write("#define ASCII_W %d\n" % W)
    f.write("#define ASCII_H %d\n" % H)
    f.write("#define ASCII_ADV %d\n" % ADV)
    f.write("#define ASCII_FIRST 0x%02X\n" % FIRST)
    f.write("#define ASCII_COUNT %d\n\n" % (LAST - FIRST + 1))
    f.write("const uint8_t ASCII_GLYPHS[ASCII_COUNT][ASCII_H] = {\n")
    for g in glyphs:
        f.write("  {" + ",".join("0x%02X" % b for b in g) + "},\n")
    f.write("};\n")
print("wrote", OUT, "W=%d H=%d ADV=%d" % (W, H, ADV))
