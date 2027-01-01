#!/usr/bin/env python3
"""產生 icons/icon_*（自己畫的 App 圖示）、ic_mask、ic_rim（圓角形狀和玻璃亮邊，其他圖示執行時套用）。
需要 Pillow 和 rsvg-convert（brew install librsvg）。用法：python3 icons/src/make_icons.py"""
import io, math, os, subprocess
from PIL import Image, ImageChops, ImageDraw, ImageFilter

HERE = os.path.dirname(os.path.abspath(__file__)); OUT = os.path.dirname(HERE); N, Z = 824, 204


def squircle(n=5.0, k=2):   # 超橢圓 |x|^n + |y|^n = 1
    s = N * k; im = Image.new("L", (s, s), 0); p = []
    for i in range(2000):
        a = i * math.tau / 2000; c, d = math.cos(a), math.sin(a)
        p.append((s / 2 * (1 + math.copysign(abs(c) ** (2 / n), c)), s / 2 * (1 + math.copysign(abs(d) ** (2 / n), d))))
    ImageDraw.Draw(im).polygon(p, fill=255)
    return im.resize((N, N), Image.LANCZOS)


SHAPE = squircle()


def rim(w=9):   # 上下亮、兩側淡
    b = Image.new("L", (N + 80, N + 80), 0); b.paste(SHAPE, (40, 40)); b = b.filter(ImageFilter.GaussianBlur(w)).crop((40, 40, N + 40, N + 40))
    g = Image.new("L", (1, N)); g.putdata([int(255 * min(1, .22 + .78 * abs(2 * (y + .5) / N - 1) ** 5)) for y in range(N)])
    a = ImageChops.multiply(ImageChops.multiply(SHAPE, ImageChops.invert(b)), g.resize((N, N))).point(lambda v: min(255, int(v * 1.25)))
    r = Image.new("RGBA", (N, N), (255, 255, 255, 0)); r.putalpha(a); return r


def save(im, name): im.convert("RGBa").resize((Z, Z), Image.LANCZOS).convert("RGBA").save(f"{OUT}/{name}@2x.png", optimize=True)


RIM = rim()
for n in ("panel", "charge", "display"):
    png = subprocess.run(["rsvg-convert", "-w", str(N), "-h", str(N), f"{HERE}/icon_{n}.svg"], capture_output=True, check=True).stdout
    im = Image.alpha_composite(Image.open(io.BytesIO(png)).convert("RGBA"), RIM); im.putalpha(SHAPE); save(im, f"icon_{n}")
m = Image.new("RGBA", (N, N), (255, 255, 255, 255)); m.putalpha(SHAPE); save(m, "ic_mask"); save(RIM, "ic_rim")
