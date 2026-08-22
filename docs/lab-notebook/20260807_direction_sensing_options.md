# Direction Sensing on Conductive Rails — Options Analysis

**Project:** KAM Conductive Filament Sub-System — Addendum #3
**Date:** 2026-08-07
**Parent:** 20260306_contact_reliability_and_rail_concepts.md (supersedes its Architecture C wire-count claim)
**Filaments on hand:** ProtoPasta Composite Conductive PLA (15 Ω·cm XY) and Amolen Conductive PLA Black (1.42 Ω·cm)

---

## 1. The Problem, Restated

Architecture C (V-groove quadrature) as documented claims direction sensing from 2 bus wires. It can't work: with only buses A and B, the sole measurable quantity is A↔B continuity through the ball — one channel. States (A,A) and (B,B) both read *open*; (A,B) and (B,A) both read *closed*. You get edge counting at 2× band pitch but zero direction information.

**Correction to the "three rails" concern:** none of the options below require a third contact rail. The ball keeps its natural two contact lines (one per V-groove face). The fixes change what's *behind* those two faces — more bus conductors, or a resistive track — not the contact geometry. Getting reliable conduction on three rails simultaneously would indeed be a losing fight; we never need it.

---

## 2. Option A — End-of-Ramp Presence Sensors (Andy's Idea #1)

Detect which end the ball entered; software infers direction and animates LEDs from that side.

**Implementation:** One buried capacitive pad (per the Prototype #5 design) near each end of the ramp, on ESP32 touch pins. Zero new materials, zero exposed hardware, 2 touch pins per ramp.

**What it gives beyond direction:**

- `ball_enter` / `ball_exit` events with end identity — the MQTT telemetry you want anyway
- Transit time between pads = average speed for the run
- Occupancy count (entries minus exits) = how many balls are on the ramp right now — this gates the multi-ball ambiguity in Options B/C

**Blind spot:** a mid-track reversal (ball stalls on a shallow ramp and rolls back) goes undetected until it re-crosses an end pad. On KAM's one-way gravity ramps this is a rare fault condition, not normal operation — and the fault itself is detectable (entry with no exit within timeout).

**Verdict: build this on every smart ramp regardless of what else is chosen.** It's the baseline event layer, costs nothing, and it's not mutually exclusive with B or C — it's complementary.

---

## 3. Option B — Resistive Position Track (Andy's Idea #2)

This is Architecture D from the rail-concepts doc, and it's the right call now that Amolen is on hand. The trace resistance that's a nuisance everywhere else becomes the transducer.

### 3.1 Topology

```
Cross-section:                       Side view (resistive face):

        ○ Ball                       3.3V ──[R_series]──╗
       ╱ ╲                                              ║ (top of track)
      ╱   ╲                          ══════════════════════════ Amolen track
  ═══╱     ╲═══                            ○ ball = wiper
  Pickup    Resistive                ══════════════════════════
  band      track                    ║ (bottom of track)
  (full     (full length,           GND
  length,    Amolen)
  any        
  cond.      Pickup band (opposite face) ──→ ESP32 ADC pin
  fil.)                                       + 470kΩ pull-up to 3.3V
                                              + 100nF to GND
```

One rail face carries a continuous resistive track (Amolen) driven top-to-bottom as a voltage divider. The opposite face carries a continuous pickup band — the "wiper" wire. The ball bridges them. Wiper voltage ∝ position. Direction = sign of dV/dt. Speed = |dV/dt| × L/V_span.

### 3.2 Why the physics is friendly here

- **Wiper contact resistance barely matters.** The ADC + 470k pull-up draws ≤7µA through the ball contact. Even a 2kΩ contact drops ~14mV — ~0.5% of span. The 100–1000Ω contact variability that plagues threshold detection is nearly invisible in a high-impedance potentiometer read. (The pickup band can be ProtoPasta — it carries no meaningful current.)
- **Ratiometric = drift-immune.** Temperature/humidity scale the whole track's resistivity together; the voltage *ratio* at the ball's position is set by geometry, not by absolute ρ. No recalibration for environmental drift, only for wear.
- **Absolute position.** No homing, no edge counting, correct immediately at power-on, and a missed contact is a dropout, not accumulated error.

### 3.3 Track resistance with filaments on hand

R = ρL/A, track 3mm wide. Estimates ±2× (printed-trace ρ varies with extrusion quality):

| Length | Thickness | ProtoPasta (15 Ω·cm) | Amolen (1.42 Ω·cm) |
|--------|-----------|----------------------|---------------------|
| 150mm | 0.4mm | 18.8 kΩ | 1.8 kΩ |
| 150mm | 1.2mm | 6.3 kΩ | 0.6 kΩ |
| 300mm | 0.4mm | 37.5 kΩ | 3.6 kΩ |
| 300mm | 1.2mm | 12.5 kΩ | 1.2 kΩ |
| 600mm | 1.2mm | 25 kΩ | 2.4 kΩ |

Target 1–10kΩ total for a stiff divider. **Amolen at 3mm × 1.2mm (6 layers) is squarely in range at any KAM ramp length.** ProtoPasta works for short segments (≤150mm) if printed thick. Print the track as a continuous XY-plane strip along its length — never rely on Z-direction conduction (4–8× worse).

Divider current at 1.2kΩ: ~2mA, ~7mW. Nothing.

### 3.4 ESP32 ADC realities

- Drive the track from the 3.3V rail through **R_series ≈ 0.3 × R_track**. Live readings then span 0–2.54V, inside the ADC's sane region (its response above ~2.6V at 11dB attenuation is garbage).
- **Dropout discrimination for free:** ball absent → pin floats up through the 470k pull-up toward 3.3V → ADC pegs. Any reading above ~2.9V = "no contact," unambiguous. Hold last good position during dropouts.
- 100nF reservoir at the pin absorbs sampling transients through the contact resistance. Sample ~1kHz, median-of-5 → ~200Hz clean position updates. At 300mm/s the ball moves 1.5mm per clean update.
- Noise-limited resolution ≈ ±1% of length → ±3mm on a 300mm ramp. A 60/m NeoPixel strip has 16.7mm pixels — resolution is ~5× finer than the display. ESP32 ADC nonlinearity is irrelevant for LED tracking; apply the 2-point (or 5-point) calibration only if telemetry needs real millimeters.

### 3.5 Limitations

- **Multi-ball:** two balls = two wipers = a composite reading between them. Gate with Option A occupancy: when count >1, flag position data invalid, fall back to end-event animation. For art, an acceptable degradation.
- **Wear** changes local track resistance over thousands of passes. Ratiometric reading tolerates uniform wear; localized gouging shows as position nonlinearity. Side benefit: logging the track's end-to-end resistance over time is a built-in wear gauge — the sensor instruments its own aging (relevant to open question #2 in the feasibility doc).
- Dirty ball → more dropouts (not wrong readings). Filterable.

---

## 4. Option C — Corrected Quadrature: 4 Wires, Two Faces

The documented concept salvaged, at the cost of two more bus wires. Still only two contact lines.

- **Left face:** bands alternating between Bus A and Bus B along the ramp
- **Right face:** bands alternating between Bus C and Bus D, offset a **quarter pitch**

The ball always bridges (one left band) ↔ (one right band). Four distinguishable bridge states, scanned by driving A then B low and reading C and D (input-pullup). Moving one direction the state cycle is:

```
(A·D) → (A·C) → (B·C) → (B·D) → (A·D) ...     ← rightward
(A·D) → (B·D) → (B·C) → (A·C) → (A·D) ...     ← leftward
```

Gray-code property: exactly one contact changes per transition, so illegal jumps identify missed contacts. Scan at 5–10kHz (trivial); max state rate at 300mm/s with 10mm pitch is ~120Hz.

**Geometry floor:** 3mm minimum band (contact reliability) + 2mm minimum isolation gap → pitch ≥10mm → **2.5mm incremental resolution** with direction. Requires internal vias to 4 buried buses — the full H2D 3D-routing exercise.

**Verdict:** works, robust to resistance drift (it's threshold detection, not analog), but costs 4 wires, via routing complexity, and gives only incremental position (needs an end pad as reference anyway). Hold in reserve for segments where discrete banding is the aesthetic or where analog proves noisy.

## 4.1 Option D — 3-Wire Paired-Band Variant (minor)

A/B bands as close-spaced *pairs* (the planar doc's C₁D₁ trick) on one face, continuous common on the other; direction from intra-pair order (A→B vs B→A). Three wires, no scanning matrix. Weakness: one missed contact inverts that pair's verdict — needs majority voting across pairs. Strictly dominated by B for smooth tracking and by C for robustness; documented for completeness.

---

## 5. Comparison

| | A: End pads | B: Resistive track | C: 4-wire quadrature | D: Paired bands |
|---|---|---|---|---|
| Wires per ramp | 2 touch pins | 3 (V+, GND, sense) | 4 + GND scan lines | 3 |
| Position | End events only | **Absolute, continuous** | Incremental, 2.5mm | Incremental, coarse |
| Direction | At entry only | Continuous (dV/dt) | Continuous, per-edge | Per-pair |
| Mid-track reversal | Missed | **Caught** | Caught | Caught (voting) |
| Dropout behavior | n/a | Flagged, hold-last | Gray-code detects | Can misread |
| Print complexity | Trivial (buried pads) | Low (2 strips, no vias) | High (4 buses + vias) | Medium |
| Firmware | touchRead | 1 ADC + filter | Scan matrix + decoder | 2 GPIO + voting |
| Filament need | Any conductive | **Amolen track** | Any conductive | Any conductive |
| Multi-ball | Counts them | Degrades (gate w/ A) | Ambiguous | Ambiguous |

---

## 6. Recommendation

**A + B together.** Capacitive end pads on every smart ramp (events, occupancy, speed-check), Amolen resistive track + pickup band for continuous position/direction/speed. Three wires plus two touch pins, no vias, both filaments already on the shelf, and the LED-chase animation gets absolute position with the entry side known before the ball is 10mm in. C stays on the shelf as the discrete-aesthetic / drift-proof alternate.

### Prototype #1B — Analog Position V-Groove (proposed addition to the queue)

- 150mm V-groove segment (90°, 12mm deep), HTPLA body
- Amolen track 3mm × 1.2mm flush on one face; ProtoPasta pickup band flush on the other
- Two buried capacitive pads (15×25mm, 0.8mm under surface) at the ends
- Screw-terminal pads: track-top, track-bottom, pickup
- Bench: R_series 30% of measured R_track, 470k pull-up + 100nF at ADC pin
- Tests: (1) position linearity vs. caliper at 10 static points, (2) dropout rate at slow/medium/fast rolls, (3) direction latency on a hand-rolled reversal, (4) log R_track before/after 100 passes
- Print ~45 min. **All materials on hand — $0.**

Keeps Prototype #1 (two-trace go/no-go) and #1A (flush-band comparison) intact ahead of it; #1B answers the position question the same afternoon.

---

*End of addendum #3.*

---

**Measurement update 2026-08-09:** Twin-rig testing found as-printed resistivities of ~13.5–17.9 Ω·cm for ProtoPasta (matches spec) but **~47–72 Ω·cm for Amolen — 33–51× worse than its 1.42 Ω·cm listing** (evidently a raw-material figure; it does not survive printing). The Amolen recommendations in §3.3/§6 are accordingly superseded: **ProtoPasta is the default for analog tracks too.** The divider still works — position sensing is ratiometric, so resolution is unaffected; a 1m ProtoPasta rail ≈ 19kΩ needs only a smaller ADC reservoir cap (10–47nF) and median filtering to manage source impedance. Full data in `20260807_prototype_1_test_procedure.md`.
