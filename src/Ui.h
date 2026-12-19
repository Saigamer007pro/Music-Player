// Draws the record player. No hardware code in here: it only needs a PlayerState.
#pragma once
#include "Canvas.h"

constexpr int BARS = 8;

struct PlayerState {
  bool connected = false, playing = false;
  char title[96] = "", artist[64] = "";
  uint32_t posMs = 0, durMs = 0;
  uint8_t volume = 64;       // 0-127
  float bars[BARS] = {0};    // sound level per band, 0-1
};

class Ui {
 public:
  void render(Canvas& c, const PlayerState& s, float dt);
  void showVolume() { volumeT = 1.5f; }

 private:
  float angle = 0, speed = 0, arm = 52, scrollT = 0, volumeT = 0;
  float shown[BARS] = {0};
  uint32_t song = 0;
  void record(Canvas& c, const struct Palette& p, uint32_t seed);
  void tonearm(Canvas& c, const struct Palette& p);
  void levels(Canvas& c, const struct Palette& p);
};
