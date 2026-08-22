# ESP32 on macOS — Setup + Plotter Session Guide

**Project:** KAM — shared tooling (first use: Conductive Filament rail tests)
**Date:** 2026-08-08
**Audience:** Andy (CLI-comfortable; new to the Arduino/ESP32 toolchain)
**Boards:** HiLetgo ESP-WROOM-32 (38-pin, CP2102 USB-serial)

---

## 1. Install the Toolchain (~10 minutes)

### 1.1 Arduino IDE 2.x

```bash
brew install --cask arduino-ide
```

(No Homebrew? Download the .dmg from arduino.cc/en/software.) The IDE is the right tool here specifically because the **Serial Plotter is built in** — it's our chart recorder. `arduino-cli` exists for later automation/OTA workflows, but start GUI.

### 1.2 ESP32 board support

1. Arduino IDE → **Settings** → *Additional boards manager URLs* → paste:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
2. **Tools → Board → Boards Manager** → search `esp32` → install **"esp32 by Espressif Systems"** (a few hundred MB, takes a couple minutes).

### 1.3 USB driver check

Plug the board in — **using a data-capable micro-USB cable.** (Charge-only cables are the #1 "my board is dead" false alarm; if in doubt, use a cable that has synced a phone.)

```bash
ls /dev/cu.*
```

Expect a new entry like `/dev/cu.usbserial-0001`. Recent macOS versions usually drive the CP2102 natively. If nothing appears: install the **Silicon Labs CP210x VCP driver** (silabs.com → CP210x USB to UART Bridge VCP Drivers → macOS), approve it under **System Settings → Privacy & Security → allow system extension**, replug, re-check. The device may then appear as `/dev/cu.SLAB_USBtoUART` — also fine.

### 1.4 Board selection

**Tools → Board → esp32 → "ESP32 Dev Module"**, **Tools → Port →** your `/dev/cu.usbserial…` entry. All other Tools defaults are fine.

### 1.5 Upload gotcha (reference note — nothing to do yet)

This applies during the upload you'll perform in Section 2: if the console hangs at `Connecting........____`, hold the board's **BOOT** button until transfer starts, then release. Most boards auto-enter the bootloader; some units need the button.

---

## 2. The Sketch (both tests use this same code)

**To flash it:** File → New Sketch, select-all and paste the code below over the default template, then click the **→ Upload** button (the right-arrow icon; the ✓ icon only compiles without flashing). A successful upload prints the detected chip (`Chip is ESP32-D0WDQ6... Features: WiFi, BT, Dual Core`) and ends with `Hard resetting via RTS pin`.

```cpp
// KAM rail test — Serial Plotter as chart recorder
// Test A (detection) and Test B (analog position): same sketch, different clips.
// Tools > Serial Plotter, 115200 baud. Two series: raw, filt.

const int SENSE = 34;               // input-only ADC1 pin — external circuit sets the voltage
uint16_t buf[5];
uint32_t n = 0;

uint16_t median5() {
  uint16_t s[5]; memcpy(s, buf, sizeof(s));
  for (uint8_t a = 0; a < 4; a++)
    for (uint8_t b = a + 1; b < 5; b++)
      if (s[b] < s[a]) { uint16_t t = s[a]; s[a] = s[b]; s[b] = t; }
  return s[2];
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);                    // 0–4095
  analogSetPinAttenuation(SENSE, ADC_11db);    // ~0–3.3V range (top ~10% compresses)
}

void loop() {
  buf[n++ % 5] = analogRead(SENSE);            // ~2 kHz sampling
  if (n % 4 == 0)                              // plot at ~500 Hz (keeps 115200 baud happy)
    Serial.printf("raw:%u\tfilt:%u\n", buf[(n - 1) % 5], median5());
  delayMicroseconds(500);
}
```

Upload, then **Tools → Serial Plotter**, baud 115200. Two traces appear: raw and median-filtered.

---

## 3. Test A — Detection / Dropout Count (ProtoPasta rig)

### Before wiring: where the power comes from

**Everything in this circuit comes from pins on the ESP32 board itself, powered by its USB cable. No external power supply, no earth ground.**

- **"3.3V"** = the pin labeled **3V3** (or 3.3V) on the board — the board's own regulated supply output. Do *not* use the pin labeled 5V or VIN.
- **"GND"** = any pin labeled **GND** (the board has two or three; all identical). This is just the board's common reference point — nothing connects to mains, water pipes, or the planet.
- **GPIO 34** = the pin labeled **34** on the silkscreen.
- Safety: at 3.3V through a 100k resistor, the maximum current anywhere in this circuit is 33 microamps. Nothing can shock you and nothing can be damaged by clipping things in the wrong order.

### Wiring (3 board pins, 1 resistor, breadboard + alligator jumpers)

```
ESP32 board (USB cable = the only power source)

 [3V3 pin] ────[100kΩ resistor]────●
                                   │
 [pin 34] ─────────────────────────●────→ alligator → Rail A pad (either end)
                                   
 [GND pin] ─────────────────────────────→ alligator → Rail B pad (either end)

 ● = one shared junction (a single breadboard row joining all three)
```

Step by step on the breadboard:

1. Jumper from the **3V3** pin to an empty breadboard row.
2. **100k resistor** from that row to a second row. (Resistors have no polarity — either orientation is fine. Two stock 10k's in series = 20k also works, with compressed contrast.)
3. Jumper from the second row to **pin 34**.
4. Alligator jumper from the second row to **Rail A's pad** (either end of the rail).
5. Jumper + alligator from any **GND** pin to **Rail B's pad** (either end).

### What the circuit is doing, in words

The resistor gently holds pin 34 up at 3.3V, so with no ball the plotter reads pegged (~4095). When the ball bridges the two rails, pin 34 suddenly has a path to GND through the rails — resistor and rails form a voltage divider — and the pin sags to ~0.3–0.5V. Ball on = low, ball off = high. That's the whole trick.

Tape the clip leads down — a wobbling clip reads as a fake dropout.

### Expected (from your measured 9.8–17.5kΩ closures)

| State | ADC counts (100k pull-up) |
|-------|--------------------------|
| No ball | pegged ~4095 |
| Ball on rails | ~370–610 |
| Dropout | spike toward 4095 |

### Procedure

Static ball first (sanity check on the plotter with the Section 2 sketch), then switch to **sketch v2 below** for the 20 free rolls — it counts dropouts in firmware and prints one summary line per roll, so nothing depends on catching numbers by eye. **Pass: closed ≥99% of transit.** Note the slope angle used.

### 3.5 Sketch v2 — Automatic Per-Roll Summaries (use Serial MONITOR, not Plotter)

Flash this over v1 (same wiring). It watches for the ball's arrival, counts every sample during transit, classifies open excursions as dropouts, detects the ball leaving (150ms continuously open), and prints one line per roll. Roll 20 times, read 20 lines.

```cpp
// KAM rail test v2.1 — roll summaries + longest-gap position tag.
// Tools > Serial Monitor @ 115200.
const int SENSE = 34;
const uint16_t THRESH = 2000;      // reading below this = ball in contact
const uint32_t END_GAP_MS = 150;   // open this long = ball has left the track

bool inTransit = false, inGap = false;
uint32_t tStart, tLastClosed, roll = 0;
uint32_t nSamples, nOpen, nDropouts, runOpen, maxRunOpen, maxGapAt;
uint32_t minV, sumClosed, nClosed;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(SENSE, ADC_11db);
  Serial.printf("v2.1 ready. Threshold=%u, end gap=%lums. Roll when ready.\n",
                THRESH, (unsigned long)END_GAP_MS);
}

void loop() {
  uint16_t v = analogRead(SENSE);
  uint32_t now = millis();

  if (!inTransit) {
    if (v < THRESH) {                          // ball arrived
      inTransit = true; inGap = false;
      tStart = now; tLastClosed = now;
      nSamples = nOpen = nDropouts = runOpen = maxRunOpen = maxGapAt = 0;
      sumClosed = 0; nClosed = 0; minV = 4095;
    }
  } else {
    nSamples++;
    if (v < THRESH) {                          // contact
      tLastClosed = now;
      if (inGap) {                             // a dropout just ended
        if (runOpen > maxRunOpen) { maxRunOpen = runOpen; maxGapAt = now - tStart; }
        inGap = false; runOpen = 0;
      }
      if (v < minV) minV = v;
      sumClosed += v; nClosed++;
    } else {                                   // open: dropout — or the exit
      if (!inGap) { inGap = true; nDropouts++; runOpen = 0; }
      runOpen++; nOpen++;
      if (now - tLastClosed > END_GAP_MS) {    // ball has left
        nDropouts--;                           // trailing gap was the exit, not a dropout
        nOpen -= runOpen; nSamples -= runOpen;
        uint32_t ms = tLastClosed - tStart;
        float closedPct = nSamples ? 100.0f * (nSamples - nOpen) / nSamples : 0.0f;
        roll++;
        Serial.printf("Roll %lu: %lums, closed %.2f%%, dropouts %lu "
                      "(longest %.1fms, longestAt %lums = %.0f%%), minADC %lu, avgClosed %lu\n",
                      (unsigned long)roll, (unsigned long)ms, closedPct,
                      (unsigned long)nDropouts, maxRunOpen * 0.5f,
                      (unsigned long)maxGapAt, ms ? 100.0f * maxGapAt / ms : 0.0f,
                      (unsigned long)minV,
                      (unsigned long)(nClosed ? sumClosed / nClosed : 0));
        inTransit = false; inGap = false;
      }
    }
  }
  delayMicroseconds(500);                      // ~2 kHz sampling
}
```

Example output: `Roll 7: 2334ms, closed 99.61%, dropouts 6 (longest 3.5ms, longestAt 213ms = 9%), minADC 12, avgClosed 264`

`longestAt` = when the longest gap *ended*, as ms since transit start and % of transit. Release transients should report in the first ~15%; track defects report at a repeatable %.

Notes: a statically placed-then-lifted ball also prints a line (its "transit" is the placement duration) — useful for settling observations, just don't count it among the 20. `avgClosed` per roll is a free contact-quality trend metric across the session.

### 3.6 Optional: Save a Log File (corrected 2026-08-08 — the stty+cat method fails on macOS)

**Easiest method, no plumbing:** the Serial Monitor's scrollback is selectable text. Click in it, **Cmd-A, Cmd-C**, paste into TextEdit, save. Twenty summary lines don't need a pipeline.

**Terminal capture, corrected:** the naive `stty` + `cat | tee` approach fails two ways on macOS — (1) the port is exclusive, so if the IDE Monitor/Plotter is still open, `cat` dies with "Resource busy" *while `tee` still creates its output file* → an empty log and an easy-to-miss error; (2) macOS reverts tty settings when the device closes, so the separate `stty` call doesn't reliably stick for `cat`'s re-open. Use `screen`, which sets the baud atomically and has built-in logging:

```bash
cd ~/Desktop && screen -L /dev/cu.usbserial-0001 115200
```

Output records to `screenlog.0` in the directory where you launched it. Quit screen with **Ctrl-A, then K**, confirm `y`. IDE Monitor/Plotter must be closed first — one program owns the port at a time. Note: opening the port resets the ESP32 (normal — you'll see the boot banner, then v2's "Ready" line).

### 3.7 If the Arduino IDE locks up during monitoring (added 2026-08-09)

Observed: IDE freezes/goes dark after a roll, requiring force quit. The IDE 2.x monitor is known to hang the app when the serial port hiccups while open — a cable tug or bench bump during a roll can drop the CP2102 off the USB bus momentarily, and that's all it takes. Secondary causes: v1 (500 lines/s) streaming into the Monitor for long periods (slow Electron memory choke), or macOS sleep closing the port.

**Standard practice from here: IDE for flashing, `screen` for test sessions.**

```bash
cd ~/Desktop && caffeinate -dims screen -L /dev/cu.usbserial-0001 115200
```

- `caffeinate` prevents sleep for the session; `screen -L` logs to `screenlog.0` — no data lost to a frozen window.
- On connect you'll see the boot banner. **Sketch identity check:** v2 prints one `Ready…` line then goes quiet; v1 firehoses numbers. Firehose = re-flash v2.
- If screen exits mid-session with `[screen is terminating]`, the USB link physically dropped — investigate cable/connector, not software.
- Give the USB cable slack, route it away from the roll path, tape the board down.

---

## 4. Test B — Analog Position (same rig, re-clip only!)

Your 4-pad geometry is secretly a full 3-wire analog position sensor. Rail A becomes the voltage divider; Rail B becomes the zero-current pickup wiper.

### Wiring (3 clips, no resistor — same board pins as Test A, still no external supply)

```
[3V3 pin] ───→ alligator → Rail A, pad 1
[GND pin] ───→ alligator → Rail A, pad 2      ← Rail A (4.96k) is now the divider
[pin 34] ────→ alligator → Rail B, either pad ← Rail B is the pickup (~zero current)
```

Optional but recommended if you have one: 100nF from GPIO 34 to GND (noise reservoir).

### Why contact resistance vanishes here

The ADC draws ~nothing through the ball contact and Rail B, so their 3–10kΩ drops ≈ 0V. The reading is set purely by *where* the ball taps Rail A's divider. This is the fix for the ±60–130mm error inherent in the 2-wire scheme.

### Expected (ProtoPasta rig, positions measured from the GND-clipped end)

| Ball position | Volts | ADC counts |
|---------------|-------|-----------|
| 25mm | 0.28V | ~350 |
| 150mm | 1.68V | ~2080 |
| 270mm | 3.02V | ~3740 (near ADC clip — top of range compresses) |
| No ball | floating — filt trace holds last value, raw drifts | n/a |

≈ **14 counts per mm.** Slide the ball slowly end to end: clean ramp. Roll it: a smooth sweep whose slope is velocity and slope-sign is direction. That's the entire #1B thesis on your bench today.

---

## 5. When the Amolen Twin Finishes (~14h print)

Run the identical battery. Predictions for the same 2×4×295mm geometry:

| Measurement | ProtoPasta (measured) | Amolen (predicted, ±2×) |
|-------------|----------------------|------------------------|
| Rail end-to-end | 4.96k / 6.61k | **~0.5–0.7kΩ** |
| Same-end 2-wire slope | ~31 Ω/mm | ~3.5 Ω/mm |
| Ball contact offset | ~3–4kΩ each | **headline unknown — measure!** |
| Test B counts/mm | ~14 | ~14 (identical — ratiometric, resistivity cancels) |

Note that last row: analog position **resolution doesn't care about filament resistivity** — the ratio is geometric. What Amolen buys is a stiffer, lower-impedance divider (~0.5k vs ~5k): more noise-immune, faster to sample, less loading sensitivity — the properties that matter at 1m lengths and loop speeds. Test B on Amolen draws ~6mA from the 3.3V pin — trivial.

---

## 6. Sound — the Rolling-Ball Theremin (Test B wiring + buzzer)

### 6.1 Which kind of buzzer do you have? (10-second test)

Touch it briefly across 3V3 and GND:

- **Steady beep** = *active* buzzer (internal oscillator, fixed pitch). It can't change pitch — but it can still demo speed as a geiger-style click *rate* (see note at end).
- **Single click only** = *passive* buzzer/piezo — pitch = drive frequency. This is the one that sings.

Second check for passive types: a **piezo** (flat disc, high impedance) can be driven straight from a GPIO. A **magnetic** passive buzzer (small can with a coil, 16–42Ω) will be very quiet and warm driven directly — that one waits for the 2N2222s in your parts order.

### 6.2 Wiring

Keep the full Test B wiring (rail A pads → 3V3/GND, rail B → GPIO 34). Add: buzzer **+** → **GPIO 25**, buzzer **−** → **GND**. (Bare piezos have no polarity.)

### 6.3 Sketch v3 — pitch from position or speed

`MODE 1`: the track becomes a theremin — pitch *is* position, a rising four-octave glissando as the ball rolls toward the exit, droning wherever it rests. `MODE 2`: pitch follows |speed|.

```cpp
// v3 rolling-ball theremin — Test B wiring + passive buzzer on GPIO 25
#define MODE 1                 // 1 = pitch follows POSITION, 2 = pitch follows SPEED
const int SENSE = 34, BUZZ = 25;
uint16_t buf[5], hist[8];
uint32_t n = 0, lastTone = 0;

uint16_t median5() {
  uint16_t s[5]; memcpy(s, buf, sizeof(s));
  for (uint8_t a = 0; a < 4; a++)
    for (uint8_t b = a + 1; b < 5; b++)
      if (s[b] < s[a]) { uint16_t t = s[a]; s[a] = s[b]; s[b] = t; }
  return s[2];
}

void setup() {
  analogReadResolution(12);
  analogSetPinAttenuation(SENSE, ADC_11db);
  pinMode(BUZZ, OUTPUT);
}

void loop() {
  buf[n % 5] = analogRead(SENSE);
  if (n % 4 == 3) {                          // 500 Hz update rate
    uint16_t filt = median5();
    hist[(n / 4) % 8] = filt;
    uint16_t mn = 4095, mx = 0;
    for (uint8_t k = 0; k < 8; k++) { if (hist[k] < mn) mn = hist[k]; if (hist[k] > mx) mx = hist[k]; }
    bool present = (mx - mn) < 250;          // ball = stable ±10; floating pin swings hundreds
    if (!present) noTone(BUZZ);
    else {
#if MODE == 1
      float f = 120.0f * powf(2.0f, filt / 1024.0f);              // ~120 Hz → ~1.9 kHz
#else
      int16_t d = (int16_t)filt - (int16_t)hist[((n / 4) + 1) % 8];  // Δcounts over ~14ms
      float cps = fabsf(d) / 0.014f;                               // counts per second
      float f = 150.0f * powf(2.0f, constrain(cps, 0.0f, 4000.0f) / 900.0f);
#endif
      if (millis() - lastTone >= 20) { tone(BUZZ, (uint16_t)f); lastTone = millis(); }
    }
  }
  n++;
  delayMicroseconds(500);
}
```

Notes: exponential frequency mapping = perceptually linear pitch (each ~1000 counts of position ≈ one octave — musical, not siren-like). The ball-present discriminator uses *stability*, not level — with the ball the reading sits within ±10 counts, while the floating pin sweeps hundreds per mains cycle, so no capacitor is needed for reliable muting. If `tone()` doesn't compile on your core, the fallback is `ledcAttach(BUZZ, 2000, 10); ledcWriteTone(BUZZ, f);`.

Expected result, MODE 1: silence → ball placed → steady drone at that position's pitch → roll → smooth rising sweep to the exit → silence. On the loop track someday, this same mapping is the wah-wah-per-revolution.

**Active-buzzer fallback:** replace the `tone/noTone` lines with rhythmic gating — `digitalWrite(BUZZ, HIGH)` for 10ms bursts at a repetition rate proportional to `filt` or `cps`. Fixed pitch, but the *rate* conveys position/speed — the geiger-counter aesthetic from the feasibility doc's Tier-1 tone concept.

### 6.4 Standalone operation (no Mac)

Flashed firmware runs at power-up; the computer is only the programmer. Power options: **(a)** any 5V USB phone charger into the micro-USB port — the simple answer; **(b)** KAM-standard: 12V wall adapter → buck converter *pre-set to 5.0V with the DMM* → VIN pin. **Never 12V directly into VIN** (cooks the onboard regulator); never feed the 3V3 pin unless from a true regulated 3.3V source. All sensor wiring is board-relative and stays unchanged. Note: off the Mac, the system floats relative to earth, so no-ball hum pickup changes character — the stability-based mute should hold, but if the buzzer chirps at an empty track, raise the `250` threshold.

## 7. Light — Position-Chase LED Strip (WS2815, sketch v4)

Goal: the single LED nearest the ball lights as it rolls. Same Test B sensing, photons out.

### 7.1 Library (one-time)

Arduino IDE → **Tools → Manage Libraries** → search `Adafruit NeoPixel` → Install. (WS2815 speaks the WS2812 800kHz protocol; on ESP32 this library drives it via the RMT peripheral — non-blocking, solid.)

### 7.2 Wiring

![WS2815 wiring diagram](20260810_ws2815_wiring_diagram.png)

*Diagram: `20260810_ws2815_wiring_diagram.png` (PNG for Preview/Quick Look; editable SVG source alongside). Red = 12V (strip only), black = ground (all joined at the junction dot), orange = 3.3V data through the 330Ω. Gray = the existing Test B wiring, untouched.*

**Breadboard row map** (Andy's bench: ESP32 straddling two breadboards, USB toward you, row 1 at the USB end on both boards — the 5V pin sits in LEFT row 1 and the CLK pin in RIGHT row 1, which identifies the board as the standard 38-pin DevKitC layout):

| Connection | Breadboard row | (silk name) |
|------------|---------------|-------------|
| Rail A pad 1 — divider drive | **LEFT row 19** | 3V3 |
| Rail A pad 2 — divider ground | **LEFT row 6** | GND |
| Rail B — pickup | **LEFT row 15** | GPIO 34 |
| Buzzer + | **LEFT row 11** | GPIO 25 |
| LED data → 330Ω → strip DI | **RIGHT row 8** | GPIO 16 |
| Common ground (PSU−, strip GND) | **RIGHT row 13** | GND |
| Spare grounds (same net) | RIGHT row 19, LEFT row 6 | GND |
| Reference only | LEFT row 1 | 5V |
| **NEVER connect** | LEFT rows 2–4, RIGHT rows 1–3 | internal flash pins |

*Validity check before wiring (10 seconds): the pin in LEFT row 19 should be silkscreened "3V3" and RIGHT row 19 "GND". If both match, every row number above is correct. If either differs, stop and tell Claude what the silk says — the board is a different variant and the map needs rebuilding.*

**Assembly clarifications (2026-08-10 Q&A):**

- The 1000µF cap sits across 12V/GND **at the strip's input pads** (local charge reservoir — it must live next to the consumer), not back at the PSU. Stripe (−) to GND.
- BI → the strip's own GND pad via the shortest jumper. Same net as the diagram shows; short and local wins.
- RIGHT row 19 (GND spare) may stay empty — all GND pins are internally joined; one wire from RIGHT row 13 to the junction covers common ground. **LEFT row 19 is 3V3 — never connect any 3V3/5V pin to ground.**
- Wire gauge: 22AWG stranded for strip power/ground (max ~0.9A, ~0.1V/m drop — fine); 22–26AWG or Dupont jumpers for data, sense, and buzzer. **Route the strip's 12V directly PSU→strip pigtail — never through the breadboard** (breadboard rails are ~1–2A with unreliable contact). Only data and the common-ground reference wire visit the breadboard.
- The 330Ω **may live on the breadboard** — unlike the cap, its job is waveform damping, not charge delivery, and driver-end placement is textbook source termination. At bench wire lengths (≤~50cm) driver-end vs. strip-end are electrically indistinguishable. (The earlier "near the strip end" note reflected NeoPixel folk practice for long lines; superseded at this scale.) 18" power leads: ~20mV drop at full load — a non-issue.

**Golden rule: the strip's 12V NEVER touches the ESP32. The grounds ALWAYS do.** A missing common ground is the #1 cause of "my strip shows garbage."

```
12V PSU (+) ────────────────→ Strip 12V (red wire)
12V PSU (−) ───────┬────────→ Strip GND
                   └────────→ ESP32 GND pin        ← COMMON GROUND — mandatory
ESP32 GPIO 16 ──[330Ω]──────→ Strip DI (data in)
Strip BI ───────────────────→ Strip GND            (backup data line, unused)
[1000µF electrolytic] across Strip 12V/GND at the input end — MIND THE POLARITY (stripe = negative)
ESP32 powered by USB as usual. All Test B clips stay in place. Buzzer may stay on GPIO 25.
```

Details: check the **arrow printed on the strip** — data flows one direction only; connect at the arrow's tail. The 330Ω (from your kit) sits close to the strip end of the data wire. Keep the data wire short (<30cm) for the first test. Power off the 12V supply while wiring; the cap absorbs the turn-on surge.

**3.3V data note:** WS2815 input threshold (~2.7V typical) usually accepts the ESP32's 3.3V directly with a short wire — try it first. If you see flicker or wrong colors: look in the component kit for a **74HCT125 / 74HCT245** (must be HCT or AHCT, not plain HC), power it from the ESP32's 5V/VIN pin, and pass the data signal through one gate. That's the level shifter. (Plain HC parts at 5V legally need 3.5V inputs — they may work, but they're not honest about it.)

**Current:** one lit pixel ≈ 15mA plus ~1mA/pixel quiescent — a 60-LED strip idles around 60mA. Any 12V supply ≥1A is loafing. Unplug the 12V when not in use; addressable strips sip standby current forever.

### 7.3 Calibration — two points, in LED space

The elegant trick: calibrate counts directly to LED indices, skipping millimeters entirely.

1. Flash sketch v4 with placeholder `CAL_C0/CAL_C1`, open Serial Monitor (115200) — it prints the filtered reading every 250ms.
2. Hold the ball on the rails **beside the first LED** → note the number → that's `CAL_C0`.
3. Hold it **beside the last LED** → that's `CAL_C1`.
4. Enter both, set `NUM_LEDS` to your strip's count, re-flash. Done — clip offsets, ADC nonlinearity, strip alignment all absorbed in one step.

### 7.4 Sketch v4 — the chase

```cpp
// v4 position-chase: the LED nearest the ball lights. Test B wiring + WS2815 on GPIO 16.
#include <Adafruit_NeoPixel.h>

const int SENSE = 34, LED_PIN = 16;
const int NUM_LEDS = 43;                    // Andy's strip, calibrated 2026-08-10
const float CAL_C0 = 4095.0f;               // ball beside FIRST LED (strip runs opposite count direction — descending cal is legal)
const float CAL_C1 = 0.0f;                  // ball beside LAST LED
const int PIXEL_OFFSET = -1;                // registration trim: negative shifts the dot toward the DI end, positive away (2026-08-10: −1 matches Andy's rig)
const uint32_t BALL_COLOR = 0x00FFFFFF;     // white; try 0x00FF2000 for amber

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);
uint16_t buf[5], hist[8];
uint32_t n = 0, lastPrint = 0;
int lastIdx = -2;

uint16_t median5() {
  uint16_t s[5]; memcpy(s, buf, sizeof(s));
  for (uint8_t a = 0; a < 4; a++)
    for (uint8_t b = a + 1; b < 5; b++)
      if (s[b] < s[a]) { uint16_t t = s[a]; s[a] = s[b]; s[b] = t; }
  return s[2];
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(SENSE, ADC_11db);
  strip.begin();
  strip.setBrightness(60);                  // gentle on eyes and supply; 0–255
  strip.clear(); strip.show();
}

void loop() {
  buf[n % 5] = analogRead(SENSE);
  if (n % 4 == 3) {                         // 500 Hz position updates
    uint16_t filt = median5();
    hist[(n / 4) % 8] = filt;
    uint16_t mn = 4095, mx = 0;
    for (uint8_t k = 0; k < 8; k++) { if (hist[k] < mn) mn = hist[k]; if (hist[k] > mx) mx = hist[k]; }
    bool present = (mx - mn) < 250;         // stability discriminator (see §6.3)

    int idx = -1;
    if (present) {
      idx = (int)lroundf((filt - CAL_C0) * (NUM_LEDS - 1) / (CAL_C1 - CAL_C0)) + PIXEL_OFFSET;
      if (idx < 0) idx = 0;
      if (idx >= NUM_LEDS) idx = NUM_LEDS - 1;
    }

    if (idx != lastIdx) {                   // only touch the strip when the pixel changes
      strip.clear();
      if (idx >= 0) strip.setPixelColor(idx, BALL_COLOR);
      strip.show();
      lastIdx = idx;
    }

    if (millis() - lastPrint > 250) {       // calibration readout
      Serial.println(filt);
      lastPrint = millis();
    }
  }
  n++;
  delayMicroseconds(500);
}
```

Expected: dark strip → place the ball → one pixel lights beside it → roll → the dot glides down the strip in lockstep and winks out at the exit. At ~135mm/s on a 60/m strip the index advances every ~120ms — buttery. Position noise (±1mm) is a tenth of a pixel; the dot will not jitter.

### 7.5 First-Light Troubleshooting (added 2026-08-10)

**Boot self-test** — add to `setup()` after `strip.setBrightness(60);`:

```cpp
  strip.fill(strip.Color(255, 0, 0)); strip.show(); delay(400);   // RED
  strip.fill(strip.Color(0, 255, 0)); strip.show(); delay(400);   // GREEN
  strip.fill(strip.Color(0, 0, 255)); strip.show(); delay(400);   // BLUE
  strip.clear(); strip.show();
```

Outcomes: **R→G→B in order** = light chain + color order proven (dot at wrong end afterward = swap CAL_C0/CAL_C1). **Wrong color order** = change the `NEO_GRB` constant to match (report the observed order). **Nothing** = hardware, DMM in this order: (1) ~12V across strip pads, (2) continuity GPIO 16 → 330Ω → DI pad — and confirm you're at the data arrow's *tail*, (3) ~0V between ESP32 GND and strip GND (common ground).

**Calibration results (2026-08-10, Andy's rig):** CAL 4095→0 over 43 LEDs. ADC saturation dead zones measured: ~7mm at the top end (clip ≈3.2V) and ~4mm at the bottom (floor ≈0.05V) — dot pins to the end pixels there, ~4% of travel, invisible at speed. Optional full-span fix: ~470Ω pad resistor at each end of the divider (3V3→pad1 and GND→pad2) to keep the live range inside the ADC's honest window.

**Mapping symptoms decoder:** dot moves opposite the ball = CAL constants in the wrong order (measured cal fixes automatically — descending values are legal). Dot moves too fast/slow with the center about right = CAL span too small/large. Both cured by actually performing §7.3 — the placeholders are guesses. Values outside 0–4095 are valid line-fit parameters.

**Field notes from the build (2026-08-10):** a barrel-to-screw-terminal adapter with **no center-pin continuity** (dead out of the bag) produced 12V at the PSU plug but 0V at the terminals — always verify adapters standalone before blaming the circuit.

**Field notes from the bring-up (2026-08-10):** an under-seated ESP32 on fresh breadboards caused all left-column connections to float — symptom was position-independent hum on the sense pin even with the ball present (zero-clamped sine, slow beat period from 60Hz aliasing against the 250ms print cadence). Fix: firm push over the header rows until pins sink fully. The DMM voltage-walk (Rail A pad 1 = 3.3V, pad 2 = 0V, Rail B = position voltage) localizes any such break in four probes. Remember the strip is dark until 12V is applied — v4 clears it at boot by design.

Upgrades when the plain chase is working (each is a few lines): a fading comet tail behind the dot; color mapped to speed; `#define` the §6 theremin back in for synchronized light + sound — at which point the test rig is a complete one-node preview of the mesh's nervous system.

### 7.6 Sketch v5 — Rainbow Glow + Theremin (2026-08-10)

The full show: a 5-LED glow follows the ball — each LED's **color fixed by its position** (red at the DI end sweeping to violet at the far end), each LED's **brightness set by its distance from the ball** (100% under the ball, fading to 0% at 2.5 pixels out) — while the §6 theremin plays position as a four-octave glissando. Same wiring as v4 + buzzer on GPIO 25.

```cpp
// v5 rainbow glow + theremin — Test B wiring, WS2815 on GPIO 16, passive buzzer on GPIO 25
#include <Adafruit_NeoPixel.h>

const int SENSE = 34, LED_PIN = 16, BUZZ = 25;
const int NUM_LEDS = 43;                    // calibrated 2026-08-10
const float CAL_C0 = 4095.0f;               // ball beside FIRST LED (DI end)
const float CAL_C1 = 0.0f;                  // ball beside LAST LED
const float PIXEL_OFFSET = -1.0f;           // registration trim (matches v4)
const float GLOW_HALFWIDTH = 2.5f;          // glow reaches 2.5 px each side ≈ 5 LEDs
const uint16_t HUE_END = 54613;             // violet (300°); hue 0 = red at the DI end

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);
uint16_t buf[5], hist[8];
uint32_t n = 0, lastShow = 0, lastTone = 0, lastPrint = 0;

uint16_t median5() {
  uint16_t s[5]; memcpy(s, buf, sizeof(s));
  for (uint8_t a = 0; a < 4; a++)
    for (uint8_t b = a + 1; b < 5; b++)
      if (s[b] < s[a]) { uint16_t t = s[a]; s[a] = s[b]; s[b] = t; }
  return s[2];
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(SENSE, ADC_11db);
  pinMode(BUZZ, OUTPUT);
  strip.begin();
  strip.setBrightness(60);
  strip.clear(); strip.show();
}

void loop() {
  buf[n % 5] = analogRead(SENSE);
  if (n % 4 == 3) {                                  // 500 Hz sense updates
    uint16_t filt = median5();
    hist[(n / 4) % 8] = filt;
    uint16_t mn = 4095, mx = 0;
    for (uint8_t k = 0; k < 8; k++) { if (hist[k] < mn) mn = hist[k]; if (hist[k] > mx) mx = hist[k]; }
    bool present = (mx - mn) < 250;                  // stability discriminator
    uint32_t now = millis();

    // ---- light: positional rainbow, proximity brightness ----
    if (now - lastShow >= 8) {                       // ~125 Hz frame rate
      strip.clear();
      if (present) {
        float p = (filt - CAL_C0) * (NUM_LEDS - 1) / (CAL_C1 - CAL_C0) + PIXEL_OFFSET;
        int base = (int)floorf(p);
        for (int i = base - 2; i <= base + 3; i++) {
          if (i < 0 || i >= NUM_LEDS) continue;
          float w = 1.0f - fabsf((float)i - p) / GLOW_HALFWIDTH;   // 1.0 under the ball → 0.0 at 2.5 px
          if (w <= 0.0f) continue;
          uint16_t hue = (uint16_t)((uint32_t)i * HUE_END / (NUM_LEDS - 1));
          strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(hue, 255, (uint8_t)(255.0f * w))));
        }
      }
      strip.show();
      lastShow = now;
    }

    // ---- sound: position theremin (§6) ----
    if (!present) noTone(BUZZ);
    else if (now - lastTone >= 20) {
      float f = 120.0f * powf(2.0f, filt / 1024.0f); // ~120 Hz → ~1.9 kHz, 4 octaves
      tone(BUZZ, (uint16_t)f);
      lastTone = now;
    }

    if (now - lastPrint > 250) { Serial.println(filt); lastPrint = now; }  // cal readout
  }
  n++;
  delayMicroseconds(500);
}
```

Design notes: brightness weight is linear in distance per the spec, then passed through `gamma32()` so it *looks* linear to the eye (raw linear PWM reads as "all bright with sudden edges"). The glow is computed from the *continuous* position `p`, not the rounded index — so between LEDs the weights shift smoothly and the glow's centroid glides at sub-pixel resolution, no stepping. Frame rate throttled to ~125Hz (a 43-LED update takes ~1.4ms). Tuning knobs: `GLOW_HALFWIDTH` (wider = softer comet), `HUE_END` (54613 = violet at 300°; 65535 wraps fully back to red), global `setBrightness`. Current at worst case (5 LEDs, partial brightness, /60 global): tens of mA — the 2A supply continues to loaf.

### 7.7 Lumen Chase v6 — the game (2026-08-15)

Full sketch lives at `Conductive_Filament_Subsystem/LumenChase_v6/LumenChase_v6.ino` (open the folder in Arduino IDE; sketch is undated because the IDE requires names to start with a letter). Rules: hold the ball steady 1s to start → 3-2-1 countdown → 120s of play; zone shrinks 7→1 LEDs over the game; dwell 1s to capture; **points per capture = 8 − zone width** (1 early → 7 at the end); timer freezes if the ball leaves the track; last 10s tick with red-gold zone; high score persists in NVS flash. Micro-dropouts and wobble are forgiven by a 150ms dwell grace window (sized from the measured gap data). Tomorrow's upgrade points are marked in-code: `>>> OLED <<<` display stubs (big timer / small score / small high, per spec) and `>>> I2S <<<` sound stubs. I2S pin plan: BCLK=GPIO27 (LEFT row 9), LRC=GPIO14 (LEFT row 8), DIN=GPIO26 (LEFT row 10) — all free. MAX98357 + 4Ω 3W speaker at full volume wants ~600mA of 5V: fine briefly on USB at modest gain, or feed the amp 5V from a DROK buck off the 12V rail for full loudness.

## 8. Record

Append to the results section of `Conductive_Filament_Subsystem/20260807_prototype_1_test_procedure.md`: pull-up used, slope angle, dropout count over 20 rolls, plotter screenshots (static positions + one good roll), and Test B static readings at 3+ positions. Same again for the Amolen twin.
