#!/usr/bin/env python3
"""检查固件里的中文是否都在 cn_font.h 里（缺字会静默渲染成空白）。

用法: python3 tools/cn_font_check.py     退出码 1 = 有缺字
"""
import io
import re
import sys

VARIANTS = ["esp32", "esp32_170x320", "esp32_172x320"]


def used_chars(ino_path):
    src = io.open(ino_path, encoding="utf-8").read()
    body = re.sub(r"//.*", "", src)
    body = re.sub(r"/\*.*?\*/", "", body, flags=re.S)
    out = set()
    for lit in re.findall(r'"((?:[^"\\]|\\.)*)"', body):
        for ch in lit:
            if ord(ch) > 0x7F:
                out.add(ch)
    return out


def have_chars(font_path):
    h = io.open(font_path, encoding="utf-8").read()
    m = re.search(r"CN_FONT_CODES\[CN_FONT_NUM\]\s*=\s*\{(.*?)\};", h, re.S)
    return set(chr(int(x, 16)) for x in re.findall(r"0x([0-9A-Fa-f]{4})", m.group(1)))


def main():
    bad = False
    for d in VARIANTS:
        used = used_chars(f"{d}/{d}.ino")
        have = have_chars(f"{d}/cn_font.h")
        miss = sorted(used - have)
        print("%-16s 用到 %3d 字，字库 %3d 字，缺 %d %s"
              % (d, len(used), len(have), len(miss), "".join(miss)))
        if miss:
            bad = True
            print("  请把缺的字加进 %s/cn_font_gen.py 的 PHRASES 后重新生成" % d)
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
