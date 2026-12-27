#!/usr/bin/env python3
"""Generate 92x64 dark space ERTSOLV icons (Earth globe + tilted gold orbit ring)."""

import math
from pathlib import Path
import struct
import zlib

OUT_DIR = Path(r"C:\Users\AG\.gemini\antigravity\scratch\ertsolv\assets-cg")
W, H = 92, 64

FONT_5X7 = {
    "E": ["11111", "10000", "10000", "11110", "10000", "10000", "11111"],
    "R": ["11110", "10001", "10001", "11110", "10100", "10010", "10001"],
    "T": ["11111", "00100", "00100", "00100", "00100", "00100", "00100"],
    "S": ["01111", "10000", "10000", "01110", "00001", "00001", "11110"],
    "O": ["01110", "10001", "10001", "10001", "10001", "10001", "01110"],
    "L": ["10000", "10000", "10000", "10000", "10000", "10000", "11111"],
    "V": ["10001", "10001", "10001", "10001", "10001", "01010", "00100"],
}


def png_chunk(ctype: bytes, data: bytes) -> bytes:
    crc = zlib.crc32(ctype + data) & 0xFFFFFFFF
    return struct.pack(">I", len(data)) + ctype + data + struct.pack(">I", crc)


def save_png(path: Path, buf: list[list[tuple[int, int, int]]]) -> None:
    raw = bytearray()
    for y in range(H):
        raw.append(0)
        for x in range(W):
            raw.extend(buf[y][x])
    ihdr = struct.pack(">IIBBBBB", W, H, 8, 2, 0, 0, 0)
    idat = zlib.compress(bytes(raw), level=9)
    data = b"\x89PNG\r\n\x1a\n" + png_chunk(b"IHDR", ihdr) + png_chunk(b"IDAT", idat) + png_chunk(b"IEND", b"")
    path.write_bytes(data)


def put(buf, x, y, col):
    if 0 <= x < W and 0 <= y < H:
        buf[y][x] = col


def draw_rect(buf, x0, y0, x1, y1, col):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            put(buf, x, y, col)


def render_icon(selected: bool) -> list[list[tuple[int, int, int]]]:
    bg_top = (20, 29, 53) if not selected else (28, 42, 74)    # #141D35
    bg_bot = (11, 16, 32) if not selected else (14, 24, 48)    # #0B1020
    border = (56, 189, 248) if selected else (40, 96, 148)     # #38BDF8
    gold = (245, 197, 66)                                      # #F5C542
    cyan = (56, 189, 248)                                      # #38BDF8
    bar_bg = (14, 22, 42) if selected else (10, 15, 28)
    label_col = (248, 250, 252)                                # #F8FAFC

    buf = [[(0, 0, 0)] * W for _ in range(H)]
    for y in range(H):
        t = y / (H - 1)
        col = tuple(int(bg_top[c] * (1 - t) + bg_bot[c] * t) for c in range(3))
        for x in range(W):
            buf[y][x] = col

    # Subtle stars
    for sx, sy in [(10, 10), (21, 16), (72, 12), (82, 21), (14, 34), (79, 36), (62, 7), (31, 8)]:
        put(buf, sx, sy, (160, 190, 230) if (sx + sy) % 2 == 0 else (245, 197, 66))

    # Frame
    draw_rect(buf, 0, 0, W - 1, 0, border)
    draw_rect(buf, 0, H - 1, W - 1, H - 1, border)
    draw_rect(buf, 0, 0, 0, H - 1, border)
    draw_rect(buf, W - 1, 0, W - 1, H - 1, border)
    if selected:
        draw_rect(buf, 1, 1, W - 2, 1, border)
        draw_rect(buf, 1, H - 2, W - 2, H - 2, border)
        draw_rect(buf, 1, 1, 1, H - 2, border)
        draw_rect(buf, W - 2, 1, W - 2, H - 2, border)

    # Bottom label strip
    draw_rect(buf, 2, 46, W - 3, H - 3, bar_bg)
    draw_rect(buf, 2, 46, W - 3, 46, border)

    cx, cy, r_earth = 46, 24, 15.0
    ang = -0.35
    ca, sa = math.cos(ang), math.sin(ang)

    # Back half of tilted gold orbit ellipse
    for deg in range(180, 360):
        th = math.radians(deg)
        ex = 29.0 * math.cos(th)
        ey = 9.0 * math.sin(th)
        rx = cx + ex * ca - ey * sa
        ry = cy + ex * sa + ey * ca
        put(buf, int(round(rx)), int(round(ry)), gold)
        put(buf, int(round(rx)), int(round(ry)) + 1, (190, 145, 42))

    # Earth globe with shading and simple teal continents
    for y in range(int(cy - r_earth - 1), int(cy + r_earth + 2)):
        for x in range(int(cx - r_earth - 1), int(cx + r_earth + 2)):
            dx, dy = x - cx, y - cy
            d2 = dx * dx + dy * dy
            if d2 <= r_earth * r_earth:
                # Simple top-left sunlight shading
                shade = max(0.35, min(1.0, 0.72 - 0.025 * dx - 0.028 * dy))
                # Stylized continents blobs
                land = (
                    ((dx + 5) ** 2 / 34.0 + (dy + 3) ** 2 / 22.0 < 1.0)
                    or ((dx - 4) ** 2 / 24.0 + (dy - 4) ** 2 / 26.0 < 1.0)
                    or ((dx - 8) ** 2 / 14.0 + (dy + 5) ** 2 / 12.0 < 1.0)
                )
                if land:
                    base = (48, 196, 138)
                else:
                    base = (30, 128, 214)
                # Rim glow
                if d2 > (r_earth - 1.6) ** 2:
                    base = cyan
                    shade = max(shade, 0.85)
                col = tuple(min(255, int(base[c] * shade)) for c in range(3))
                put(buf, x, y, col)

    # Front half of tilted gold orbit ellipse
    for deg in range(0, 180):
        th = math.radians(deg)
        ex = 29.0 * math.cos(th)
        ey = 9.0 * math.sin(th)
        rx = cx + ex * ca - ey * sa
        ry = cy + ex * sa + ey * ca
        put(buf, int(round(rx)), int(round(ry)), gold)
        put(buf, int(round(rx)), int(round(ry)) + 1, gold)

    # Tiny satellite dot on right edge of orbit
    sat_x, sat_y = int(round(cx + 29.0 * ca)), int(round(cy + 29.0 * sa))
    draw_rect(buf, sat_x - 2, sat_y - 2, sat_x + 2, sat_y + 2, label_col)
    put(buf, sat_x, sat_y, cyan)

    # Label "ERTSOLV"
    text = "ERTSOLV"
    char_w, gap = 5, 4
    total_w = len(text) * char_w + (len(text) - 1) * gap
    tx, ty = (W - total_w) // 2, 51
    for ch in text:
        for ry, row in enumerate(FONT_5X7[ch]):
            for rx, bit in enumerate(row):
                if bit == "1":
                    put(buf, tx + rx, ty + ry, label_col)
        tx += char_w + gap

    if selected:
        draw_rect(buf, 5, 5, 8, 8, gold)

    return buf


def main() -> int:
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    save_png(OUT_DIR / "icon-uns.png", render_icon(False))
    save_png(OUT_DIR / "icon-sel.png", render_icon(True))
    print("Generated icon-uns.png and icon-sel.png (92x64)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
