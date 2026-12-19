"""Draws docs/images/wiring.svg. Pins must match src/config.h (it checks)."""
import os, re
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
cfg = dict(re.findall(r"#define (PIN_\w+)\s+(\d+)", open(os.path.join(ROOT, "src", "config.h")).read()))
G = lambda n: "GPIO " + cfg["PIN_" + n]
LEFT = [("2.8in screen (ILI9341)", [("VCC", "3V3"), ("GND", "GND"), ("CS", G("TFT_CS")), ("RESET", G("TFT_RST")), ("DC", G("TFT_DC")),
         ("SDI (MOSI)", G("TFT_MOSI")), ("SCK", G("TFT_SCLK")), ("LED", G("TFT_BL"))]),
        ("Buttons", [("Previous", G("BTN_PREV")), ("Next", G("BTN_NEXT")), ("Other legs", "GND")])]
RIGHT = [("Amplifier (MAX98357A)", [("VIN", "5V (VIN)"), ("GND", "GND"), ("BCLK", G("I2S_BCLK")), ("LRC", G("I2S_LRC")), ("DIN", G("I2S_DIN")), ("Speaker + / -", None)]),
         ("Knob (KY-040)", [("CLK", G("ENC_A")), ("DT", G("ENC_B")), ("SW", G("ENC_BTN")), ("+", "3V3"), ("GND", "GND")])]
COL = ["#c8452f", "#2c2c2c", "#e08b2c", "#7a4fa3", "#3f8f5b", "#2f6fb3", "#b8962b", "#2a9d9d"]
o = []
def block(x, y, title, rows, side):
    h = 44 + 30 * len(rows)
    o.append(f'<rect x="{x}" y="{y}" width="230" height="{h}" rx="8" fill="#f7efe0" stroke="#3a2f28" stroke-width="2"/><text x="{x+115}" y="{y+25}" text-anchor="middle" font-weight="bold">{title}</text>')
    for i, (pin, to) in enumerate(rows):
        yy = y + 52 + i * 30
        px = x + 214 if side < 0 else x + 16
        o.append(f'<text x="{px}" y="{yy+5}" text-anchor="{"end" if side < 0 else "start"}">{pin}</text>')
        if not to:
            o.append(f'<path d="M{x+230},{yy} h40" stroke="#3a2f28" stroke-width="3"/><circle cx="{x+298}" cy="{yy}" r="28" fill="#3a2f28"/><circle cx="{x+298}" cy="{yy}" r="10" fill="#f7efe0"/>')
            continue
        x0, x1 = (x + 230, 440) if side < 0 else (x, 640)
        c = "#2c2c2c" if to == "GND" else "#c8452f" if "3V3" in to or "5V" in to else COL[2 + i % 6]
        o.append(f'<path d="M{x0},{yy} H{x1}" stroke="{c}" stroke-width="3"/><text x="{x1 + (14 if side < 0 else -14)}" y="{yy+5}" fill="#f7efe0" text-anchor="{"start" if side < 0 else "end"}">{to}</text>')
    return y + h + 30
y = 70
for t, r in LEFT: y = block(60, y, t, r, -1)
y2 = 70
for t, r in RIGHT: y2 = block(790, y2, t, r, 1)
H = max(y, y2) + 20
svg = f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1140 {H}" width="1140" height="{H}" font-family="Verdana, sans-serif" font-size="14" fill="#3a2f28"><rect width="1140" height="{H}" fill="#ece3cf"/><rect x="440" y="60" width="200" height="{H-100}" rx="10" fill="#3a2f28"/><text x="540" y="42" text-anchor="middle" font-size="18" font-weight="bold">ESP32 dev board (30 pins)</text>' + "".join(o) + "</svg>"
open(os.path.join(ROOT, "docs", "images", "wiring.svg"), "w").write(svg)
