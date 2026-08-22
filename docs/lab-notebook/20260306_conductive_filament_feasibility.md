# KAM Conductive Filament Sub-System — Feasibility Study & Creative Applications

**Project:** Kinetic Art Mesh (KAM) — Conductive Filament Sub-System
**Date:** 2026-03-06
**Ball:** Standard 1-1/16" steel pinball (~27mm, ~80g, chrome steel, electrically conductive)
**Printer:** Bambu Lab H2D (dual-nozzle, independent retraction)
**Structural Material:** HTPLA (high-temp PLA)
**Conductive Material:** See Section 2 for comparison; ProtoPasta Conductive PLA on hand
**Integration:** Standalone demo pieces first, KAM-node-compatible later

---

## 1. Core Concept

A steel pinball rolling across a surface makes contact with raised conductive traces printed in conductive filament. When the ball simultaneously touches two traces that belong to different conductors, it bridges them and closes a circuit. This momentary closure triggers an event — a light, a sound, a signal.

The H2D's dual-nozzle system prints both conductive and insulative (HTPLA) material in a single part, creating complex internal circuitry with no post-assembly wiring for the traces themselves. The ball becomes a rolling switch.

**Why this works physically:** A chrome steel pinball has near-zero surface resistivity. When it contacts two conductive PLA traces simultaneously, the circuit path is: Trace A → ball surface contact patch → ball bulk metal → ball surface contact patch → Trace B. The ball's resistance is negligible (~milliohms). The limiting factor is the contact resistance at the trace-to-ball interface and the trace resistance itself.

---

## 2. Conductive Filament Selection

### 2.1 Filament Comparison (PLA-based, H2D-compatible)

Only PLA-based conductive filaments bond well to HTPLA in dual extrusion. The following are ranked by volume resistivity (lower = better):

| Filament | Resistivity (Ω·cm) | Print Temp | Price/kg | Availability | Notes |
|----------|-------------------|------------|----------|--------------|-------|
| BlackMagic3D Graphene PLA | 0.6 | ~215–230°C | ~$325 | BlackMagic3D, Amazon | Graphene filler. 25× more conductive than ProtoPasta. Strongest mechanical properties. |
| Functionalize F-Electric | 0.75 | 215–230°C | ~$312 | Amazon, specialty | Carbon nanotube filler. Excellent layer adhesion. 20× better than ProtoPasta. |
| Amolen Conductive PLA | 1.42 | 220–250°C | ~$35 | Amazon, widely stocked | Carbon black filler. 10× better than ProtoPasta. **Best value.** |
| ProtoPasta Conductive PLA | 15 (XY) / 115 (Z) | 215–230°C | ~$100 | Proto-Pasta, MatterHackers | Carbon black filler. The most documented option. You have this on hand. |

**Non-PLA options (not recommended for this sub-system):**

| Filament | Resistivity (Ω·cm) | Why Not |
|----------|-------------------|---------|
| Multi3D Electrifi | 0.006 | Metal-polymer composite. Prints at 130–160°C. Won't bond to HTPLA. Extremely expensive (~$200/17m). Brittle. |
| Koltron G1 (PVDF + Graphene) | 2.0 | PVDF base, prints at 265–280°C. Won't bond to HTPLA. |
| Recreus Conductive Filaflex (TPU) | 3.9 | Flexible TPU. Won't bond to HTPLA. Prints at 20mm/s. |
| ESD-grade PETG filaments | 10⁶–10⁹ | Static-dissipative only, not truly conductive. Useless for circuit closure. |

### 2.2 Recommendation

**Start with ProtoPasta (on hand) for proof-of-concept.** Its 15 Ω·cm in-plane resistivity is adequate for switch-closure detection — the ball's near-zero resistance dominates the circuit. The traces are switches, not power conductors.

**Upgrade to Amolen Conductive PLA for production pieces** if ProtoPasta proves marginal. At 1.42 Ω·cm and $35/kg, it's the sweet spot of performance and cost. The 10× lower resistivity gives significantly more current through LEDs and more reliable signal detection.

**Reserve BlackMagic3D or Functionalize for high-performance applications** where you need to drive LEDs directly from trace current without amplification, or where trace lengths exceed 15cm.

### 2.3 Key Numbers for Circuit Design

For a typical trace geometry (0.8mm wide × 0.4mm tall × 50mm long) using ProtoPasta:

- Cross-section area: 0.32 mm² = 0.0032 cm²
- Length: 50mm = 5 cm
- Resistance = ρ × L / A = 30 × 5 / 0.0032 = **~47 kΩ per trace**

Same trace in Amolen (1.42 Ω·cm):
- Resistance = 1.42 × 5 / 0.0032 = **~2.2 kΩ per trace**

Same trace in BlackMagic3D (0.6 Ω·cm):
- Resistance = 0.6 × 5 / 0.0032 = **~940 Ω per trace**

**Contact resistance** at the ball-to-trace interface adds 100–1000 Ω depending on surface finish, pressure (ball weight helps here — 80g = ~0.8N on a contact patch), and trace surface quality.

**Bottom line:** With ProtoPasta, total circuit resistance when ball bridges two 50mm traces is roughly 50–100 kΩ. That's too high to light an LED directly (needs ~20mA at ~2V = 100Ω), but trivial for a microcontroller GPIO to detect as a digital input with pull-up. With Amolen, total resistance drops to ~5–10 kΩ — still marginal for direct LED drive but excellent for transistor-switched LEDs. With BlackMagic3D, total resistance is ~2–5 kΩ — approaching direct LED drive territory with low-current LEDs.

---

## 3. Feasibility Assessment

### 3.1 Will the Ball Reliably Close Circuits?

**Yes.** This is the strongest part of the concept.

The 27mm chrome steel ball has a large contact footprint. On a flat surface, a steel ball deforms elastically against a rigid surface under its own weight. The Hertzian contact patch is small (~0.3mm diameter) but more than adequate for electrical contact. On a *raised* conductive trace (which is what we're designing), the ball sits partially in/on the raised feature, increasing the contact area and the mechanical reliability of the connection.

**Factors that help:**
- Ball is heavy (80g) — provides consistent contact pressure
- Chrome steel is an excellent conductor and doesn't oxidize quickly
- Raised traces naturally guide the ball and ensure contact
- Ball diameter (27mm) is much larger than trace spacing — easy to bridge two traces simultaneously

**Factors that could cause issues:**
- Dust or debris on traces (mitigate: enclosed ramp channels, periodic cleaning)
- Wear on conductive traces over thousands of rolls (mitigate: wider traces, harder filament like BlackMagic3D graphene)
- Inconsistent contact on very thin traces (mitigate: make traces 1.5–3mm wide, not minimum line width)

### 3.2 Will the H2D Print This Reliably?

**Yes, with caveats.**

The H2D's independent nozzle retraction (not purge-based) is ideal for this application. Each nozzle lifts out of the way when not active, preventing contamination between materials. Key considerations:

- **Minimum conductive feature size:** Practical minimum is 2 extrusion widths (~0.8mm with a 0.4mm nozzle). For reliability, design traces at 1.5–3mm wide (3–6 extrusion widths).
- **Trace height (raised above surface):** 1–2 layer heights (0.2–0.4mm) is sufficient. The ball only needs to make contact — it doesn't need deep channels.
- **Internal routing:** The H2D can print conductive traces *inside* the part, encapsulated by HTPLA, with exposed contact pads only where needed. This is the key advantage of dual extrusion — buried wiring.
- **Purge considerations:** When switching between nozzles, some purge is needed to clear residual material. Bambu Studio handles this automatically, but it means small conductive features surrounded by HTPLA may have slight contamination at boundaries. Design conductive features with 1–2mm margins.
- **Print orientation:** Conductive traces should be printed in the XY plane (horizontal) whenever possible. Z-direction conductivity is 4× worse due to inter-layer resistance.

### 3.3 Will the Conductive PLA Bond to HTPLA?

**Yes.** Both are PLA-based polymers. ProtoPasta Conductive PLA uses Natureworks 4043D PLA as its base resin — the same family as most HTPLA formulations. Multi-material PLA-to-PLA interfaces in dual extrusion bond as strongly as the bulk material. The interface is a chemical weld, not just mechanical adhesion.

**Tip:** Print conductive PLA at 220°C and HTPLA at 215–220°C. Matching temperatures improves inter-material bonding. Both materials print on a 60°C bed.

### 3.4 Electrical Isolation Between Traces

**Critical design rule:** Conductive traces that should be electrically isolated must be separated by at least 2mm of insulative HTPLA. The conductive filament is resistive enough that even 1mm of HTPLA provides gigaohm-level isolation, but 2mm provides margin for any boundary contamination from nozzle switching.

For traces embedded inside a part (buried wiring), the isolation is inherently good — HTPLA fully encapsulates each trace. For surface traces (where the ball makes contact), ensure no conductive filament bridges between adjacent traces during printing. This is a slicing concern — Bambu Studio's multi-material slicing handles it correctly if you model the traces as separate bodies.

---

## 4. The Embedded Bus Architecture

You identified the key scaling problem: if a ramp has 100 conductive lines, you can't run 200 wires (2 per line) back to a controller. The answer is an embedded bus — conductive traces printed *inside* the part that act as shared conductors.

### 4.1 Two-Wire Bus (Simplest)

The simplest architecture for a "lighted path" ramp:

```
Cross-section of ramp (ball rolls left to right, gravity carries it down):

        Ball →  ○
               ╱ ╲
    Trace A ══╡   ╞══ Trace B     ← Surface traces (exposed, raised)
              │   │
    Bus A  ───┘   └─── Bus B      ← Buried traces (inside the part)
              │   │
              │   │
              ↓   ↓
         To external circuit
         (one connection per bus,
          not per trace)
```

Every odd-numbered surface trace connects to **Bus A** (a single conductive trace running the length of the ramp, buried inside). Every even-numbered surface trace connects to **Bus B** (a parallel buried trace). When the ball bridges an odd trace and an even trace simultaneously, it connects Bus A to Bus B through its body.

**Result:** Only 2 external wires needed, regardless of how many surface traces exist. The ball closing *any* adjacent pair lights *all* LEDs connected across the bus (or triggers a single detection event).

**Limitation:** You can't tell *which* pair was bridged. All events look identical electrically.

### 4.2 Charlieplexed Bus (Individual Addressability)

To identify *which* trace pair the ball is on (for sequential LED lighting, position tracking, or tone generation), use a multi-wire bus:

With **N bus lines**, you can uniquely address **N × (N-1)** trace pairs using Charlieplexing. For example:

- 3 bus lines → 6 unique positions
- 4 bus lines → 12 unique positions
- 5 bus lines → 20 unique positions
- 8 bus lines → 56 unique positions
- 10 bus lines → 90 unique positions

Each surface trace pair connects to a unique combination of two bus lines. The microcontroller scans the bus lines to determine which pair is bridged.

**Implementation:** The H2D prints 3–10 parallel conductive traces running the length of the ramp, buried inside the part. At each surface contact position, two of these bus lines are routed up to surface traces via conductive "vias" (vertical connections through the part). The pattern of which bus lines connect to which surface position follows the Charlieplexing matrix.

**This is where the H2D's 3D circuitry capability really shines.** The internal routing is impossible to achieve with post-production wiring — it *must* be printed in place.

### 4.3 Resistor Ladder Bus (Analog Position Sensing)

An even simpler approach for continuous position sensing: print a single long resistive trace running the full length of the ramp. Connect one end to a known voltage, the other to ground. The ball, touching the trace at any point, creates a voltage divider. An analog input on the microcontroller reads the voltage, which maps to the ball's position.

```
Ramp (side view):

    V+ ────────────────────────── GND
    ═══════════════════════════════  ← One long conductive trace
           ○ Ball touches here
           │
           ├──→ To ADC input on ESP32
           │    Reads voltage proportional to position
```

**Pros:** Only 3 wires total (V+, GND, sense). Continuous position, not discrete. Simple to implement.
**Cons:** Requires the ball to touch only one trace (not bridging two). Contact resistance variations add noise. Best for straight ramps, not branching paths.

### 4.4 Shift Register Bus (Many LEDs, Few Wires)

For driving many individual LEDs from an embedded bus, print the bus with enough lines to carry shift register signals:

- **Data line** (1 conductive trace)
- **Clock line** (1 conductive trace)
- **Latch line** (1 conductive trace)
- **V+ and GND** (2 conductive traces)

Total: 5 embedded bus lines. At intervals along the ramp, the bus lines route to small pads where surface-mount shift register ICs (74HC595 or similar) can be soldered or socketed. Each shift register drives 8 LEDs. Daisy-chain them for unlimited expansion.

This is the "embedded bus with distributed electronics" approach — the 3D print carries the bus wiring, and small PCBs or bare ICs are attached at intervals for local LED driving.

---

## 5. Creative Applications — Complete Catalog

### 5.1 Lighted Path (Sequential LEDs)

**Concept:** A ramp with dozens of horizontal conductive traces. As the ball rolls down, it bridges successive trace pairs, each closure momentarily lighting an LED (or LED strip segment) positioned alongside the ramp. The visual effect: a streak of light follows the ball.

**Implementation tiers:**

**Tier 1 — Passive (no microcontroller):**
Each trace pair directly powers an LED through a current-limiting resistor (or the trace's own resistance serves as the limiter). The ball bridges the pair, current flows through the LED, light appears. Ball moves on, circuit opens, light goes out. Requires a conductive filament with low enough resistivity to drive LEDs — BlackMagic3D or Functionalize recommended. With ProtoPasta, use low-current LEDs (2mA types) or add transistor amplification.

Circuit per trace pair:
```
Bus A ──→ [Trace A (exposed)] ──→ ○ Ball ──→ [Trace B (exposed)] ──→ LED ──→ Bus B
                                                                      ↑
                                                            (current-limiting R
                                                             may be the trace itself)
```

**Tier 2 — Transistor-amplified (no microcontroller):**
Each trace pair connects to the base of a small NPN transistor (2N2222 or similar) through a base resistor. The transistor switches a separate LED power circuit. The ball's circuit closure provides the small base current (~100μA — easily achievable even with ProtoPasta's resistance). The transistor supplies the full LED current from a separate clean supply.

```
Bus A ──→ [Trace A] ──→ Ball ──→ [Trace B] ──→ R_base ──→ Base of NPN
                                                            │
                                                     Collector ──→ LED ──→ V+
                                                            │
                                                         Emitter ──→ GND
```

This approach works with *any* conductive filament, including ProtoPasta. A transistor needs only ~0.7V and ~100μA at the base to switch. Even with 100 kΩ total trace resistance, a 12V bus drives 120μA — enough.

**Tier 3 — ESP32-driven (full programmable):**
The Charlieplexed bus (Section 4.2) feeds into an ESP32. The ESP32 scans the bus lines, determines which trace pair is bridged, and drives the corresponding LED via a GPIO pin or LED driver IC. Enables color effects (WS2812B addressable LEDs), fade-in/fade-out, speed-dependent brightness, chase patterns, and MQTT integration with the KAM dashboard.

### 5.2 Ball Detection Strip (Replacement for Photoswitch)

**Concept:** A simple pair of parallel conductive traces printed on a flat surface or embedded in a ramp. When a ball rolls across them, the circuit closes, signaling "ball present." This replaces the IR break-beam sensors (Adafruit ADA2167) currently used in KAM nodes for ball detection.

**Advantages over IR break-beam:**
- No separate emitter and receiver to align
- No optical path that dust can block
- No electronics at the detection point — the traces *are* the sensor
- Can be integrated directly into ramps, funnels, tracks — anywhere a ball rolls
- Zero power consumption when no ball is present (purely passive)
- Costs essentially nothing (a few mm of conductive filament)

**Disadvantages vs. IR break-beam:**
- Requires physical contact (ball must touch both traces)
- Conductive traces wear over time (IR sensors don't)
- Only detects conductive balls (our chrome steel pinball is perfect; wouldn't work with glass marbles)

**Implementation:**
Two parallel conductive traces, 3mm wide, spaced 5mm apart (edge-to-edge), printed slightly raised (0.3mm above the insulative surface). The 27mm ball spans both traces easily. Connected via buried bus to an ESP32 GPIO with internal pull-up. Detection is a simple digitalRead() — LOW means ball present.

**This could become a KAM standard** for ball detection in 3D-printed ramp segments. Print the detector directly into the ramp — no separate sensor purchase, no mounting, no wiring at the detection point.

### 5.3 Tone Ramp (Sound from Rolling Speed)

**Concept:** A curved ramp where the spacing between conductive trace pairs varies along the length. As the ball accelerates (gravity), it bridges trace pairs more frequently. The time between successive closures maps to a frequency. The ramp's curvature determines the pitch contour — a straight ramp gives a linear frequency ramp, a concave ramp gives an accelerating tone, a convex ramp gives a decelerating tone.

**Implementation:**

**Tier 1 — Direct oscillation (passive):**
The ball bridges a trace pair → connects to a piezo buzzer or small speaker through a simple oscillator circuit (555 timer or equivalent). The ball's rolling speed sets the trigger rate, which becomes an audible rhythm. Not a clean tone, but a percussive "tick-tick-tick" that accelerates as the ball speeds up. Has a real kinetic feel.

**Tier 2 — ESP32 tone synthesis:**
An ESP32 reads the Charlieplexed bus, computes the time delta between successive closures, and maps it to a frequency. The ESP32 generates the tone via its DAC output to a small speaker or amplifier. The result is a smooth, continuously-varying pitch that rises as the ball accelerates down the ramp.

**Ramp geometry for musical effects:**

| Ramp Shape | Speed Profile | Tone Effect |
|------------|--------------|-------------|
| Straight slope | Linear acceleration | Rising pitch, linear ramp |
| Concave (bowl-shaped) | Increasing acceleration | Rapidly rising pitch — dramatic |
| Convex (hill-shaped) | Decreasing acceleration | Pitch rises then plateaus |
| S-curve | Acceleration → deceleration → acceleration | Pitch rises, dips, rises — musical phrase |
| Spiral descent | Constant speed (friction-limited) | Steady tone — drone |
| Switchback (zig-zag) | Alternating acceleration and deceleration | Warbling, vibrato-like |

**Trace spacing for pitch mapping:**
If traces are spaced D mm apart and the ball travels at velocity V mm/s, the crossing frequency is V/D Hz. At typical rolling speeds (50–300 mm/s on a moderate slope), trace spacings of 5–20mm produce crossing frequencies of 2.5–60 Hz. These are below audible range (20 Hz), so the ESP32 should multiply the crossing frequency by a factor (e.g., 10×) to produce audible tones of 25–600 Hz.

Alternatively, use the crossing interval as a *trigger* for a synthesized note, and map the interval to pitch. Shorter interval = higher pitch. This gives clean, musical tones regardless of the raw crossing frequency.

### 5.4 Velocity Measurement Strip

**Concept:** Two conductive trace pairs separated by a known distance. Measure the time between the first pair's closure and the second pair's closure. Distance / time = velocity.

**Use cases in KAM:**
- Dashboard telemetry: "Ball entered Node 7 at 0.35 m/s"
- Speed-dependent effects: faster balls trigger different art responses
- Quality control: detect stuck or slow-rolling balls
- Tuning: measure actual ball speed on ramps to validate slope design

**Implementation:** Two detection strips (Section 5.2), separated by 50–100mm. ESP32 timestamps each closure using micros(). Velocity = distance / delta_t. Accuracy is limited by contact bounce, but averaging over multiple trace pairs (use 4 traces, measure 3 intervals) improves it significantly.

### 5.5 Direction Detection

**Concept:** Three traces in sequence: A, B, C. If the ball crosses A→B→C, it's moving right. If C→B→A, it's moving left. The ESP32 reads the crossing order to determine direction.

**Use cases:** Detecting balls rolling backward (jam condition), determining which way a ball exits a junction, counting balls in each direction on a shared track.

### 5.6 Ball Counter / Odometer

**Concept:** A single detection strip at a fixed point. Every closure increments a counter. Over time, this counts total balls that have passed that point.

**Use cases:** Dashboard statistics, throughput monitoring, art installations that evolve based on cumulative ball count (e.g., color changes after every 100 balls).

### 5.7 Conductive Dot Matrix (Planar Surface Detection)

**Concept:** For the Magnet Table or any flat surface, print a grid of conductive dots (or short trace segments) in a matrix pattern. Rows connect to one set of bus lines, columns to another. When the ball sits on the surface, it bridges a row trace and a column trace, giving (row, column) position.

```
Top view of dot matrix surface:

    Col 1   Col 2   Col 3   Col 4   Col 5
      │       │       │       │       │
  ──  ●  ──  ●  ──  ●  ──  ●  ──  ●  ──  Row 1
      │       │       │       │       │
  ──  ●  ──  ●  ──  ●  ──  ●  ──  ●  ──  Row 2
      │       │       │       │       │
  ──  ●  ──  ●  ──  ○  ──  ●  ──  ●  ──  Row 3  (ball here: Row 3, Col 3)
      │       │       │       │       │
  ──  ●  ──  ●  ──  ●  ──  ●  ──  ●  ──  Row 4
      │       │       │       │       │

  ● = conductive dot (raised 0.3mm)
  ○ = ball contact position
  ── = row bus (buried)
  │  = column bus (buried)
```

With 10 row lines and 10 column lines (20 total bus traces), you get a 10×10 grid = 100 position points. The H2D prints the row buses on one layer level and column buses on another, crossing without contact (separated by a layer of HTPLA insulation between them).

**This is a position sensor that's printed into the surface itself.** No camera, no magnets, no encoders. The ball tells you where it is by its electrical contact with the surface.

### 5.8 Pressure/Weight Sensing (Conductive Flex Pads)

**Concept:** Print a slightly flexible conductive pad (thin conductive PLA over a hollow air gap). When the ball sits on it, the pad deflects, changing its resistance. Measure resistance to detect ball presence and approximate weight/pressure.

This is less reliable than direct contact switching but enables detection through a thin non-conductive surface layer — the ball doesn't need to touch the conductive material directly.

### 5.9 Capacitive Proximity Detection

**Concept:** A conductive trace acts as one plate of a capacitor. The grounded steel ball approaching the trace changes the capacitance. An ESP32 running a capacitive sensing library (CapacitiveSensor or TouchRead on native touch pins) detects the ball's proximity *without physical contact*.

**Use cases:** Detecting a ball approaching a junction before it arrives (for preemptive gate switching), detecting ball presence through a non-conductive surface, touchless art effects triggered by ball proximity.

**Implementation:** Print a large conductive pad (10mm × 10mm or larger) on the surface or just below it. Connect to an ESP32 touch-capable GPIO pin (GPIO 0, 2, 4, 12, 13, 14, 15, 27, 32, 33). The ESP32's built-in capacitive touch peripheral detects the ball from 5–15mm away.

### 5.10 Musical Xylophone Ramp

**Concept:** A stepped ramp where each step has a different trace-pair spacing that maps to a musical note. As the ball drops from step to step, each landing triggers a note. The physical geometry of the steps determines the melody.

**Implementation:** Combine the tone generation from Section 5.3 with a stepped physical structure. Each step has one trace pair. The ESP32 plays a pre-mapped MIDI note for each step. Artists design the step sequence to create melodies. Different ramp geometries = different songs.

### 5.11 Light Organ / VU Meter Ramp

**Concept:** A vertical column of LEDs next to a ramp. As the ball rolls down, the lit position tracks the ball — like a VU meter or equalizer display following the ball's position in real-time.

**Implementation:** Charlieplexed or shift-register bus architecture (Section 4.2 or 4.4) feeds into an LED strip. The ESP32 reads ball position and drives the corresponding LED segment. WS2812B (NeoPixel) strips make this trivial — one data pin controls the entire strip, and the ESP32 just sets the active pixel based on detected position.

### 5.12 Conductive Switch Gate

**Concept:** At a junction where the ball's path splits, a conductive trace pair acts as a selector. The ball rolls across the traces, and the closure triggers a gate mechanism (servo, solenoid, or gravity latch) that routes the ball left or right.

**This replaces the IR sensor + gate combination** currently planned for the KAM Crossroads node with a single printed part. The detection and triggering happen at the same physical location — the ball's own passage activates the switch.

### 5.13 Rolling Contact Encoder (Position Tracking)

**Concept:** Print a fine pattern of alternating conductive and insulative stripes (like a barcode) on a ramp surface. As the ball rolls across, it generates a pulse train. Count the pulses for distance. Read the pulse rate for speed. Use a quadrature pattern (two offset channels) for direction.

**Resolution:** With 2mm stripe pitch and a 27mm ball, you get ~13 stripes per ball diameter, yielding ~2mm position resolution. Finer stripes (1mm pitch) give ~1mm resolution, but this approaches the H2D's minimum reliable feature size for conductive traces.

### 5.14 Conductive Brake Pad

**Concept:** A section of ramp covered in conductive traces connected to a resistive load. As the ball rolls through, eddy current effects from the conductive path create a slight braking force. More practically: the ball's passage generates tiny currents in the traces, and the resistive load dissipates that energy as heat, slowing the ball slightly.

**Reality check:** The effect would be negligible with conductive PLA's high resistivity. This is more of a conceptual curiosity than a practical brake. A much more effective brake would be a copper coil under the ramp (eddy current brake) — but that's outside the conductive filament scope.

### 5.15 Data Logger Surface

**Concept:** A planar surface with a matrix (Section 5.7) that logs the ball's path over time. The ESP32 records (x, y, timestamp) for every matrix crossing. Over hours of operation, the logged path data creates a heat map showing where balls spend the most time, which routes are most popular, and how ball behavior changes over time.

**Visualization:** Display the heat map on the KAM dashboard via MQTT. Artists can see how visitors interact with their node.

### 5.16 Audience-Interactive Conductive Surface

**Concept:** Print conductive traces on the *outside* of a node's surface where audience members can touch them. Human skin is conductive enough to close circuits between traces. Combine ball-triggered traces (inside) with human-triggered traces (outside) for interactive art where the audience and the ball collaborate.

### 5.17 LED Matrix Display Under the Ball

**Concept:** A flat surface with an embedded LED matrix beneath a transparent or translucent cover. Conductive dot matrix (Section 5.7) tracks the ball's position. The ESP32 drives the LED matrix to create patterns centered on the ball — a glow that follows the ball, a trail that fades behind it, ripple effects radiating from the ball's position.

### 5.18 Conductive Track for Continuous Power Delivery

**Concept:** Two parallel conductive traces running the full length of a track, powered at the ends. Small electronic modules (LED drivers, sensors, microcontrollers) mounted along the track tap into these bus traces for power. The bus traces act like third-rail power delivery — the electronics are powered by the printed wiring.

**Use case:** Distributed sensing/lighting along a long ramp with only 2 external wires. Modules are soldered or clipped to exposed pad locations along the bus.

---

## 6. Strategies for Connecting External Components to 3D-Printed Circuits

This is the practical challenge: getting from conductive PLA traces inside a printed part to real-world components (LEDs, wires, PCBs, connectors).

### 6.1 Exposed Pad + Soldering

**How:** Design the part with a flat conductive pad (5mm × 5mm minimum) exposed on the surface. Solder a wire or component lead directly to the pad.

**Feasibility:** Conductive PLA is solderable with care. The PLA base softens at ~180°C, and solder melts at ~190–220°C (lead-free), so you have a narrow window. Use a low-temperature solder (Sn-Bi, melts at ~138°C) and a temperature-controlled iron set to 160°C. Apply briefly — 2–3 seconds max. The carbon filler in conductive PLA doesn't wet well, so mechanical adhesion (solder wrapping around the pad's edges) is more reliable than chemical bonding.

**Tip:** Print the pad slightly recessed so solder pools in the depression and locks in mechanically.

### 6.2 Exposed Pad + Conductive Epoxy

**How:** Apply conductive silver epoxy (MG Chemicals 8331 or similar) to bond a wire or component to a conductive pad. No heat required.

**Feasibility:** Excellent. Conductive epoxy is the most reliable method for connecting to carbon-filled filament. Resistance of the epoxy joint is ~0.01 Ω — negligible. Bonds mechanically and electrically. Cure time: 4–24 hours depending on product.

**Cost:** MG Chemicals 8331 is ~$25 for a dual-syringe kit (enough for hundreds of connections).

**This is the recommended connection method for production pieces.**

### 6.3 Printed Socket / Press-Fit Pin

**How:** Design a hole or socket in the printed part at the conductive pad location. Press-fit a standard header pin, pogo pin, or machine pin into the socket. The pin makes contact with the conductive material inside the socket walls.

**Feasibility:** Good for connections that need to be removable. The conductive PLA's compliance provides some spring force to grip the pin. Print the socket 0.1mm smaller than the pin diameter for a tight interference fit. For more reliable contact, apply a drop of conductive grease inside the socket.

### 6.4 Screw Terminal Pads

**How:** Print a conductive pad with an M3 screw hole through it. An M3 screw and washer clamp a ring terminal or bare wire against the conductive pad.

**Feasibility:** Very reliable, removable, and requires no specialty materials. The screw pressure ensures consistent contact. The M3 hardware is already in the KAM standard parts inventory.

**This is the recommended method for prototype/development connections** where you'll be changing things frequently.

### 6.5 Spring Clips / Pogo Pin Arrays

**How:** Mount spring-loaded pogo pins on a small PCB or 3D-printed bracket. Press the bracket against exposed conductive pads. Springs maintain consistent contact pressure.

**Feasibility:** Best for modular connections where parts are frequently swapped. Pogo pins (~$0.50 each) provide reliable contact without soldering. Good for connecting a removable LED board to a fixed ramp.

### 6.6 Conductive Tape Bridge

**How:** Apply copper tape (with conductive adhesive) across the boundary between a conductive pad and a conventional wire/PCB trace. The copper tape provides a low-resistance bridge.

**Feasibility:** Quick and dirty. Works for prototyping. Not durable for permanent installations — the adhesive weakens over time with vibration (which kinetic art installations definitely have).

### 6.7 Wire Embedding During Print (Pause-and-Insert)

**How:** Pause the print at a specific layer. Lay a thin wire (30 AWG magnet wire) across the conductive trace. Resume printing — the next conductive layer prints over the wire, embedding it.

**Feasibility:** This creates the strongest possible connection — the wire is physically encapsulated in conductive material. Requires careful print-pause coordination (Bambu Studio supports pause-at-layer). Best for critical connections where reliability is paramount.

### 6.8 Connector Tabs (Printed Mating Features)

**How:** Print interlocking tabs on mating pieces — one piece has exposed conductive pads on a protruding tab, the other has matching conductive pads in a recessing slot. When assembled, the pads make contact.

**Feasibility:** This enables modular conductive connections between printed pieces — like stacking KAM nodes but for conductive trace continuity. Design with 0.3mm clearance for easy assembly and 1mm pad overlap for reliable contact.

---

## 7. Practical First Prototypes

### 7.1 Prototype #1: Two-Trace Detection Strip

**Purpose:** Prove the concept works. Simplest possible test.

**Design:** A short ramp segment (~100mm long, ~40mm wide, 30° slope) with two raised conductive traces running horizontally across the ramp, 10mm apart. HTPLA body, ProtoPasta traces. Two screw terminal pads at the bottom edge for external wire connection.

**Test:** Connect a multimeter across the two pads. Roll the ball down the ramp. Observe resistance drop from open-circuit to ~50–150 kΩ as the ball bridges the traces. Confirm reliable contact.

**Print time:** ~30 minutes.
**New materials:** None (ProtoPasta on hand, HTPLA likely on hand or cheap to acquire).

### 7.2 Prototype #2: LED Ramp (Transistor-Amplified)

**Purpose:** Prove the lighted path effect works with ProtoPasta's resistance levels.

**Design:** A 200mm ramp with 10 horizontal trace pairs, each connected to a transistor + LED on a small external breadboard. Two embedded bus traces (Bus A, Bus B) run internally, with alternating surface traces connected to each bus. Each trace pair has its own transistor amplifier on the breadboard.

**Components needed (per trace pair):**
- 1× 2N2222 NPN transistor (~$0.10)
- 1× 10kΩ base resistor (~$0.01)
- 1× LED (any color) (~$0.05)
- 1× 220Ω LED resistor (~$0.01)

Total for 10 pairs: ~$1.70 in components + breadboard (~$3).

**Test:** Roll ball down ramp. Each LED should light up momentarily as the ball crosses its trace pair. The "streak of light" effect should be visible.

### 7.3 Prototype #3: ESP32 Position-Tracked Ramp with NeoPixels

**Purpose:** Prove the full Charlieplexed bus + microcontroller + addressable LED chain.

**Design:** A 300mm ramp with a 4-line Charlieplexed bus (12 unique positions). ESP32 scans bus lines, detects ball position, drives a WS2812B NeoPixel strip (12 pixels) mounted alongside the ramp. The lit pixel tracks the ball's position. Color changes based on speed.

**Components:**
- 1× ESP32 (from KAM stock)
- 1× WS2812B strip, 12 pixels (~$3)
- 4× 10kΩ pull-up resistors (~$0.04)
- Breadboard + jumper wires (from stock)

### 7.4 Prototype #4: Tone Ramp

**Purpose:** Prove sound generation from rolling speed.

**Design:** A curved ramp (concave, ~250mm arc length) with 20 evenly-spaced trace pairs. ESP32 measures crossing intervals, maps to frequency, outputs tone via DAC to a small speaker.

**Expected result:** A rising-pitch "whooooop" as the ball accelerates down the concave ramp.

---

## 8. Design Rules and Best Practices

### 8.1 Trace Geometry

| Parameter | Recommended | Minimum | Notes |
|-----------|-------------|---------|-------|
| Trace width | 2–3mm | 1mm | Wider = lower resistance, more reliable ball contact |
| Trace height (above surface) | 0.3–0.6mm | 0.2mm (1 layer) | Higher = more reliable contact, but ball may "click" over them |
| Trace spacing (between a pair) | 8–15mm | 5mm | Must be less than ball diameter (27mm) so ball bridges both |
| Trace spacing (between pairs) | 3–5mm insulative gap | 2mm | Prevents unintended bridging between adjacent pairs |
| Bus trace width | 3–5mm | 2mm | Wider for lower resistance on long runs |
| Bus trace clearance (between buses) | 3mm | 2mm | Buried traces, but still need isolation margin |
| Pad size (for external connection) | 5mm × 5mm | 3mm × 3mm | Larger = easier to solder/epoxy |

### 8.2 Print Settings for Conductive Traces

| Setting | Value | Reason |
|---------|-------|--------|
| Nozzle temperature (conductive) | 220–230°C | Higher temp = better conductivity, better bonding to HTPLA |
| Nozzle temperature (HTPLA) | 215–220°C | Match close to conductive temp for bonding |
| Bed temperature | 60°C | Standard for both materials |
| Layer height | 0.2mm | Good balance of resolution and print speed |
| Conductive extrusion width | 0.5–0.6mm | Wider than standard for better bead-to-bead conductivity |
| Conductive print speed | 40–50 mm/s | Slower for consistent extrusion and conductivity |
| HTPLA print speed | 60–80 mm/s | Standard |
| Infill (conductive traces) | 100% solid | Air gaps kill conductivity |
| Infill (HTPLA body) | 20–30% | Standard structural infill |
| Nozzle size (conductive) | 0.4–0.6mm | 0.6mm recommended for reliability; 0.4mm works for fine traces |
| Purge volume (nozzle switch) | 700–800 mm³ | Per Bambu Studio recommendation for clean material transitions |

### 8.3 Orientation Rules

- Print conductive traces **horizontally** (in the XY plane) whenever possible
- If a trace must go vertical (a "via" connecting surface to buried bus), make it short — single-layer vertical connections only
- Route bus traces parallel to the print bed on a dedicated layer
- Cross bus traces on different layers (row bus on layer N, column bus on layer N+2, separated by 1 layer of HTPLA)

### 8.4 Slicing Strategy (Bambu Studio)

1. Model the part as a multi-body assembly in CAD: one body for the HTPLA structure, separate bodies for each conductive feature
2. Import into Bambu Studio as a single project with multiple objects
3. Assign HTPLA to the structural body, conductive filament to the trace bodies
4. Bambu Studio handles nozzle assignment and switching automatically
5. Verify in the layer preview that conductive traces are continuous and not interrupted by HTPLA incursions
6. Set purge volumes in the filament settings (700–800 mm³ in each direction)

---

## 9. Bill of Materials — Prototype Kit

### Materials on Hand
| Item | Status |
|------|--------|
| ProtoPasta Conductive PLA | On hand |
| ESP32 dev boards (3-pack) | On hand (KAM stock) |
| Jumper wires, breadboard | On hand (KAM stock) |

### Materials to Acquire

| Item | Qty | Est. Cost | Source | Notes |
|------|-----|-----------|--------|-------|
| HTPLA filament, 1.75mm, 1kg | 1 spool | ~$25 | Proto-Pasta or Amazon | Base material for all printed parts |
| WS2812B NeoPixel strip (60 LED/m, 1m) | 1 | ~$8 | Amazon | For Prototype #3 LED tracking |
| 2N2222 NPN transistors (50-pack) | 1 pack | ~$5 | Amazon | For Prototype #2 transistor-amplified LEDs |
| Standard LEDs assorted (100-pack) | 1 pack | ~$4 | Amazon | Various colors for prototyping |
| 220Ω resistors (100-pack) | 1 pack | ~$3 | Amazon | LED current limiting |
| 10kΩ resistors (100-pack) | 1 pack | ~$3 | Already in KAM stock | Pull-ups and base resistors |
| MG Chemicals 8331 conductive epoxy | 1 kit | ~$25 | Amazon | For production connections |
| Small speaker, 8Ω, 0.5W | 2 | ~$4 | Amazon | For Prototype #4 tone ramp |
| Amolen Conductive PLA, 500g (optional upgrade) | 1 | ~$18 | Amazon | If ProtoPasta proves too resistive |
| **Total new spend** | | **~$95** | | Most items also useful for future KAM nodes |

---

## 10. Risk Assessment

| Risk | Likelihood | Impact | Mitigation |
|------|-----------|--------|------------|
| Ball doesn't make reliable contact with traces | Low | High | Use raised traces (0.4mm+), wide traces (2mm+), clean ball surface. 80g ball provides good contact pressure. |
| ProtoPasta resistance too high for direct LED drive | High | Low | Expected and planned for. Transistor amplification (Tier 2) handles this. Or upgrade to Amolen/BlackMagic3D. |
| Conductive traces wear down from repeated ball contact | Medium | Medium | Use harder filament (BlackMagic3D graphene). Over-print traces slightly thicker. Replaceable ramp segments. |
| HTPLA-to-conductive-PLA bond fails (delamination) | Low | High | Both PLA-based — bond is chemical. Print at matched temperatures. Avoid sharp geometric transitions at material boundaries. |
| Nozzle contamination during material switches | Medium | Low | H2D's retraction system minimizes this. Set adequate purge volumes. Verify in test prints. |
| Embedded bus traces have high resistance on long runs | Medium | Medium | Use wider bus traces (3–5mm). Upgrade to lower-resistivity filament for runs >150mm. Or use copper wire embedding (Section 6.7). |
| Ball speed too fast for reliable detection | Low | Low | Ball speeds in KAM are 50–300 mm/s. Even at 300 mm/s, a 3mm trace is contacted for 10ms — ample time for ESP32 digital read (microsecond response). |

---

## 11. Evolution Roadmap

### Phase 1: Proof of Concept (Weeks 1–2)
- Print Prototype #1 (detection strip) with ProtoPasta
- Verify ball reliably closes circuit
- Measure actual resistance values
- Decide if ProtoPasta is adequate or upgrade needed

### Phase 2: LED Demonstration (Weeks 2–4)
- Print Prototype #2 (transistor-amplified LED ramp)
- Demonstrate the "streak of light" effect
- Refine trace geometry based on Phase 1 learning
- Test connection methods (screw terminal, conductive epoxy)

### Phase 3: Smart Ramp (Weeks 4–6)
- Print Prototype #3 (ESP32 + Charlieplexed bus + NeoPixels)
- Prove position tracking and addressable LED control
- Print Prototype #4 (tone ramp)
- Prove sound generation from ball speed

### Phase 4: KAM Integration (Weeks 6+)
- Design conductive detection strips for standard KAM ramp segments
- Replace IR break-beam sensors where appropriate
- Create conductive filament design templates for KAM artists
- Add conductive filament to the KAM node options alongside bare frame and Magnet Table

---

## 12. Open Questions for Future Sessions

1. **Annealing HTPLA:** Should the finished parts be annealed to improve heat resistance? Annealing PLA at ~100°C for 10 minutes crystallizes it, improving heat deflection temperature from ~60°C to ~120°C. However, annealing causes 1–3% dimensional shrinkage — this could break electrical contact at material boundaries. Needs testing.

2. **Trace wear rate:** How many ball passes before traces degrade? Need a test rig that rolls balls repeatedly and measures resistance over time. This determines whether conductive traces are viable for long-term KAM installations or only for temporary/demo pieces.

3. **Moisture sensitivity:** PLA absorbs moisture, which can affect both mechanical properties and conductivity. Conductive PLA may need drying before printing and sealed storage for filament spools. Investigate whether printed parts also degrade in humid environments.

4. **Multi-ball detection:** If two balls are on the surface simultaneously, they can create unintended circuit paths. The matrix architecture (Section 5.7) partially handles this (multiple closures appear in the scan), but the Charlieplexed bus may give ambiguous readings. Needs analysis.

5. **Artistic surface treatments:** Can conductive traces be painted, coated, or sealed without losing conductivity? If an artist wants to paint the ramp, they need to mask the traces or use conductive paint (like Bare Conductive) over them.

---

*End of feasibility study. Ready to proceed to prototyping on your go-ahead.*
