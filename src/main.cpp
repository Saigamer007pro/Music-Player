// Music Player: a Bluetooth speaker with a pixel-art record player on its screen.
//
// The phone streams the sound over Bluetooth and also tells us the song name,
// artist, length and position. The knob and buttons send commands back.
#include <Arduino.h>
#include <BluetoothA2DPSink.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include <Preferences.h>
#include "Ui.h"
#include "config.h"

// ---------------- Screen ----------------
class Screen : public lgfx::LGFX_Device {
  lgfx::Panel_ILI9341 panel;
  lgfx::Bus_SPI bus;
  lgfx::Light_PWM light;

 public:
  Screen() {
    auto b = bus.config();
    b.spi_host = VSPI_HOST;
    b.freq_write = TFT_SPI_FREQ;
    b.pin_sclk = PIN_TFT_SCLK;
    b.pin_mosi = PIN_TFT_MOSI;
    b.pin_miso = -1;
    b.pin_dc = PIN_TFT_DC;
    bus.config(b);
    panel.setBus(&bus);
    auto p = panel.config();
    p.pin_cs = PIN_TFT_CS;
    p.pin_rst = PIN_TFT_RST;
    p.readable = false;
    panel.config(p);
    auto l = light.config();
    l.pin_bl = PIN_TFT_BL;
    l.pwm_channel = 7;
    light.config(l);
    panel.setLight(&light);
    setPanel(&panel);
  }
};

static Screen tft;
static Canvas canvas;
static Ui ui;
static BluetoothA2DPSink bt;
static Preferences prefs;

// ---------------- State shared with the Bluetooth task ----------------
static SemaphoreHandle_t lock;
static PlayerState shared;         // guarded by lock
static uint32_t posAt = 0;         // millis() when shared.posMs was last right
static volatile float band[BARS];
static volatile bool volumeChanged = false;

// The pixel font only has plain letters: turn é into e, curly quotes into
// straight ones, and anything else it can't draw into a single '?'.
static void simplify(const char* in, char* out, size_t n) {
  static const char LATIN[] = "AAAAAAACEEEEIIIIDNOOOOOxOUUUUYTsaaaaaaaceeeeiiiidnooooo/ouuuuyty";
  size_t o = 0;
  const uint8_t* s = (const uint8_t*)in;
  while (*s && o + 1 < n) {
    char c = '?';
    if (*s < 0x80) {
      c = *s++;
      if (c < 32) c = ' ';
    } else if (*s == 0xC3 && (s[1] & 0xC0) == 0x80) {
      c = LATIN[s[1] & 0x3F];
      s += 2;
    } else {
      if (s[0] == 0xE2 && s[1] == 0x80) {
        if (s[2] == 0x98 || s[2] == 0x99) c = '\'';
        else if (s[2] == 0x9C || s[2] == 0x9D) c = '"';
        else if (s[2] == 0x93 || s[2] == 0x94) c = '-';
      }
      s++;
      while ((*s & 0xC0) == 0x80) s++;
      if (c == '?' && o && out[o - 1] == '?') continue;
    }
    out[o++] = c;
  }
  out[o] = 0;
}

static void onMetadata(uint8_t id, const uint8_t* text) {
  const char* s = (const char*)text;
  xSemaphoreTake(lock, portMAX_DELAY);
  if (id == ESP_AVRC_MD_ATTR_TITLE) {
    char t[sizeof(shared.title)];
    simplify(s, t, sizeof(t));
    if (strcmp(t, shared.title)) {  // new song
      strcpy(shared.title, t);
      shared.posMs = 0;
      posAt = millis();
    }
  } else if (id == ESP_AVRC_MD_ATTR_ARTIST) {
    simplify(s, shared.artist, sizeof(shared.artist));
  } else if (id == ESP_AVRC_MD_ATTR_PLAYING_TIME) {
    shared.durMs = strtoul(s, nullptr, 10);
  }
  xSemaphoreGive(lock);
}

// Phones only send the position now and then, so we count on from the last one.
static uint32_t positionNow(uint32_t now) {
  uint32_t p = shared.posMs + (shared.playing ? now - posAt : 0);
  return shared.durMs && p > shared.durMs ? shared.durMs : p;
}

static void onPlayStatus(esp_avrc_playback_stat_t st) {
  xSemaphoreTake(lock, portMAX_DELAY);
  uint32_t now = millis();
  shared.posMs = positionNow(now);
  posAt = now;
  shared.playing = st == ESP_AVRC_PLAYBACK_PLAYING;
  xSemaphoreGive(lock);
}

static void onPosition(uint32_t ms) {
  if (ms == 0xFFFFFFFF) return;  // "unknown"
  xSemaphoreTake(lock, portMAX_DELAY);
  shared.posMs = ms;
  posAt = millis();
  xSemaphoreGive(lock);
}

static void onConnection(esp_a2d_connection_state_t st, void*) {
  xSemaphoreTake(lock, portMAX_DELAY);
  shared.connected = st == ESP_A2D_CONNECTION_STATE_CONNECTED;
  if (!shared.connected) {
    shared.playing = false;
    shared.title[0] = shared.artist[0] = 0;
    shared.posMs = shared.durMs = 0;
  }
  xSemaphoreGive(lock);
}

static void onVolume(int v) {
  xSemaphoreTake(lock, portMAX_DELAY);
  if (shared.volume != v) volumeChanged = true;
  shared.volume = v;
  xSemaphoreGive(lock);
}

// Splits the sound into 8 bands (bass to treble) with simple low-pass filters.
static void onAudio(const uint8_t* data, uint32_t len) {
  static const float K[BARS] = {0.012f, 0.025f, 0.05f, 0.1f, 0.2f, 0.36f, 0.6f, 1.0f};
  static const float GAIN[BARS] = {3.0f, 4.0f, 5.0f, 6.0f, 8.0f, 11.0f, 15.0f, 20.0f};
  static float lp[BARS];
  float sum[BARS] = {0};
  const int16_t* s = (const int16_t*)data;
  int n = 0;
  for (uint32_t i = 0; i + 3 < len / 2; i += 4) {  // every other stereo sample is enough
    float x = (s[i] + s[i + 1]) * (0.5f / 32768.0f), prev = 0;
    for (int b = 0; b < BARS; b++) {
      lp[b] += (x - lp[b]) * K[b];
      sum[b] += fabsf(lp[b] - prev);
      prev = lp[b];
    }
    n++;
  }
  if (!n) return;
  for (int b = 0; b < BARS; b++) band[b] = sqrtf(sum[b] / n * GAIN[b]) * 0.9f;
}

// ---------------- Knob and buttons ----------------
static volatile int32_t encCount = 0;
static volatile uint8_t encLast = 0;

static void IRAM_ATTR onEncoder() {
  static const DRAM_ATTR int8_t STEP[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
  encLast = ((encLast << 2) | (digitalRead(PIN_ENC_A) << 1) | digitalRead(PIN_ENC_B)) & 15;
  encCount += STEP[encLast];
}

struct Button {
  uint8_t pin;
  bool down = false;
  uint32_t changed = 0;
  explicit Button(uint8_t p) : pin(p) {}
  bool pressed(uint32_t now) {
    bool d = digitalRead(pin) == LOW;
    if (d == down || now - changed < 25) return false;
    down = d;
    changed = now;
    return down;
  }
};
static Button btnPlay(PIN_ENC_BTN), btnPrev(PIN_BTN_PREV), btnNext(PIN_BTN_NEXT);
static uint32_t lastActive = 0;

static void handleControls(const PlayerState& s, uint32_t now) {
  static int32_t used = 0;
  int clicks = (encCount - used) / ENC_STEPS_PER_CLICK;
  if (clicks) {
    used += clicks * ENC_STEPS_PER_CLICK;
    int v = constrain((int)s.volume + clicks * VOLUME_STEP, 0, 127);
    bt.set_volume(v);
    onVolume(v);
    ui.showVolume();
    lastActive = now;
  }
  bool play = btnPlay.pressed(now), prev = btnPrev.pressed(now), next = btnNext.pressed(now);
  if (play || prev || next) lastActive = now;
  if (!s.connected) return;
  if (play) s.playing ? bt.pause() : bt.play();
  if (prev) bt.previous();
  if (next) bt.next();
}

// Remember the volume, but only write it once the knob has been still for 3 s.
static void saveVolume(uint8_t v, uint32_t now) {
  static int saved = -1, last = -1;
  static uint32_t since = 0;
  if (saved < 0) saved = v;
  if (v != last) { last = v; since = now; }
  if (v != saved && now - since > 3000) {
    prefs.putUChar("vol", v);
    saved = v;
  }
}

static void pushCanvas() {
  static uint16_t line[CW * 2];
  tft.startWrite();
  tft.setAddrWindow(0, 0, CW * 2, CH * 2);
  for (int y = 0; y < CH; y++) {
    const uint16_t* src = canvas.px + y * CW;
    for (int x = 0; x < CW; x++) line[x * 2] = line[x * 2 + 1] = src[x];
    tft.writePixels(line, CW * 2, true);
    tft.writePixels(line, CW * 2, true);
  }
  tft.endWrite();
}

void setup() {
  Serial.begin(115200);
  lock = xSemaphoreCreateMutex();
  prefs.begin("player", false);
  shared.volume = prefs.getUChar("vol", 50);

  tft.init();
  tft.setRotation(TFT_ROTATION);
  tft.setBrightness(200);

  for (int pin : {PIN_ENC_A, PIN_ENC_B, PIN_ENC_BTN, PIN_BTN_PREV, PIN_BTN_NEXT}) pinMode(pin, INPUT_PULLUP);
  encLast = (digitalRead(PIN_ENC_A) << 1) | digitalRead(PIN_ENC_B);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_A), onEncoder, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_B), onEncoder, CHANGE);

  i2s_pin_config_t pins = {};
  pins.mck_io_num = I2S_PIN_NO_CHANGE;
  pins.bck_io_num = PIN_I2S_BCLK;
  pins.ws_io_num = PIN_I2S_LRC;
  pins.data_out_num = PIN_I2S_DIN;
  pins.data_in_num = I2S_PIN_NO_CHANGE;
  bt.set_pin_config(pins);
  bt.set_stream_reader(onAudio, true);
  bt.set_avrc_metadata_attribute_mask(ESP_AVRC_MD_ATTR_TITLE | ESP_AVRC_MD_ATTR_ARTIST | ESP_AVRC_MD_ATTR_PLAYING_TIME);
  bt.set_avrc_metadata_callback(onMetadata);
  bt.set_avrc_rn_playstatus_callback(onPlayStatus);
  bt.set_avrc_rn_play_pos_callback(onPosition, 5);
  bt.set_on_connection_state_changed(onConnection);
  bt.set_on_volumechange(onVolume);
  bt.start(DEVICE_NAME, true);  // true = reconnect to the last phone
  bt.set_volume(shared.volume);
}

void loop() {
  static uint32_t last = millis();
  uint32_t now = millis();
  float dt = min((now - last) / 1000.0f, 0.1f);
  last = now;

  static PlayerState s;
  xSemaphoreTake(lock, portMAX_DELAY);
  s = shared;
  s.posMs = positionNow(now);
  xSemaphoreGive(lock);
  for (int i = 0; i < BARS; i++) s.bars[i] = band[i];

  handleControls(s, now);
  saveVolume(s.volume, now);
  if (volumeChanged) {  // changed from the phone
    volumeChanged = false;
    ui.showVolume();
  }
  if (s.playing) lastActive = now;
  static bool dim = false;
  if (dim != (now - lastActive > DIM_AFTER_MS)) {
    dim = !dim;
    tft.setBrightness(dim ? 20 : 200);
  }

  ui.render(canvas, s, dt);
  pushCanvas();
  uint32_t spent = millis() - now;
  if (spent < 33) delay(33 - spent);
}
