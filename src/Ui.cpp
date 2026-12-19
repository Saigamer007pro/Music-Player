#include "Ui.h"
#include <math.h>
#include <stdio.h>

struct Palette { uint32_t bg, panel, ink, dim, a, b; };

// Each song gets one of these, picked from its name.
static const Palette PALETTES[] = {
    {0x1D1420, 0x2F2133, 0xF6E7CB, 0x8C7A86, 0xE8643C, 0xF2B544},
    {0x10202A, 0x1C3440, 0xE9F1E4, 0x7796A0, 0x3FB8AF, 0xF26B5E},
    {0x1C2216, 0x2D3722, 0xF1EBCF, 0x8B9675, 0xD9A441, 0x7FB069},
    {0x251517, 0x3B2221, 0xF9E3D0, 0xA07A74, 0xE5446D, 0xF7A072},
    {0x151A33, 0x232B4D, 0xE8E6FA, 0x7E85B5, 0x8C7BE8, 0x5AC8E0},
    {0x222020, 0x363230, 0xF4EFE6, 0x8D8781, 0xE04F39, 0xC9C2B4},
};
constexpr int REC_X = 44, REC_Y = 46, REC_R = 40, LABEL_R = 14;
constexpr int ARM_X = 94, ARM_Y = 14;
constexpr float ARM_LEN = 54, ARM_DIST = 59.36f, ARM_PARKED = 52;
constexpr float TAU = 6.2831853f;

static uint32_t hashText(const char* a, const char* b) {
  uint32_t h = 2166136261u;
  for (; *a; a++) h = (h ^ (uint8_t)*a) * 16777619u;
  for (; *b; b++) h = (h ^ (uint8_t)*b) * 16777619u;
  return h ^ (h >> 15);
}

// Arm angle (degrees) that puts the needle at radius r on the record.
static float armFor(float r) {
  return acosf((ARM_DIST * ARM_DIST + ARM_LEN * ARM_LEN - r * r) / (2 * ARM_DIST * ARM_LEN)) * 360 / TAU;
}

void Ui::record(Canvas& c, const Palette& p, uint32_t seed) {
  int pattern = (seed >> 8) & 3;
  for (int y = -REC_R; y <= REC_R; y++) {
    for (int x = -REC_R; x <= REC_R; x++) {
      int d2 = x * x + y * y;
      if (d2 > REC_R * REC_R + REC_R) continue;
      uint32_t col;
      if (d2 <= 2) {
        col = p.bg;  // centre hole
      } else if (d2 <= LABEL_R * LABEL_R + LABEL_R) {
        // the label turns, so its pattern shows the spin
        float a = atan2f(y, x) - angle;
        a -= floorf(a / TAU) * TAU;
        bool on;
        if (pattern == 0) on = a < TAU / 2;
        else if (pattern == 1) on = ((int)(a / TAU * 4)) & 1;
        else if (pattern == 2) on = ((int)(a / TAU * 12)) & 1;
        else on = d2 > 60 && ((int)(a / TAU * 16)) % 4 == 0;
        col = on ? p.b : p.a;
      } else {
        // vinyl: grooves, plus light that stays still while the record turns
        int r = (int)sqrtf(d2);
        bool shine = (x * 3 > -y * 2 && x < -y && y < 0) || (x * 3 < -y * 2 && x > -y && y > 0);
        if (r % 6 == 3) col = shine ? 0x3A3842 : 0x24222B;
        else col = shine ? 0x2C2A33 : 0x141318;
        if (r >= REC_R - 1) col = 0x34323C;
      }
      c.dot(REC_X + x, REC_Y + y, col);
    }
  }
  // a small mark on the vinyl itself, so you can see it turn
  c.dot(REC_X + (int)lroundf(cosf(angle) * 27), REC_Y + (int)lroundf(sinf(angle) * 27), 0x5A5766);
}

void Ui::tonearm(Canvas& c, const Palette& p) {
  float a = atan2f(REC_Y - ARM_Y, REC_X - ARM_X) - arm * TAU / 360;
  float tx = ARM_X + cosf(a) * ARM_LEN, ty = ARM_Y + sinf(a) * ARM_LEN;
  float hx = ARM_X + cosf(a) * (ARM_LEN - 7), hy = ARM_Y + sinf(a) * (ARM_LEN - 7);
  c.disc(ARM_X, ARM_Y, 5, p.panel);
  c.line(ARM_X - cosf(a) * 7, ARM_Y - sinf(a) * 7, ARM_X, ARM_Y, 4, p.dim);  // counterweight
  c.line(ARM_X, ARM_Y, hx, hy, 2, p.ink);
  c.line(hx, hy, tx, ty, 4, p.a);
  c.disc(ARM_X, ARM_Y, 2, p.ink);
}

void Ui::levels(Canvas& c, const Palette& p) {
  for (int i = 0; i < BARS; i++) {
    int x = 103 + i * 7, lit = (int)lroundf(shown[i] * 11);
    for (int k = 0; k < 11; k++) c.rect(x, 70 - k * 4, 5, 3, k < lit ? (k > 7 ? p.a : p.b) : p.panel);
  }
}

static void clockText(char* out, uint32_t ms) {
  unsigned s = ms / 1000;
  if (s > 5999) s = 5999;
  snprintf(out, 8, "%u:%02u", s / 60, s % 60);
}

void Ui::render(Canvas& c, const PlayerState& s, float dt) {
  uint32_t h = hashText(s.title, s.artist);
  if (h != song) { song = h; scrollT = 0; }
  const Palette& p = PALETTES[s.connected ? h % 6 : 0];

  // The platter takes a moment to get up to speed, like a real one (33 rpm).
  bool spin = s.connected && s.playing;
  speed += ((spin ? 3.49f : 0) - speed) * fminf(1, dt * 2.5f);
  angle = fmodf(angle + speed * dt, TAU);
  float progress = s.durMs ? fminf(1, (float)s.posMs / s.durMs) : 0;
  float armTarget = spin ? armFor(38 - 19 * progress) : ARM_PARKED;
  arm += (armTarget - arm) * fminf(1, dt * 4);
  for (int i = 0; i < BARS; i++) {
    float v = spin ? fminf(1, fmaxf(0, s.bars[i])) : 0;
    shown[i] = v > shown[i] ? v : fmaxf(v, shown[i] - dt * 1.8f);
  }
  scrollT += dt;
  if (volumeT > 0) volumeT -= dt;

  c.fill(p.bg);
  record(c, p, h);
  tonearm(c, p);

  char buf[16];
  if (volumeT > 0) {
    c.text("VOLUME", 104, 28, p.dim, FONT_TINY);
    snprintf(buf, sizeof(buf), "%d", (s.volume * 100 + 63) / 127);
    c.text(buf, 104, 38, p.ink, FONT_BIG, 3);
    c.rect(104, 66, 53, 4, p.panel);
    c.rect(104, 66, 53 * s.volume / 127, 4, p.b);
  } else {
    levels(c, p);
  }

  if (!s.connected) {
    c.text("PAIR YOUR PHONE", 4, 92, p.ink);
    c.text("BLUETOOTH: MUSIC PLAYER", 4, 104, p.dim, FONT_TINY);
    return;
  }
  c.text(s.playing ? "PLAYING" : "PAUSED", 104, 78, s.playing ? p.b : p.dim, FONT_TINY);

  const char* title = s.title[0] ? s.title : "READY TO PLAY";
  int w = Canvas::width(title);
  if (w <= CW - 8) {
    c.text(title, 4, 91, p.ink);
  } else {
    int off = scrollT < 1.5f ? 0 : (int)((scrollT - 1.5f) * 22) % (w + 24);
    c.text(title, 4 - off, 91, p.ink, FONT_BIG, 1, 4, CW - 4);
    c.text(title, 4 - off + w + 24, 91, p.ink, FONT_BIG, 1, 4, CW - 4);
  }
  c.text(s.artist, 4, 101, p.dim, FONT_TINY, 1, 4, CW - 4);

  clockText(buf, s.posMs);
  c.text(buf, 4, 111, p.dim, FONT_TINY);
  clockText(buf, s.durMs);
  c.text(buf, CW - 4 - Canvas::width(buf, FONT_TINY), 111, p.dim, FONT_TINY);
  c.rect(28, 112, 104, 3, p.panel);
  c.rect(28, 112, (int)(104 * progress), 3, p.a);
}
