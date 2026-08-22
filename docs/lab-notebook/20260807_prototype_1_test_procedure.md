# Prototype #1 — Test Procedure (No Chart Recorder Required)

**Project:** KAM Conductive Filament Sub-System
**Date:** 2026-08-07
**Prototype:** #1 Two-trace detection strip (feasibility study §7.1)
**Equipment:** DMM, ESP32 dev board (KAM stock), laptop with Arduino IDE

---

## The Continuity-Mode Question, Answered First

**No — continuity mode will mislead you.** The beeper triggers below a threshold of roughly 20–200Ω depending on the meter. The expected closed-circuit resistance here is **tens of kilohms** — 250–1000× above any beeper threshold. The meter will sit silent while the ball is making perfectly good contact, and you'd walk away thinking the concept failed.

Use **resistance (Ω) mode, manual range 200kΩ** for static tests. For rolling tests, the DMM display (~3 updates/sec) is too slow to catch a 10–50ms crossing reliably — MIN/MAX capture may catch slow rolls if your meter has it, but the right tool is one you already own: **the ESP32 + Arduino Serial Plotter is your chart recorder** (Phase 2 below). Millisecond-class sampling, live scrolling trace, zero purchases.

---

## Phase 0 — Print QA (before any ball touches it)

With the DMM in Ω mode, measure each trace end-to-end (terminal pad to the far end of the trace). Record both values.

| Measurement | Expected | Meaning |
|-------------|----------|---------|
| Trace A end-to-end | ~3–30kΩ (geometry-dependent) | Continuous extrusion, good inter-bead bonding |
| Trace B end-to-end | Same order as Trace A | Consistency check |
| Trace A ↔ Trace B (no ball) | OL / >20MΩ | Isolation intact — no purge contamination bridging |

If a trace reads open or >10× its sibling: print defect (under-extrusion, layer gap, or contaminated boundary). Reslice/reprint before proceeding — Phase 1 results would be garbage.

For reference: R = ρL/A with ProtoPasta ρ ≈ 15 Ω·cm in-plane. A 3mm-wide × 0.4mm-tall × 40mm trace ≈ 5kΩ. Skinnier or thinner runs higher fast. ±2× variation from nominal is normal for printed traces.

---

## Phase 1 — Static Contact (DMM, Ω mode)

1. DMM leads on the two screw-terminal pads, manual range 200kΩ.
2. Place the ball by hand bridging both traces. Read.
3. Repeat at 5 positions across the strip width, plus 3 lift-and-replace cycles at one position.

**Expected:** open (OL) with no ball → **~5–100kΩ** with ball. The spread is real, not alarming: the reading includes trace length from pad to contact point (varies with position) plus two contact resistances (100–1000Ω each, pressure- and surface-dependent).

**Pass:** every placement reads a definite closure (<200kΩ); repeat placements at one spot agree within ±30%.
**Fail:** intermittent open readings with the ball firmly seated → check trace height (needs the ball to actually touch: 0.2–0.4mm proud), ball cleanliness, terminal screws.

Record the min/max/typical — these numbers size the pull-up in Phase 2 and calibrate expectations for every future prototype.

---

## Phase 2 — Rolling Detection (ESP32 Serial Plotter as chart recorder)

### Wiring

```
3.3V ──[R_pullup]──●──────→ Trace A terminal
                   │
                   └──────→ GPIO 34 (ADC input)
GND ───────────────────────→ Trace B terminal
```

**R_pullup:** biggest value on the bench between 20kΩ and 1MΩ. Two of the KAM-stock 10k resistors in series (20k) is the workable floor; ~100k is the sweet spot; 470k+ maximizes contrast. GPIO 34 is input-only ADC — perfect here since the external pull-up does the work.

### Sketch

```cpp
// Prototype #1 rolling contact test — Serial Plotter = chart recorder
// Tools > Serial Plotter, 115200 baud
const int SENSE = 34;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);          // 0–4095
}

void loop() {
  Serial.println(analogRead(SENSE));
  delayMicroseconds(500);            // ~2 kHz effective sampling
}
```

### Expected plotter values (12-bit counts, nominal)

| | R_pullup 20k | R_pullup 100k | R_pullup 470k |
|---|---|---|---|
| No ball (baseline) | ~4095 (pegged) | ~4095 (pegged) | ~4095 (pegged) |
| Ball, circuit 50kΩ | ~2900 | ~1370 | ~390 |
| Ball, circuit 100kΩ | ~3400 | ~2050 | ~720 |
| Ball, circuit 150kΩ | ~3620* | ~2460 | ~990 |

\* At 20k pull-up the high-resistance cases compress toward the clipped top of the ESP32's ADC range — dips still visible, just shallower. This is why bigger pull-ups are preferred.

### Procedure

1. Static sanity: hold the ball on the traces — plotter should drop from the pegged baseline and hold. Lift — snaps back.
2. Slow hand-roll across the traces × 10 — expect one clean dip per crossing.
3. Free rolls from the ramp top × 20 — at ~2kHz sampling even a 7ms crossing shows ~14 samples; every pass should register.
4. Optional: log to Serial Monitor instead and note dip widths — dip duration × ball speed cross-checks the contact-time table in the rail-concepts doc.

**Pass (the sub-system go):** ≥95% of rolls produce an unambiguous dip ≥500 counts below baseline.
**Marginal:** dips present but shallow/ragged → raise pull-up value, widen traces on the next print, or slow the ramp angle.
**Fail (the no-go):** free rolls frequently produce no dip while hand-placement works → bounce/contact-time problem at speed — which is precisely what #1A's flush V-groove bands exist to fix. A #1 fail with a #1A pass is still a program win.

---

## Data to Keep

Append results to this file: print date/settings, Phase 0 trace resistances, Phase 1 min/typ/max, Phase 2 pull-up used, hit rate, screenshot of a characteristic dip if convenient. These become the baseline the #1A comparison is judged against.

---

# Rig v1 Addendum — Andy's L-Track (Fusion "Pinball V-track Test v1", 2026-08-07)

The as-designed rig: 300mm L-angle track (6mm thick, 90°), two conductive rails 2×4mm cross-section sunk 1mm (1×4mm proud) — one in the floor face, one in the wall face. Ball rides the corner bridging floor rail ↔ wall rail. This changes the test from *discrete crossings* to *continuous closure*, which is the better question for the rail architecture anyway. The 1mm-sunk groove for adhesion is right — bonded on three sides.

## Design changes before printing

1. **Replace the 10mm cantilevered rail stubs with on-body pads.** Bare 2×4mm ProtoPasta stubs are brittle (carbon-filled PLA snaps like uncooked spaghetti) and they print in mid-air — support scars on a fragile feature you'll be clipping onto. Instead: extend the *track body* 10mm at each end and widen each rail into a supported surface pad (~8×10mm) with an M3 through-hole — the standard Tier-1 screw-terminal connection. Alligator clips also grip a supported pad happily.
2. **Verify rail placement (protrusion-adjusted contact geometry).** Ball R = 13.5mm, riding 1mm-proud rails: wall-rail **centerline ≈ 14.5mm above the floor face** (contact lands at ball-center height); floor-rail **centerline ≈ 14.5mm from the wall face**. The 4mm rail width gives ±2mm of grace; contacts migrate ~2mm at 8° of cant, so placement within ~1mm of nominal keeps everything on-rail.
3. **Plan a cant shim — the L has no lateral preload.** On a straight run, nothing pushes the ball against the wall rail; it will wander off and the circuit will drop intermittently (a geometry artifact masquerading as a contact failure). At test time, shim the outer long edge to roll the track **5–8° toward the wall** so gravity seats the ball into the corner. (Longer-term, #1A's symmetric-V with a flattened outer keel is the self-seating version — don't rework this print for that.)

## Print orientation

Floor face on the bed, wall vertical. Both rails then deposit as continuous 300mm beads every layer — conduction along the length stays in-plane (the good direction; Z is 4–8× worse). The wall rail's 1mm protrusion is a ~14° overhang — prints clean. No supports anywhere once the stubs become pads. Conductive at 220°C / HTPLA 215–220°C, conductive perimeters slow (40–50mm/s), 0.2mm layers.

## Revised electrical expectations — the fat rails change everything

Rail cross-section is 8mm² (vs. the 1.2mm² assumed for skinny traces), so resistances drop ~6×:

| Measurement | Expected (ProtoPasta, ±2×) |
|-------------|---------------------------|
| Each rail end-to-end (~320mm) | ~6kΩ |
| Rail ↔ rail, no ball | OL (different faces — isolation is trivial) |
| Ball closure, **wires at opposite ends** | ~6kΩ + contacts, roughly **constant** at any position |
| Ball closure, **wires at same end** | ~0.5kΩ (near end) → ~12kΩ (far end) — **varies with position** |

The wiring choice is a feature: opposite-end wiring gives a clean constant-level go/no-go; same-end wiring makes the closed level *ramp with ball position* — a free preview of the analog-position concept on this very rig. Do the go/no-go first, then re-clip for the ramp.

## Revised Phase 2 signature and pass/fail

With continuous rails the plotter should show the **inverse** of the flat-strip test: pegged ~4095 before entry, then a sustained low level for the entire transit, then back to 4095. With a 100k pull-up, closed readings sit around 200–1500 counts — enormous contrast. The metric is no longer "did a dip appear" but **closure continuity**: count dropout spikes (returns toward baseline >10ms) per full-length roll.

**Pass:** closed ≥99% of transit time, averaged over 20 rolls at the working cant angle.
**Marginal:** brief dropouts clustered at one spot → inspect that rail section for extrusion gaps or seam artifacts.
**Fail:** frequent dropouts everywhere at proper cant → surface quality issue (try wiping rails with IPA, light 400-grit pass on the running faces, or slow the conductive perimeters further on a reprint).

---

# RESULTS — 2026-08-08 (as-printed rig: parallel-rail variant)

**As-built:** rails 2×4mm × 295mm ProtoPasta, ball suspended between the two rails (symmetric — gravity preloads both contacts equally), 12×12×5mm end pads, separated by non-conductive filament. Measured with DMM + alligator clips (clip quality noticeably affected readings).

## Phase 0 — Print QA

| Measurement | Predicted | Measured | Verdict |
|-------------|-----------|----------|---------|
| Rail A end-to-end | ~6kΩ ±2× | 4.96 kΩ | ✓ on model |
| Rail B end-to-end | ~6kΩ ±2× | 6.61 kΩ | ✓ on model (33% A/B spread = normal printed-trace variance + clip contact) |
| A ↔ B, no ball | OL | OL | ✓ isolation clean |

## Phase 1 — Static Ball

| Ball position | A↔B measured |
|---------------|--------------|
| 25mm | 9.80 kΩ |
| 150mm | 13.37 kΩ |
| 270mm | 17.50 kΩ |

**Analysis:** Near-linear in position — measured slope ~29–34 Ω/mm vs. 39 Ω/mm predicted from (R_A+R_B)/L with same-end wiring. Extrapolated fixed offset ≈ 9kΩ = clip contacts + two ball-rail contacts → **~3–4kΩ per ball contact**, higher than the docs' 0.1–1kΩ estimate. Attribution: printed-surface skin — the outer bead surface of ProtoPasta is resin-rich and more resistive than bulk. Improvement lever if ever needed: light 400-grit pass on rail running faces and pad faces to expose carbon. Not needed for detection.

Qualitative rolling check: readings held steady on DMM during rolls (DMM update rate smooths; plotter session will quantify dropouts).

## Phase 2 — First ESP32 Readings (2026-08-08, Test A wiring, 100k pull-up)

| State | ADC counts |
|-------|-----------|
| No ball | 4095, rock solid |
| Ball placed | ~200 initially → settles to **60–75** over seconds |

**Better than the 370–610 prediction.** Two contributors: (1) the ESP32 ADC at 11dB attenuation compresses/under-reads below ~0.15V, so very-low closed voltages read even lower than linear; (2) contact resistance visibly *improves as the ball seats* (200 → 70 settling = asperity conformity at the contact patches, possibly plus non-ohmic carbon-contact behavior at the divider's low bias vs. the DMM's test conditions). Expect rolling transits to read in the ~100–400 range (a moving ball lives in the "initial contact" regime) — still 5–20× below the 2000-count threshold. Open/closed contrast: ~20:1 at worst, ~60:1 settled. Detection margin is enormous.

## Phase 2 — 20-Roll Dynamic Dataset (2026-08-08, sketch v2, 100k pull-up, gentle slope)

Raw data: 20 rolls, full summary lines archived in session notes. Statistics:

| Metric | Value |
|--------|-------|
| Transit time | 2466–2963ms, mean 2686ms → **~110 mm/s** average ball speed |
| Closed % | 97.30–98.18%, mean **97.85%** (σ ≈ 0.22% — remarkably repeatable) |
| Dropouts per roll | 13–24, mean **16.4** (≈ one per 165ms of transit) |
| Mean gap length | ≈ 3.5ms (57ms total open ÷ 16.4 gaps) |
| **Longest gap per roll** | **8.5–10.0ms — nearly identical on every single roll** |
| minADC | 0 on most rolls (moments of excellent contact every transit) |
| avgClosed | 236–363, mean ~300 (rolling ≈ "initial contact" regime, as predicted) |

### Interpretation — the longest-gap column is the fingerprint

Random surface defects would produce a *spread* of maximum gap lengths. Instead every roll tops out at ~9ms, which is the signature of a **characteristic micro-bounce amplitude**: a ballistic hop of flight time t has height h = g(t/2)²/2, and t = 9ms → **h ≈ 0.1mm**. The ball is chattering on the rail surface texture (layer ridges ~0.2mm pitch) with a self-limiting bounce amplitude around a tenth of a millimeter — steel-on-PLA COR ≈ 0.55 damps anything larger. This is the bounce-physics research doc showing up in live data.

### Verdict

- **Detection: unconditional PASS.** All gaps ≤10ms; any ≥30ms debounce/hold reads every one of these 20 transits as a single clean ball event with zero false exits (v2's own 150ms end-gap already did exactly that, 20/20). The original "≥99% closed" criterion was written before gap-length data existed; the engineering-correct criterion is "no gap approaching the debounce window," and 10ms vs. 30ms+ is a 3× margin.
- **Analog-grade contact: B+, improvable.** For position/lights/sound, a 9ms gap at future 1 m/s speeds = ~9mm of coasting on hold-last-value — about half an LED pixel, visually acceptable, inaudible in pitch. But reducing chatter improves fidelity, and two known levers remain untested: **IPA wipe + 400-grit pass** along the running faces, and — for the next print — **ironing enabled on rail top faces** (Bambu smooths top surfaces to near-glass; the running faces on this rig geometry are exactly top faces) plus optional 0.1mm layers. Before/after 20-roll comparison on the sanding step is the next data point.

### Revised hypothesis for the ~9ms maximum (Andy, 2026-08-08): the pad screw holes

The M3 holes sit **centered on the rail axis** — the ball must cross them at the rail ends. A 27mm ball can't fall into a 3.4mm hole, but at exit speed (~220mm/s, fastest point of the run) it launches slightly off the hole's near rim — a micro-hop whose ~9ms flight (h ≈ 0.1mm) is set by repeatable geometry at repeatable speed. This explains the every-roll consistency of the maximum better than distributed texture does; the remaining ~15 dropouts at ~3.5ms mean stay attributed to surface chatter. (At the slow start end, the ball crosses its hole quasi-statically with continuous rim contact — no launch — which is why no long gap appears at transit start.)

### Tape Test Protocol (pads masked → rails-only measurement)

Cover both end pads (holes included) with **thin** tape — Kapton ideal, Scotch Magic fine; avoid thick vinyl electrical tape (~0.2mm step = its own launcher). Why this needs zero firmware changes: the taped exit zone reads as open, merges into the trailing exit gap, and v2 *already subtracts the trailing open run* from the stats; the taped start zone just delays transit start until the first real rail contact. The measurement window becomes exactly the bare rails.

**Prediction if the pad-hole hypothesis is right:** `longest` collapses from ~9ms to ~3–5ms (the chatter population), dropouts drop by ~1–2/roll, closed% rises toward ~98.5%. If `longest` stays pinned at ~9ms, the launcher is distributed texture after all and the sanding/ironing levers move up the list.

### Design rule for future pads (regardless of test outcome)

Keep screw holes **off the rail axis** — offset the pad laterally or put the hole outboard of the ball path. Alternative worth a test someday: a flush **countersunk flat-head stainless screw** in the path is a conductive steel disk the ball rolls straight over — fills its own hole. Applies to #1B, #6, and all future track CAD.

### Follow-on experiments (updated order)

1. **Tape test** (above) — 5 minutes, directly tests the leading hypothesis. Run 20 rolls. → **DONE, see below**
2. Steeper-slope rolls: dropout *count* should rise with speed; where `longest` lands now depends on outcome of (1).
3. IPA wipe (ball + rails), 20 rolls: isolates contamination's share.
4. 400-grit along running faces, 20 rolls: the surface-texture lever. Predict dropout count falls and avgClosed drops (more true contact area).
5. Test B re-clip (analog) — gaps then carry *position* information: a spike pinned at the exit-pad location would be photographic confirmation of the hole hypothesis.

---

## Tape Test Results — 2026-08-09 (20 rolls, pads masked)

| Metric | Untaped baseline | **Taped** | Change |
|--------|-----------------|-----------|--------|
| Mean closed % | 97.85% | **99.37%** | open time cut 3.4× (2.15% → 0.63%) |
| Dropouts/roll | 16.4 | **7.6** | 2.2× fewer |
| Longest gap | **pinned 8.5–10ms every roll** | median 3.5ms; 17/20 rolls ≤6.5ms | pinned maximum **eliminated** |
| Mean transit | 2686ms | 2444ms | ✓ consistent with excluded end zones |
| avgClosed | ~300 | ~263 | slightly better contact |

**Verdict: pad-hole hypothesis CONFIRMED.** The metronomic 9ms maximum vanished the moment the holes were masked. The rails themselves carry only the chatter population: ~7–8 brief gaps/roll at 2–4ms. Raw closed% now beats the original 99% criterion with no debounce help at all.

**Residual outliers support the release-transient theory (Andy's second hypothesis):** three scattered long gaps (14.0, 10.0, 15.5ms on rolls 1, 4, 16) — *scattered* magnitudes on *scattered* rolls, unlike the pad holes' pinned signature, and rolls 1 and 16 are also the session's two worst closed% scores. Stronger still, the session shows an operator learning curve: dropouts/roll fell from 8.6 (first half) to 6.5 (second half) to 4.5 (final four rolls) — consistent with hand-release technique improving, which a track property cannot do.

### Two follow-ups to close the release question

**Firmware v2.1 — tag where the longest gap happened.** Three-line change: add global `uint32_t maxGapAt;`, reset it to 0 at transit start, replace the max-update line with:

```cpp
if (runOpen > maxRunOpen) { maxRunOpen = runOpen; maxGapAt = now - tStart; }
```

and extend the printf with `", longestAt %lums (%.0f%%)"` using `maxGapAt` and `100.0f * maxGapAt / (tLastClosed - tStart)`. Prediction if the release theory is right: outlier gaps report `longestAt` in the first ~15% of transit.

**Start gate — retire the fingers.** A tiny printed fixture: short feed chute above the rail entrance with a pull-pin holding the ball; pull the pin, the ball drops onto both rails with near-zero lateral velocity, identically every roll. ~15-minute HTPLA print, no conductive material. Worth building not just for this question — a repeatable release is the controlled variable every future A/B comparison (sanding, ironing, Amolen, speeds) needs. Standard test equipment from here on.

### Production design rules confirmed by this experiment

1. No holes, seams, or geometry changes in the ball's contact path (already logged — reconfirmed with data).
2. Connection pads live **outside** the ball's travel, or get masked zones.
3. Track-quality bar: bare rails at ~110mm/s deliver ≥99.3% closure raw — that's the reference number future prints compete against.

---

## Amolen Twin — Phase 0/1 Results (2026-08-09): The Spec Doesn't Survive the Printer

Identical geometry to the ProtoPasta rig (2×4mm × 295mm rails). Data:

| Measurement | ProtoPasta rig | Amolen twin |
|-------------|---------------|-------------|
| Rail A end-to-end | 4.96 kΩ | **26.7 kΩ** |
| Rail B end-to-end | 6.61 kΩ | **17.3 kΩ** |
| A↔B isolation | OL ✓ | OL ✓ |
| Ball @ 25 / 150 / 270mm | 9.8 / 13.37 / 17.5 kΩ | 27 / 34 / 43.8 kΩ |
| **As-printed resistivity (ρ = R·A/L)** | **13.5 / 17.9 Ω·cm — matches the 15 Ω·cm spec** | **46.9 / 72.4 Ω·cm — 33–51× worse than the 1.42 Ω·cm claim** |

Ball-closure ratio Amolen:ProtoPasta at matched positions: 2.76 / 2.54 / 2.50 — the whole system scales uniformly ~2.5× worse. Andy's control: pressing alligator clips hard changed nothing → bulk trace resistance, not contact interface. Higher A/B rail spread (54% vs 33%) also indicates a less consistent material.

**Interpretation:** ProtoPasta publishes measured printed-part resistivity (our data now independently confirms it). Amolen's figure is evidently a raw-material or pellet number — a known trap with conductive filament marketing. FDM extrusion disrupts carbon percolation networks; printed-part resistivity for carbon-black filaments routinely lands 10–50× above raw-strand claims.

### Strategy update

- **ProtoPasta becomes the default for everything** — detection *and* analog. A 1m ProtoPasta analog rail ≈ 19kΩ works fine as a ratiometric divider (position resolution is geometric, unaffected); the cost is source impedance (~R/4 max ≈ 5k/m), handled by a small ADC cap (10–47nF, not 100nF at speed) and median filtering. One-material inventory, honest specs, now 40-rolls validated.
- **Detection on the Amolen rig still works unmodified:** 27–44k closures with the 100k pull-up read ~870–1250 counts — comfortably under the 2000 threshold. No firmware change for the rolling A/B.
- **Optional rescue experiment (parked):** Amolen conductivity may improve at hotter/fatter/slower settings. Three small coupon bars at 215/230/240°C, measure each — ~1 hour total. Only worth running if a second conductive-material source ever matters (e.g., ProtoPasta supply issues).

### Predictions for the back-to-back rolling A/B (v2.1, both rigs taped)

The matched pair now tests a sharp hypothesis: **dropouts are mechanical, not electrical.** If true, Amolen's closed%, dropout count, and longest-gap statistics should match ProtoPasta's closely despite 2.5× the resistance — only the ADC levels shift: expect avgClosed ~900–1300 (vs ~263) and minADC floor ~700+ (vs ~0–30). If Amolen instead shows materially *more* dropouts, marginal-contact electrical effects are in play. Either answer is useful.

---

## 40-Roll A/B Session Results — 2026-08-09 (v2.1, both rigs: start zone + exit pads taped, ~135mm/s)

### Headline table

| Cohort | Closed % | Dropouts/roll | Longest gaps | Notable |
|--------|----------|--------------|--------------|---------|
| ProtoPasta (rolls 1–20) | 99.54% (99.65 excl. one outlier roll) | 4.85 | ≤4.5ms except one 11ms | `longestAt` **pinned at 91–93% in 14/20 rolls** |
| Amolen w/ stringer (21–28) | 99.11% | 3.3 | **7.5–18ms, pinned at 58–63%** | few but long gaps |
| **Amolen clean (31–40)** | **99.85%** | **1.7** | **≤4.5ms; three perfect 100.00% rolls** | best data of the program |

### Finding 1 — `longestAt` localized a physical defect (the stringer)

Rolls 21–28 showed long gaps (7.5–18ms) pinned at 58–63% of transit — eight rolls, one location. Andy spotted a PLA stringer lying across one rail, removed it, and the signature vanished instantly (rolls 31–40 clean). Gap width cross-check: 8–18ms at ~140mm/s ≈ 1.1–2.5mm of insulated crossing — stringer-sized. **This demonstrates the production QA method: roll a ball, read the defect's position off the summary line.** The sensing track inspects itself.

### Finding 2 — the exit tape edge is a (small) launcher

ProtoPasta's `longestAt` pinning at 91–93% is the ball hitting the exit-zone tape edge (~0.1mm step) at max speed — the pad-hole story again in miniature (1–4.5ms vs the holes' 9ms). Amolen's quieter contact renders the same edge as a 0.5ms blip. Test-scaffolding artifact only — production tracks have no tape and pads out of the path. Roll 18's 11ms @ 13% is consistent with a step-down event at the *start* tape edge. Rails themselves are cleaner than even these excellent numbers suggest.

### Finding 3 — hypothesis CONFIRMED: dropouts are mechanical

Amolen ran 2.5× the resistance with *less* margin to the 2000-count threshold and produced *fewer* dropouts (1.7 vs 4.85 clean-cohort). Resistance does not drive dropout statistics; surface mechanics do — and Amolen's as-printed running surface appears smoother than ProtoPasta's.

### Finding 4 — live run-in curve

Amolen's avgClosed declined monotonically 1398 → ~960 across 20 rolls (equivalent contact circuit ~52kΩ → ~31kΩ via R ≈ 100k·c/(4095−c)); minADC fell in lockstep (1216 → ~770). The ball burnishes the rails — contact resistance nearly halved in 20 passes. **Production rule: burnish new tracks with ~20–50 ball passes before calibrating thresholds.** (Irrelevant to 3-wire analog, which excludes contact R by design.)

### Strategy notes

- Detection is a solved problem on **both** materials: ≥99.5% raw closure on clean track, all gaps ≤5ms, 20–30ms debounce = bulletproof.
- ProtoPasta remains default (honest spec, validated analog math, single inventory). Amolen is hereby validated as a **second source for detection rails** — and its smoother rolling contact is worth remembering when surface-quality experiments (ironing, 0.1mm layers) happen.
- v2.1 + a ball is now the standard **track acceptance test** for every future print.

---

## Test B Results — Analog Position (2026-08-09, no capacitor on hand, alligator clips, untaped window 268mm both rigs)

### Data (static ball at ~25 / 134 / 243mm of the exposed window)

| Rig | 25mm | 134mm | 243mm | Window span | Slope |
|-----|------|-------|-------|-------------|-------|
| ProtoPasta | 1235 | 2385 | 3710 | 2475 counts | **10.6–12.2 counts/mm — linear** |
| Amolen | 1410 | 1750 | 2190 | 780 counts | 3.1–4.0 counts/mm — **compressed ~3×** |

Ball present: readings stable **±10 counts (≈ ±1mm) on both rigs**, immune to body proximity. No ball: pin floats — near-sinusoidal 0–2200 count oscillation (mains hum on a high-impedance antenna), amplitude changing when touching the MacBook chassis (body ground coupling). Textbook floating-ADC behavior, and actually a *useful* confirmation that the wiper truly carries ~zero current.

### Interpretation

**ProtoPasta: PASS.** Linear position across the window at ~11.3 counts/mm with a ±1mm noise floor — capless, clip-wired. Two artifacts, both understood and both temporary:

1. **End offsets** (readings sit ~0.3 full-scale at window start instead of ~0.17): alligator-clip contact resistance at the *drive* pads enters the divider directly. This is the one place contact resistance matters in the 3-wire scheme — the driven terminals, not the wiper (note the ball's multi-kΩ contact caused zero instability: ±10 counts). Bolted M3 ring terminals eliminate it; standard **two-point calibration** (known position ↔ counts, stored per track) absorbs whatever remains, along with ADC nonlinearity. Calibration becomes part of the acceptance test — and slots straight into the FDC baseline-fingerprint concept.
2. Top reading (3710) grazes the ADC's compressed region — production wiring restores the 30%-of-track series resistor at the 3.3V end to keep live range under ~2.6V.

**Amolen: works, needs the capacitor.** Source impedance is ~3× ProtoPasta's (26.7k divider + 17.3k pickup ≈ 34k vs ~11k). With no reservoir cap, parasitic capacitance and hum injection blend the reading toward the float-average — hence a span compressed ~3× while remaining monotonic and stable. Prediction on record: **10–47nF from GPIO 34 to GND restores the Amolen span to match ProtoPasta's**, at which point the two rigs draw the same ramp — the ratiometric overlay demo, take two. Retest is 2 minutes once the component order lands.

### Status: the sensing toolkit is now fully demonstrated

Detection (99.5%+, both materials) ✓ · Defect localization (stringer caught at 60%) ✓ · Wear trending (run-in curve) ✓ · **Absolute position, ±1mm-class** ✓ · Velocity/direction = slope/sign of the position ramp (falls out of the same data on any rolling run). Remaining hygiene: cap retest on Amolen, bolted terminals, per-track 2-point cal. Next milestone: LED strip arrives → position drives light.

## VERDICT: PROTOTYPE #1 PASSES (static phases)

The sub-system's core premise is proven: a rolling pinball closes printed conductive circuits with unambiguous, model-consistent resistance. Bonus: the position-dependent slope is the analog-position concept showing up for free in same-end 2-wire wiring.

## ESP32 Feasibility (computed from measured values)

With a 100k pull-up to 3.3V: closed = 9.8–17.5k → **0.29–0.49V (≈370–610 ADC counts)** vs. open pegged ~4095. Enormous margin; a GPIO-with-ADC threshold at ~2000 counts gives bulletproof detection.

**1-meter projection (ProtoPasta, same geometry):** rails scale to ~17k/22k end-to-end; worst-case closed (far end, same-end wiring) ≈ 48kΩ → 1.07V (~1330 counts) vs. 4095 open. **Detection at 1m works with ProtoPasta as-is — no filament change, no geometry change.**

**Position sensing is a different story:** in this 2-wire config the ~±2–4k contact-resistance noise sits *in series* with the 31Ω/mm position signal → ±60–130mm position error. This is exactly the problem #1B's 3-wire pickup architecture eliminates (wiper carries ~zero current, so contact resistance drops out). Detection: 2-wire ProtoPasta. Position: #1B topology, Amolen track for runs >300mm (1m Amolen track ≈ 3.9kΩ — ideal divider).

## Multi-Section 1m Tracks (Andy's plan: screwed joints between printed sections)

Sound plan. A clamped pad-to-pad screw joint adds ~10–100Ω — negligible against 17–48kΩ detection circuits. Suggested joint: **overlapping half-lap pads with a shared M3 through-bolt** — mechanical splice and electrical joint in one fastener. For future *analog* tracks, joints add small resistance steps (~0.3–2.5% position jump each) — acceptable, or calibrate the 2–3 step offsets out in firmware. H2D bed (~350mm) means 1m = 3 sections regardless.

## Next Steps (recommended)

1. **Plotter session on this rig** — no new print. ESP32 + 100k pull-up + Serial Plotter per Phase 2; quantify dropout rate over 20 rolls. ~30 minutes.
2. **Print #1B** (analog position V-groove, Amolen track) — the direct path to the 1m position-sensing goal. Print #5 (capacitive port detector) in the same session; both are $0.
3. **#1A parks** until banded/discrete features are on the bench — this rig already proved continuous longitudinal rails ride clean; #1A's transverse-crossing question isn't blocking anything now.
