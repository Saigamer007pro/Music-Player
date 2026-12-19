#include "Canvas.h"
#include <math.h>

void Canvas::fill(uint32_t c) {
  uint16_t v = rgb(c);
  for (int i = 0; i < CW * CH; i++) px[i] = v;
}

void Canvas::rect(int x, int y, int w, int h, uint32_t c) {
  for (int j = y; j < y + h; j++)
    for (int i = x; i < x + w; i++) dot(i, j, c);
}

void Canvas::disc(int cx, int cy, int r, uint32_t c) {
  for (int y = -r; y <= r; y++)
    for (int x = -r; x <= r; x++)
      if (x * x + y * y <= r * r + r) dot(cx + x, cy + y, c);
}

void Canvas::line(float x0, float y0, float x1, float y1, int t, uint32_t c) {
  int n = (int)ceilf(fmaxf(fabsf(x1 - x0), fabsf(y1 - y0)));
  for (int i = 0; i <= n; i++) {
    float u = n ? (float)i / n : 0;
    rect((int)lroundf(x0 + (x1 - x0) * u) - t / 2, (int)lroundf(y0 + (y1 - y0) * u) - t / 2, t, t, c);
  }
}

static int glyph(char c) {
  if (c >= 'a' && c <= 'z') c -= 32;
  return (c < 32 || c > 126) ? '?' - 32 : c - 32;
}

int Canvas::width(const char* s, const PixelFont& f, int scale) {
  int w = 0;
  for (; *s; s++) w += (f.widths[glyph(*s)] + 1) * scale;
  return w ? w - scale : 0;
}

int Canvas::text(const char* s, int x, int y, uint32_t c, const PixelFont& f, int scale, int clipL, int clipR) {
  int x0 = x;
  for (; *s; s++) {
    int g = glyph(*s), w = f.widths[g];
    for (int r = 0; r < f.h; r++)
      for (int k = 0; k < w; k++) {
        int px0 = x + k * scale;
        if ((f.rows[g * f.h + r] >> (w - 1 - k)) & 1)
          if (px0 >= clipL && px0 + scale <= clipR) rect(px0, y + r * scale, scale, scale, c);
      }
    x += (w + 1) * scale;
  }
  return x - x0;
}
