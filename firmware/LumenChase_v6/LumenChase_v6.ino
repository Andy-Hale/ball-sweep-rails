// ============================================================================
// LUMEN CHASE v6 — tilt the ball into the glowing zone. Dwell to score.
// KAM Conductive Filament Sub-System · 2026-08-15
// (Folder/file undated: Arduino IDE requires sketch names to start with a letter.)
//
// Hardware tonight: Test B wiring (GPIO34 sense), WS2815 on GPIO16, passive
// buzzer on GPIO25. Tomorrow's slots are marked:  >>> OLED <<<  and  >>> I2S <<<
//
// Game: 120 seconds. Zone starts 7 LEDs wide, shrinks to 1 by the end.
// Dwell 1s inside the zone to capture. Points per capture = 8 − zone width
// (1 pt early, 7 pts at the end — surviving the shrink is the whole game).
// Hold the ball steady anywhere for 1s in attract mode to start.
// High score persists in flash (NVS).
// ============================================================================
#include <Adafruit_NeoPixel.h>
#include <Preferences.h>

// ---- pins & calibration (from guide §7) ----
const int SENSE = 34, LED_PIN = 16, BUZZ = 25;
const int NUM_LEDS = 43;
const float CAL_C0 = 4095.0f, CAL_C1 = 0.0f, PIXEL_OFFSET = -1.0f;

// ---- game tuning ----
const uint32_t GAME_MS   = 120000UL;  // 2 minutes
const int      W_START   = 7;         // zone width at t=0 (LEDs)
const int      W_END     = 1;         // zone width at t=end
const uint32_t DWELL_MS  = 1000;      // hold time to capture
const uint32_t GRACE_MS  = 150;       // brief exits/dropouts forgiven
const int      MIN_JUMP  = 8;         // new zone spawns ≥ this far from ball
const uint32_t HOLD_TO_START_MS = 1000;

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);
Preferences prefs;

// ---- sensing ----
uint16_t sbuf[5], shist[8];
uint32_t n = 0;
bool  present = false;
float ballP   = -1.0f;      // continuous position in LED units

// ---- game state ----
enum GState { ATTRACT, COUNTDOWN, PLAY, GAMEOVER };
GState st = ATTRACT;
uint32_t stateT0 = 0, lastFrame = 0, lastTick = 0, lastPrint = 0, lastLoopMs = 0;
int   score = 0, high = 0;
float zoneC = 21.0f;  int zoneW = W_START;
uint32_t dwellStart = 0, lastInZone = 0;
bool  dwelling = false, newHigh = false;
float holdP = -1;  uint32_t holdT0 = 0;
int   lastSecLeft = -1;

// ============================================================================
// Sensing
// ============================================================================
uint16_t median5() {
  uint16_t s[5]; memcpy(s, sbuf, sizeof(s));
  for (uint8_t a = 0; a < 4; a++)
    for (uint8_t b = a + 1; b < 5; b++)
      if (s[b] < s[a]) { uint16_t t = s[a]; s[a] = s[b]; s[b] = t; }
  return s[2];
}

void updateSense() {
  uint16_t filt = median5();
  shist[(n / 4) % 8] = filt;
  uint16_t mn = 4095, mx = 0;
  for (uint8_t k = 0; k < 8; k++) { if (shist[k] < mn) mn = shist[k]; if (shist[k] > mx) mx = shist[k]; }
  present = (mx - mn) < 250;
  if (present)
    ballP = (filt - CAL_C0) * (NUM_LEDS - 1) / (CAL_C1 - CAL_C0) + PIXEL_OFFSET;
}

// ============================================================================
// Sound (buzzer tonight)                       >>> I2S: replace bodies <<<
// ============================================================================
void sfxBlip()    { tone(BUZZ, 880, 40); }
void sfxSpawn()   { tone(BUZZ, 523, 60); }
void sfxTickSec() { tone(BUZZ, 1200, 25); }
void sfxCapture(int pts) {                       // rising two-note, higher with value
  tone(BUZZ, 660 + pts * 60, 70); delay(80);
  tone(BUZZ, 990 + pts * 90, 90); delay(90);
  noTone(BUZZ);
}
void sfxCount(int k) { tone(BUZZ, k == 0 ? 1046 : 523, k == 0 ? 300 : 120); }
void sfxGameOver()   { tone(BUZZ, 392, 200); delay(220); tone(BUZZ, 262, 350); delay(350); noTone(BUZZ); }
void sfxHighScore() {                            // rising arpeggio ×2
  const uint16_t f[8] = {523, 659, 784, 1046, 659, 784, 1046, 1318};
  for (int i = 0; i < 8; i++) { tone(BUZZ, f[i], 90); delay(100); }
  noTone(BUZZ);
}

// ============================================================================
// Display stubs (Serial tonight)               >>> OLED: replace bodies <<<
// Layout tomorrow: countdown BIG, score small, high small (per Andy's spec)
// ============================================================================
void dispTimer(int secLeft) { Serial.printf("[TIMER] %d:%02d\n", secLeft / 60, secLeft % 60); }
void dispScore()            { Serial.printf("[SCORE] %d  (high %d)\n", score, high); }
void dispMsg(const char* m) { Serial.printf("[MSG] %s\n", m); }

// ============================================================================
// Zone logic
// ============================================================================
int widthForElapsed(uint32_t el) {
  int w = W_START - (int)((uint32_t)(W_START - W_END) * el / GAME_MS);
  return w < W_END ? W_END : w;
}

void clampZone() {
  float half = zoneW / 2.0f;
  if (zoneC - half < 0) zoneC = half;
  if (zoneC + half > NUM_LEDS - 1) zoneC = NUM_LEDS - 1 - half;
}

void spawnZone() {
  for (int tries = 0; tries < 40; tries++) {
    float c = random(0, NUM_LEDS);
    float half = zoneW / 2.0f;
    if (c - half < 0 || c + half > NUM_LEDS - 1) continue;
    if (present && fabsf(c - ballP) < MIN_JUMP) continue;
    zoneC = c; break;
  }
  clampZone();
  dwelling = false;
  sfxSpawn();
}

bool inZone() { return present && fabsf(ballP - zoneC) <= zoneW / 2.0f + 0.25f; }

// ============================================================================
// Rendering helpers
// ============================================================================
void ballGlow(uint32_t color, float halfw) {
  if (!present) return;
  int base = (int)floorf(ballP);
  for (int i = base - 2; i <= base + 3; i++) {
    if (i < 0 || i >= NUM_LEDS) continue;
    float w = 1.0f - fabsf((float)i - ballP) / halfw;
    if (w <= 0) continue;
    uint8_t r = (uint8_t)(((color >> 16) & 0xFF) * w);
    uint8_t g = (uint8_t)(((color >> 8) & 0xFF) * w);
    uint8_t b = (uint8_t)((color & 0xFF) * w);
    strip.setPixelColor(i, strip.gamma32(strip.Color(r, g, b)));
  }
}

void renderPlay(uint32_t now, uint32_t elapsed) {
  strip.clear();
  bool lastTen = (GAME_MS - elapsed) <= 10000;
  // zone: pulsing gold (red-gold flash in the last 10s)
  float pulse = 0.55f + 0.45f * sinf(now * 0.008f);
  int zLo = (int)ceilf(zoneC - zoneW / 2.0f), zHi = (int)floorf(zoneC + zoneW / 2.0f);
  float fill = dwelling ? (float)(now - dwellStart) / DWELL_MS : 0.0f;
  if (fill > 1) fill = 1;
  for (int i = zLo; i <= zHi; i++) {
    if (i < 0 || i >= NUM_LEDS) continue;
    // dwell progress converts zone LEDs to green from the edges inward
    float dEdge = fminf(i - zLo, zHi - i) + 1.0f;
    float need  = (zHi - zLo) / 2.0f + 1.0f;
    bool greened = dwelling && (fill >= dEdge / need * 0.999f);
    uint32_t c = greened ? strip.Color(0, 200, 30)
               : lastTen ? strip.Color((uint8_t)(255 * pulse), (uint8_t)(60 * pulse), 0)
                         : strip.Color((uint8_t)(255 * pulse), (uint8_t)(160 * pulse), 0);
    strip.setPixelColor(i, strip.gamma32(c));
  }
  ballGlow(0xFFFFFF, 2.0f);   // white ball glow rides over everything
  strip.show();
}

void renderAttract(uint32_t now) {
  strip.clear();
  float breathe = 0.35f + 0.30f * sinf(now * 0.002f);
  for (int i = 0; i < NUM_LEDS; i++) {
    uint16_t hue = (uint16_t)((uint32_t)i * 54613UL / (NUM_LEDS - 1) + now * 6);
    strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(hue, 255, (uint8_t)(255 * breathe))));
  }
  ballGlow(0xFFFFFF, 2.5f);
  strip.show();
}

void renderSparkle(uint32_t now) {           // high-score celebration
  strip.clear();
  for (int k = 0; k < 12; k++) {
    int i = random(0, NUM_LEDS);
    strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(random(0, 65535), 255, 255)));
  }
  strip.show();
}

// ============================================================================
void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(SENSE, ADC_11db);
  pinMode(BUZZ, OUTPUT);
  randomSeed(esp_random());
  strip.begin(); strip.setBrightness(60);
  strip.clear(); strip.show();
  prefs.begin("lumen", false);
  high = prefs.getInt("high", 0);
  Serial.printf("LUMEN CHASE v6 — high score %d. Hold ball steady to start.\n", high);
  stateT0 = millis();
}

void loop() {
  sbuf[n % 5] = analogRead(SENSE);
  if (n % 4 == 3) {                           // 500 Hz game logic
    updateSense();
    uint32_t now = millis();
    uint32_t dt  = now - lastLoopMs; lastLoopMs = now;

    switch (st) {

    case ATTRACT:
      if (now - lastFrame >= 12) { renderAttract(now); lastFrame = now; }
      // hold-steady-to-start (the ball is the start button)
      if (present) {
        if (holdP < 0 || fabsf(ballP - holdP) > 1.5f) { holdP = ballP; holdT0 = now; }
        else if (now - holdT0 >= HOLD_TO_START_MS) {
          st = COUNTDOWN; stateT0 = now; holdP = -1;
          dispMsg("GET READY");
        }
      } else holdP = -1;
      break;

    case COUNTDOWN: {
      // 3..2..1..GO over ~2.8s, bars shrinking from both ends
      uint32_t el = now - stateT0;
      int k = 3 - (int)(el / 800);
      if (now - lastTick >= 800 || lastTick < stateT0) { sfxCount(k == 0 ? 0 : k); lastTick = now; }
      strip.clear();
      int bar = (k > 0) ? k * 6 : 0;
      for (int i = 0; i < bar; i++) {
        strip.setPixelColor(i, strip.Color(200, 200, 200));
        strip.setPixelColor(NUM_LEDS - 1 - i, strip.Color(200, 200, 200));
      }
      strip.show();
      if (el >= 2800) {
        st = PLAY; stateT0 = now; score = 0; newHigh = false;
        zoneW = W_START; spawnZone(); dwelling = false; lastSecLeft = -1;
        dispScore();
      }
      break; }

    case PLAY: {
      if (!present) stateT0 += dt;            // ball off track → timer freezes (anti-frustration)
      uint32_t elapsed = now - stateT0;
      if (elapsed >= GAME_MS) {               // time!
        st = GAMEOVER; stateT0 = now;
        newHigh = (score > high);
        if (newHigh) { high = score; prefs.putInt("high", high); }
        dispMsg(newHigh ? "NEW HIGH SCORE!" : "GAME OVER");
        dispScore();
        if (newHigh) sfxHighScore(); else sfxGameOver();
        break;
      }
      // zone width shrinks with time (7 → 1 over the 2 minutes)
      int w = widthForElapsed(elapsed);
      if (w != zoneW) { zoneW = w; clampZone(); }
      // dwell logic with grace window (micro-dropouts and wobble forgiven)
      if (inZone()) {
        lastInZone = now;
        if (!dwelling) { dwelling = true; dwellStart = now; }
        if (now - dwellStart >= DWELL_MS) {   // CAPTURE!
          int pts = 8 - zoneW;
          score += pts;
          sfxCapture(pts);
          dispScore();
          spawnZone();
        }
      } else if (dwelling && now - lastInZone > GRACE_MS) {
        dwelling = false;
      }
      // per-second timer tick + last-10s urgency
      int secLeft = (int)((GAME_MS - elapsed) / 1000);
      if (secLeft != lastSecLeft) {
        lastSecLeft = secLeft;
        dispTimer(secLeft);
        if (secLeft <= 10 && secLeft > 0) sfxTickSec();
      }
      if (now - lastFrame >= 8) { renderPlay(now, elapsed); lastFrame = now; }
      break; }

    case GAMEOVER:
      if (now - lastFrame >= (newHigh ? 45 : 12)) {
        if (newHigh) renderSparkle(now);
        else {                                 // score shown as a green bar vs. high
          strip.clear();
          int bar = high > 0 ? (int)((float)score / high * NUM_LEDS) : score;
          if (bar > NUM_LEDS) bar = NUM_LEDS;
          for (int i = 0; i < bar; i++) strip.setPixelColor(i, strip.Color(0, 160, 40));
          strip.show();
        }
        lastFrame = now;
      }
      if (now - stateT0 >= (newHigh ? 6000 : 4000)) { st = ATTRACT; holdP = -1; }
      break;
    }

    if (now - lastPrint > 250) { lastPrint = now; }   // (cal readout retired in v6)
  }
  n++;
  delayMicroseconds(500);
}
