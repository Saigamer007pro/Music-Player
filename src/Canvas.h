// A 160x120 drawing surface. Every pixel is shown as a 2x2 block on the screen.
#pragma once
#include <stdint.h>
#include "PixelFont.h"

constexpr int CW = 160, CH = 120;

constexpr uint16_t rgb(uint32_t h) {
  return (uint16_t)(((h >> 8) & 0xF800) | ((h >> 5) & 0x07E0) | ((h >> 3) & 0x001F));
}

class Canvas {
 public:
  uint16_t px[CW * CH];
  void fill(uint32_t c);
  void dot(int x, int y, uint32_t c) {
    if (x >= 0 && y >= 0 && x < CW && y < CH) px[y * CW + x] = rgb(c);
  }
  void rect(int x, int y, int w, int h, uint32_t c);
  void disc(int cx, int cy, int r, uint32_t c);
  void line(float x0, float y0, float x1, float y1, int thick, uint32_t c);
  // Text is upper case only. clipL/clipR cut it off for scrolling titles.
  int text(const char* s, int x, int y, uint32_t c, const PixelFont& f = FONT_BIG, int scale = 1,
           int clipL = 0, int clipR = CW);
  static int width(const char* s, const PixelFont& f = FONT_BIG, int scale = 1);
};
