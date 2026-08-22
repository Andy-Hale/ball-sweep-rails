# Contact Reliability, Rail-Based Detection, and Connection Methods

**Project:** KAM Conductive Filament Sub-System — Addendum
**Date:** 2026-03-06
**Parent:** 20260306_conductive_filament_feasibility.md

---

## 1. Ball Bounce Problem: Will the Ball Skip Over Traces?

Your concern is valid. A steel ball rolling down a ramp isn't gliding — it's vibrating, bouncing on micro-features, and potentially losing contact with the surface at each raised trace crossing. Here's the physics and the design rules to keep contact reliable.

### 1.1 The Physics

When the 27mm, 80g chrome steel ball hits a raised conductive trace, the impact generates a vertical impulse. The ball briefly lifts off the surface. How high and how long depends on three things: ball speed, trace height (the bump), and the coefficient of restitution (COR) of steel on PLA (~0.55).

**Estimated bounce height over raised traces:**

| Ball Speed | Trace Height 0.2mm | Trace Height 0.4mm | Trace Height 0.6mm | Trace Height 1.0mm |
|------------|--------------------|--------------------|--------------------|--------------------|
| 50 mm/s (gentle slope) | 0.15–0.3mm | 0.3–0.6mm | 0.5–0.9mm | 0.8–1.5mm |
| 100 mm/s (moderate slope) | 0.2–0.4mm | 0.4–0.8mm | 0.7–1.2mm | 1.2–2.2mm |
| 200 mm/s (steep slope) | 0.3–0.6mm | 0.6–1.2mm | 1.0–1.8mm | 1.5–2.8mm |
| 300 mm/s (fast ramp) | 0.4–0.8mm | 0.8–1.6mm | 1.2–2.2mm | 2.0–3.8mm |

**Bounce duration** (time airborne) for these heights is roughly 3–9ms for the lower speeds and 5–15ms for the higher speeds/taller bumps.

**Key insight:** At 0.2mm trace height and ≤100 mm/s, the bounce is sub-millimeter. The ball barely lifts. At 1.0mm trace height and 300 mm/s, the ball is bouncing nearly 4mm — it could skip over a narrow trace entirely.

### 1.2 Contact Duration on a Trace

When the ball *is* in contact with a trace, how long does the contact last? This is simply trace width divided by ball speed:

| Trace Width | 50 mm/s | 100 mm/s | 200 mm/s | 300 mm/s |
|-------------|---------|----------|----------|----------|
| 2mm | 40ms | 20ms | 10ms | 6.7ms |
| 3mm | 60ms | 30ms | 15ms | 10ms |
| 5mm | 100ms | 50ms | 25ms | 16.7ms |
| 10mm | 200ms | 100ms | 50ms | 33ms |

For ESP32 detection, even 1ms is more than enough (digitalRead takes microseconds). For transistor-switched LEDs, 5–10ms is enough for the human eye to perceive a flash. So the minimum practical contact time is about **5ms** — meaning a 2mm trace at 300 mm/s (6.7ms) is just barely adequate, while a 5mm trace at 300 mm/s (16.7ms) is comfortable.

### 1.3 Design Rules for Reliable Contact

**Rule 1: Minimize trace height.**
The lower the raised trace, the less the ball bounces. Target **0.2–0.3mm** (1–1.5 layers at 0.2mm layer height). This is enough for the ball to make electrical contact — the chrome steel surface deforms elastically against the conductive PLA under the ball's 80g weight, creating a Hertzian contact patch even on a very slight raised feature.

**Rule 2: Taper the leading edge.**
Instead of a sharp step (vertical wall the ball slams into), taper the leading edge of each trace at a shallow angle. A 10–15° ramp-up over 1–2mm before the trace's full height eliminates the impact impulse almost entirely. The ball rolls *onto* the trace rather than *hitting* it.

```
BAD (sharp step):                    GOOD (tapered entry):

  ┌──────┐                            ╱──────╲
  │      │                           ╱        ╲
──┘      └──                     ───╱          ╲───
  ↑ Ball slams here                 ↑ Ball rolls smoothly onto trace
```

In practice, FDM printing naturally creates slightly rounded edges (the extruded bead is round), so a 0.2mm-high trace printed at normal settings already has some natural taper. But for 0.4mm+ traces, explicitly design a ramp-up in your CAD model.

**Rule 3: Match trace width to speed.**
Use this guideline:

| Expected Ball Speed | Minimum Trace Width | Recommended Trace Width |
|--------------------|--------------------|------------------------|
| ≤50 mm/s (gentle) | 2mm | 3mm |
| 50–100 mm/s (moderate) | 3mm | 5mm |
| 100–200 mm/s (fast) | 5mm | 8mm |
| 200–300 mm/s (very fast) | 8mm | 10mm+ |

**Rule 4: Space trace pairs for simultaneous contact.**
For a 27mm ball to bridge two traces simultaneously, the distance from the *center* of one trace to the *center* of the next must be less than 27mm. But the ball doesn't contact at its equator on a flat surface — it contacts at the very bottom. Two flat traces are bridged when their center-to-center distance is less than:

```
d_max = 2 × √(R² - (R-h)²)
```

Where R = 13.5mm (ball radius) and h = trace height above surface.

| Trace Height | Max Center-to-Center for Bridging |
|-------------|----------------------------------|
| 0.2mm | 4.6mm |
| 0.3mm | 5.7mm |
| 0.4mm | 6.5mm |
| 0.6mm | 8.0mm |
| 1.0mm | 10.3mm |

So for 0.3mm-tall traces, the two traces in a pair must be no more than ~5.7mm center-to-center. With 3mm-wide traces, that means only ~2.7mm of insulative gap between them — tight, but printable.

**Rule 5: Use redundant traces.**
Instead of a single trace pair at each detection point, print 3 or 4 alternating traces (A-B-A-B pattern) across 15–20mm. The ball will always be bridging at least one A-B pair even if it's bouncing slightly. This dramatically improves reliability at the cost of slightly more conductive filament.

```
Redundant trace pattern (cross-section, ball rolling into page):

     ○ Ball (27mm)
   ╱   ╲
  A  B  A  B    ← 4 traces, alternating A and B bus connections
  ══ ══ ══ ══   ← Each 3mm wide, 3mm gap, 0.3mm tall
```

The ball spans the full 4-trace set. Even during a brief bounce, at least one A-B pair stays in contact.

**Rule 6: Angle the traces on steep ramps.**
On a steep ramp (>30°), the ball is rolling fast and may only contact along a narrow strip at the bottom of the ramp's cross-section. Angle the conductive traces slightly (5–10° off perpendicular to the ball's travel direction) so the ball's contact patch sweeps across the trace diagonally — this increases effective contact time by 10–20%.

---

## 2. The Rail/V-Groove Approach: A Better Architecture

Your idea of using rails or a V-groove instead of a flat surface with raised bumps is genuinely excellent. It solves the bounce problem *and* opens up new detection capabilities.

### 2.1 Why Rails Are Superior for Ball Detection

On a flat surface, the ball contacts at one point (bottom). On raised traces, it has to climb over obstacles. In a V-groove or rail system, the ball is cradled — it contacts two surfaces continuously, and the contact is maintained by gravity pressing the ball into the groove. The ball *can't* bounce out of contact because it would have to bounce upward and sideways simultaneously.

```
Flat surface (problem):          V-groove (solution):

  ○                                    ○
  │  ← single contact point          ╱ ╲  ← two continuous contact lines
──┴──                              ──╱   ╲──
                                   Rail A  Rail B
```

### 2.2 V-Groove Geometry for 27mm Ball

A 90° V-groove is the standard:

```
                   ○ Ball (27mm)
                  ╱│╲
                ╱  │  ╲
              ╱    │    ╲
            ╱   13.5mm    ╲
          ╱     (radius)    ╲
        ╱          │          ╲
      ╱         45°│45°         ╲
    ╱──────────────┼──────────────╲
    ←── 27mm contact span ──→

    Ball center sits 19.1mm above V-vertex
    Contact points at 9.5mm from centerline (each side)
    Contact line angle: 45° from vertical
```

The ball contacts each rail face along a line (not a point — Hertzian contact on a cylinder-like surface gives a narrow contact strip running along the direction of travel). Each rail face carries ~0.4N of the ball's weight.

**Groove depth:** The V needs to be deep enough that the ball sits *in* the groove, not perched on the edges. For a 27mm ball in a 90° V:
- Minimum groove depth: 9.5mm (ball center at groove edge level)
- Recommended groove depth: 12–15mm (ball sits well below the rim, can't escape)

### 2.3 Multi-Material Rails: The Key Innovation

Here's where the H2D dual extrusion makes this transformative. Each rail face can be printed with **alternating bands** of conductive and insulative material *along the length of the groove*. The ball rides continuously on these alternating bands. No raised bumps — the bands are flush with the rail surface. The material change *is* the circuit — not a geometric feature.

```
Side view of one rail face (ball travels left to right):

    ════════════════════════════════════  ← Rail surface (angled 45°)
    │HTPLA│COND│HTPLA│COND│HTPLA│COND│  ← Alternating flush bands
    │     │ A  │     │ B  │     │ A  │  ← A and B bus connections alternate

    "COND" = conductive filament (flush with surface, same height as HTPLA)
    Ball rolls on this surface continuously — no bumps, no bouncing
```

**This completely eliminates the bounce problem.** The ball never encounters a raised feature. The detection comes from the *material change*, not a geometric change. The H2D prints conductive and HTPLA bands at exactly the same layer height — they're co-planar.

And because the ball contacts *both* rail faces simultaneously, you have two independent detection surfaces. This enables several new architectures:

### 2.4 New Detection Architectures Enabled by Dual-Rail Contact

#### Architecture A: Opposite-Rail Bridging

Put conductive bands on the **left rail** connected to Bus A, and conductive bands on the **right rail** connected to Bus B. The ball itself bridges left to right. Every position where the ball simultaneously touches a conductive band on the left rail and a conductive band on the right rail, the circuit closes.

```
Cross-section:

          ○ Ball (conductive)
         ╱ ╲
   Left ╱   ╲ Right
   Rail╱     ╲Rail
      ╱ COND  ╲      ← Ball bridges Left COND to Right COND
     ╱   (A)   ╲
    ╱      ↑     ╲
           │
    Ball closes A→B circuit
```

**Advantage:** Only 2 bus wires total. The ball is the bridge. Detection bands on left and right rails can be offset to create precise position encoding.

#### Architecture B: Same-Rail Sequential Detection

Put alternating A-B conductive bands on the **same rail face**. The ball's contact patch (Hertzian width ~0.5–1mm) rides along one rail face and bridges adjacent A-B bands when it's positioned at the boundary between them.

**This is similar to raised traces on a flat surface**, but without the bounce problem — the bands are flush. The ball's contact patch is narrow enough that it only bridges two adjacent bands in a ~1mm zone at each transition.

#### Architecture C: Quadrature Encoding

Put two channels of alternating bands on the two rail faces, offset by a quarter-phase. This creates a quadrature encoder — the ESP32 reads two square-wave signals that are 90° out of phase. From these signals, you get direction, speed, and precise position (counting edges). This is how rotary encoders work, applied to linear ball motion.

```
Left rail:   ──A──│──B──│──A──│──B──│──A──│──B──
Right rail:  │──A──│──B──│──A──│──B──│──A──│──B──│
             ↑ offset by 1/4 of the band pitch
```

Four states cycle: (A,A) → (A,B) → (B,B) → (B,A) → repeat. Direction is determined by the state sequence. Each full cycle = one band pitch of travel. With 5mm band pitch, you get 5mm position resolution with direction.

**This gives you a printed-in linear encoder with zero external components.** Just two wires out to the ESP32.

#### Architecture D: Continuous Analog Position (Resistive Rail)

Print one entire rail face in conductive filament — one long continuous conductive strip. Connect V+ at the top of the ramp, GND at the bottom. The ball, touching this conductive rail, picks up a voltage proportional to its position along the ramp. Read it with an ESP32 ADC pin.

The *other* rail face is HTPLA (insulative) — it provides the mechanical support but doesn't participate electrically. Or, make the second rail the ground/sense return path.

```
Side view of conductive rail:

    V+ ─────────────────────────────── GND
    ══════════════════════════════════  ← Entire rail face is conductive
              ○ Ball here
              │
              ├──→ Voltage at this point = V+ × (distance from V+ end) / (total length)
              │
         Analog position
```

**Advantage:** True continuous position sensing, not discrete. One conductive rail, two wires. No bands, no encoding, no scanning.

**Limitation:** The conductive rail's total resistance needs to be reasonable for the voltage divider to work. For a 300mm rail face, 3mm wide, 0.4mm thick:
- ProtoPasta: ~140 kΩ (too high — ADC input impedance issues)
- Amolen: ~6.6 kΩ (workable with a buffer op-amp or ESP32's high-impedance ADC)
- BlackMagic3D: ~2.8 kΩ (excellent — works directly with ESP32 ADC)

This is a case where the lower-resistivity filament pays off. With BlackMagic3D, the voltage divider gives a clean analog signal directly.

#### Architecture E: Multi-Zone Rails with Printed Vias

Divide each rail face into zones along the ramp length. Each zone connects via a printed "via" (a conductive trace running through the interior of the part) to a separate bus line at the bottom of the part. The bus lines route to a connector pad at one end.

This is the fully general architecture: each rail zone is independently addressable. With N zones on the left rail and M zones on the right rail, you have N×M unique ball positions (each position = one left zone + one right zone combination).

The H2D prints the via routing inside the V-groove body — conductive traces running from the rail surface, through insulative HTPLA, down to bus lines along the bottom of the part. This is true 3D circuitry that would be impossible to wire by hand.

#### Architecture F: Capacitive Rail Sensing (Contactless)

Print conductive pads *under* the rail surface (embedded one layer deep in HTPLA). The ball doesn't touch the conductive material at all — it rolls on HTPLA. But the steel ball's proximity changes the capacitance of each embedded pad. ESP32 capacitive touch pins detect this.

**Advantage:** Zero wear on conductive traces (they're buried). Works even if the ball surface is dirty or oxidized. Contactless = infinite lifespan.

**Disadvantage:** Lower sensitivity than direct contact. May need careful calibration. Works best with larger pads (10mm+).

### 2.5 V-Groove Design Parameters

| Parameter | Value | Notes |
|-----------|-------|-------|
| Groove angle | 90° | Standard, good balance of constraint and friction |
| Groove depth | 12–15mm | Ball center well below rim |
| Groove width (top) | 30–32mm | Ball sits comfortably |
| Band width (conductive) | 3–8mm | Along the groove length |
| Band width (insulative gap) | 2–3mm | Between conductive bands |
| Rail wall thickness | 3–5mm | Behind the rail face, contains bus routing |
| Bus trace routing | Inside the wall body | H2D prints via connections from rail face to internal bus |

### 2.6 Printing the V-Groove

The V-groove prints upside down (opening facing up on the print bed) for best surface quality on the rail faces. Both rail faces print as smooth, continuous surfaces — no support material needed since the V is self-supporting up to the 90° angle.

The conductive bands on each rail face are printed in-plane as horizontal features — perfect for maximizing conductivity (XY plane, not Z-direction). Each band is a few layers thick (0.4–0.8mm) on the rail face surface.

Internal bus traces print on lower layers, fully encapsulated in HTPLA, with short vertical vias (1–2 layers tall) connecting to the rail face bands above.

---

## 3. Connection Methods: Revised Recommendations

### 3.1 Carbon-Based Wire Glue vs. Silver Epoxy

You're right that MG Chemicals 8331 is overkill for this application. Here's why:

**The resistance budget:** Your conductive PLA traces already have 2–100 kΩ of resistance depending on filament and geometry. The joint between a wire and a trace pad adds some resistance on top of that. Silver epoxy adds ~0.01Ω. Carbon-based adhesive adds ~100–2000Ω. The difference between 0.01Ω and 2000Ω sounds enormous — but when your trace is already 50 kΩ, adding 2000Ω at the joint is a 4% increase. Electrically irrelevant for switch-closure detection.

**The silver in MG 8331 is paying for conductivity you don't need.** You're detecting on/off state, not measuring precision voltage. Any connection that adds less than ~10% of the total trace resistance is fine.

### 3.2 Recommended Connection Methods (Revised, Cheapest First)

**Tier 1 — Screw Terminal Pads (Free, on hand)**
Best for prototyping. Print a pad with a through-hole. M3 screw + washer clamps the wire against the conductive pad. Zero additional materials, completely reversible, reliable. You already have M3 hardware in KAM stock.

Resistance added: ~5–50Ω depending on contact pressure. Negligible.

**Tier 2 — Wire Embedding (Free)**
During printing, pause at the right layer and lay a short length of 30AWG magnet wire onto the conductive pad. Resume printing — the next conductive layer encapsulates the wire. This is the strongest and lowest-resistance connection possible. Takes planning in the slicer (pause-at-layer) but costs nothing.

Resistance added: <1Ω. The wire is mechanically trapped in conductive material.

**Tier 3 — Anders Products Wire Glue (~$10 for 9ml)**
Carbon-based conductive adhesive. Apply to pad, press wire in, let cure 12–48 hours. Adequate conductivity for signal-level work. Good vibration resistance (flexible cure, unlike brittle silver epoxy). Water-based, non-toxic.

Resistance added: ~200–2000Ω per joint. Fine for your resistance budget.

**Tier 4 — Bare Conductive Electric Paint (~$15 for 50ml)**
Paint conductive pads on any surface — even retroactively. Air-dries in 5–15 minutes. Sheet resistance of ~55 Ω/square. Also useful for repairing or extending conductive traces on finished prints.

Can do double duty: paint a pad for wire connection AND use it to bridge from a printed conductive trace to a through-hole component lead. It's basically conductive craft paint.

Resistance added: ~50–500Ω per joint (thin layer). Good for signal work.

**Tier 5 — DIY Graphite Epoxy (~$3 in materials)**
Mix graphite powder (from mechanical pencil lead ground to powder, or bought bulk) with standard 2-part epoxy at ~75% graphite by weight. Apply like any epoxy. Cures per the epoxy's spec (usually 5 minutes to 24 hours depending on type).

Resistance added: ~500–5000Ω per joint. Marginal but functional if joints are small.

**Tier 6 — Low-Temperature Solder (Sn-Bi, ~$10 for a tube)**
Melts at 138°C — just barely below PLA's softening point. Use a temperature-controlled iron at 150–160°C with a fine tip. Quick application (2–3 seconds max). Creates a metallic bond. Best electrical performance of any adhesive method.

Resistance added: <0.1Ω. Excellent.

Risk: You're right at PLA's thermal limit. Takes practice to avoid deforming the plastic. Not recommended for novices, but with your equipment background, you'll be fine.

**Tier 7 — MG Chemicals 8331 Silver Epoxy (~$25)**
Reserve for critical connections where you need bulletproof reliability AND low resistance. Production pieces that will run for months. The precision joints — not every connection on every prototype.

### 3.3 Recommended Strategy

For prototyping: **Screw terminal pads** (Tier 1). Fast, free, reversible.

For production ramp pieces: **Wire embedding** (Tier 2) for permanent internal connections + **Wire Glue or Bare Conductive Paint** (Tier 3/4) for external attachment points.

Skip the silver epoxy unless you're building something that needs to survive years of continuous operation AND you need sub-ohm joint resistance. That's not this project phase.

---

## 4. Updated Prototype Recommendations

Based on the rail/V-groove analysis, I'd recommend adding a new prototype to the sequence:

### Prototype #1A: V-Groove with Flush Conductive Bands

**Purpose:** Test the flush-band approach — no raised bumps, no bounce concern.

**Design:** A 150mm V-groove ramp segment (90° groove, 12mm deep) printed on the H2D. Left rail face has 5 conductive bands (3mm wide, 5mm apart), right rail face has 5 conductive bands (offset by half a pitch from the left). All bands are flush with the HTPLA rail surface. Two bus traces (left bus, right bus) run through the interior. Two screw terminal pads at the bottom for wire attachment.

**Test:** Roll ball through groove. Measure resistance across the two bus pads. Compare the signal quality (clean closures vs. noisy/intermittent) with the raised-trace flat ramp (Prototype #1 from the original document). This tells us whether flush bands in a V-groove really solve the bounce problem.

**Print time:** ~45 minutes.
**Materials:** ProtoPasta + HTPLA, both on hand.

This becomes the deciding test: if flush V-groove bands work reliably, that becomes the standard architecture for all ramp-based detection in KAM.

---

*End of addendum. Complements the main feasibility study.*
