# Planar Quadrature Encoding & Capacitive Port Detectors

**Project:** KAM Conductive Filament Sub-System — Addendum #2
**Date:** 2026-03-06
**Parent:** 20260306_conductive_filament_feasibility.md

---

## 1. Planar Quadrature Encoding — From Rails to Surfaces

The V-groove quadrature encoder (Architecture C in the rail concepts document) works because two independent contact channels — left rail and right rail — provide two phase-shifted signals. On a flat surface, we don't have two physically separated rail faces. But we can achieve the same thing by exploiting the fact that a 27mm ball has a *wide contact footprint* on a flat surface, and that footprint can straddle multiple trace patterns simultaneously.

### 1.1 The Challenge on a Flat Surface

On a rail, the ball contacts two separated surfaces naturally (left face and right face). On a flat plane, the ball contacts at one point (or rather, one small Hertzian patch at the bottom). To get two independent channels on a flat surface, we need to make the ball touch two *spatially distinct* trace patterns at the same time, using the ball's width.

### 1.2 Solution: Interleaved Diagonal Stripe Patterns

Print two sets of diagonal conductive stripes at different angles across the flat surface. Each set connects to its own bus. The ball, sitting on the surface, contacts both stripe patterns simultaneously because its contact zone (even if small) sits at the intersection of stripes from both sets.

```
Top view of surface with two interleaved stripe sets:

    Set A (/) stripes:           Set B (\) stripes:          Combined:
    ╱  ╱  ╱  ╱  ╱  ╱           ╲  ╲  ╲  ╲  ╲  ╲           ╳  ╳  ╳  ╳  ╳
    ╱  ╱  ╱  ╱  ╱  ╱           ╲  ╲  ╲  ╲  ╲  ╲           ╳  ╳  ╳  ╳  ╳
    ╱  ╱  ╱  ╱  ╱  ╱           ╲  ╲  ╲  ╲  ╲  ╲           ╳  ╳  ╳  ╳  ╳

    Ball at any position touches one stripe from Set A and one from Set B.
    The combination identifies the ball's (x, y) position.
```

But there's a problem: on a flat surface, the Hertzian contact patch is tiny (~0.5mm diameter). The ball might sit *between* stripes. This works on rails because gravity forces the ball into the groove, guaranteeing contact. On a flat surface, there's no such guarantee.

### 1.3 Better Solution: Raised Grid Lines (Waffle Pattern)

Instead of flush stripes, print a shallow raised grid — like a waffle pattern — where the grid lines are conductive and the flat cells between them are insulative HTPLA. The ball always rests on the grid lines because they're the highest points on the surface.

```
Top view of waffle grid:

    ═══╪═══╪═══╪═══╪═══  ← Row traces (conductive, raised 0.3mm)
       │   │   │   │
    ═══╪═══╪═══╪═══╪═══
       │   │   │   │
    ═══╪═══╪═══╪═══╪═══       │ = Column traces (conductive, raised 0.3mm)
       │   │   │   │           ═ = Row traces
    ═══╪═══╪═══╪═══╪═══       ╪ = Intersection (isolation point — see below)
       │   │   │   │           Cells between grid lines = recessed HTPLA (insulative)

    Ball sits on the grid line intersections or along grid lines.
    It always contacts at least one row and one column.
```

**Critical detail at intersections:** Where a row trace crosses a column trace, they must NOT be electrically connected to each other. This is where the H2D's 3D capability shines. Print the row traces on one layer and the column traces on the layer above (or below), with a thin HTPLA insulation layer between them. At the surface, both are exposed at slightly different heights. The ball bridges them through its body.

Actually, an even cleaner version: the rows and columns are on the *same* surface level but are physically separated at the crossings by a tiny HTPLA island:

```
Zoomed intersection detail:

    ──── Row ────┐   ┌──── Row ────
                 │ H │
    ─── Column ──┤ T ├── Column ───
                 │PLA│
    ──── Row ────┘   └──── Row ────

    H = HTPLA island (0.5mm × 0.5mm), isolates row from column
    The ball is 27mm — it spans this tiny gap trivially
    Ball touches Row trace AND Column trace simultaneously
    → Row + Column = (x, y) address
```

### 1.4 The Planar Quadrature Concept

Now for the actual quadrature encoding on this grid. True quadrature gives you *direction* of motion, not just position. On a plane, that means direction in both X and Y.

**Approach:** Each row trace alternates between Bus A and Bus B. Each column trace alternates between Bus C and Bus D. As the ball moves across the surface, it generates two independent square-wave signals:

- **X-direction signal:** Alternating column contacts (C, D, C, D, ...) as the ball moves left/right
- **Y-direction signal:** Alternating row contacts (A, B, A, B, ...) as the ball moves up/down

For quadrature in each axis, offset the phase by half a pitch. In practice this means using *pairs* of closely-spaced traces instead of single traces:

```
Column pattern for X-axis quadrature:

    C₁ D₁  C₂ D₂  C₃ D₃  C₄ D₄     ← Pairs of columns
    │  │   │  │   │  │   │  │
    ↕  ↕   ↕  ↕   ↕  ↕   ↕  ↕       ← Each pair: one C bus, one D bus
    3mm 2mm gap    3mm  etc.           ← Pair spacing

    As ball moves right:
    State 1: Ball on C₁ only          → C=1, D=0
    State 2: Ball on C₁ and D₁        → C=1, D=1  (ball straddles pair)
    State 3: Ball on D₁ only          → C=0, D=1
    State 4: Ball between pairs        → C=0, D=0
    State 1: Ball on C₂ only          → C=1, D=0  (cycle repeats)

    Moving LEFT reverses the sequence: 1→4→3→2→1
    → Direction detected from state sequence
```

Same pattern for rows (A/B bus pairs) gives Y-direction quadrature.

**Total bus lines: 4** (A, B, C, D). From these 4 wires, the ESP32 decodes full 2D position and direction of travel on the surface. The resolution equals the trace pair pitch — if pairs are on 8mm centers, you get 8mm position resolution in both axes.

### 1.5 Practical Grid Parameters

| Parameter | Recommended | Notes |
|-----------|-------------|-------|
| Grid pitch (center-to-center between traces) | 8–12mm | Must be less than ball diameter (27mm) for guaranteed contact |
| Trace width | 3–4mm | Wide enough for reliable contact |
| Gap between traces in a pair | 2–3mm | Ball must straddle the pair |
| Gap between pairs | 3–5mm | Prevents ambiguity between adjacent pairs |
| Trace height above cell floor | 0.2–0.3mm | Ball sits on traces, not in cells |
| Insulative island at crossings | 0.5–1.0mm | Prevents row-column shorts |
| Bus routing | Buried internal layer | H2D prints buses underneath the grid |

### 1.6 What Planar Encoding Enables

**Real-time ball tracking on the Magnet Table.** Replace the XY endstop switches and step-counting with a conductive grid printed into the surface plate. The magnet moves the ball; the grid tells the ESP32 where the ball actually is. Closed-loop position control instead of open-loop step counting. This eliminates the lost-step problem entirely.

**Multi-ball tracking.** If two balls are on the surface, each contacts different grid intersections. The scanning algorithm sees two simultaneous row+column activations and can (with some cleverness) track both positions. This fails if both balls are on the same row or same column (ghosting), but for a large grid the probability is low, and anti-ghosting algorithms exist (used in keyboard matrices).

**Speed and trajectory mapping.** Log the ball's position over time. Compute velocity vectors. Display trajectory as a light trail on an LED matrix beneath the surface. The surface becomes a real-time tracker.

**Audience interaction.** Print the grid into the top surface of a node. Visitors place their hand on the surface — their fingers bridge grid traces just like the ball does, but at multiple points. Combine ball tracking with hand tracking for interactive art.

### 1.7 Comparison: Grid-on-Plane vs. Grid-on-Rails

| Feature | Flat Surface Grid | V-Groove Rails |
|---------|------------------|----------------|
| Contact reliability | Moderate — ball may sit between traces if grid pitch is too large | Excellent — gravity ensures rail contact |
| 2D position tracking | Yes — full XY from one surface | No — only 1D along the rail |
| Direction detection | Yes — quadrature in both axes | Yes — quadrature along rail axis |
| Fabrication complexity | Higher — crossing traces need isolation layers | Lower — each rail face is independent |
| Ball path freedom | Ball can go anywhere on the surface | Ball is constrained to the groove |
| Best application | Magnet Table, open surfaces, interactive surfaces | Ramps, tracks, channels, port transitions |
| Bounce risk | Moderate — mitigated by waffle geometry | None — ball seated in groove |

**They complement each other.** Rails for linear paths (ramps, channels between nodes). Grid for open surfaces (Magnet Table, audience-interactive areas, flat art surfaces).

---

## 2. Capacitive Port Detectors — A New KAM Standard

Your insight is exactly right: capacitive sensing solves two problems at once. The sensor is invisible (buried under any color of filament), and it requires zero mechanical contact between the ball and the conductive element (no wear, no cleaning, no exposed traces).

### 2.1 Why This Is Better Than IR Break-Beam at Ports

The current KAM standard for ball detection is the Adafruit ADA2167 IR break-beam sensor. It works, but:

| Issue | IR Break-Beam | Capacitive (Buried Conductive Pad) |
|-------|--------------|-----------------------------------|
| Cost per detection point | ~$3 (sensor pair) | ~$0.05 (printed pad + wire) |
| Mounting | Emitter on one side, receiver on other — alignment critical | Pad is printed into the part — zero mounting |
| Dust sensitivity | Optical path can be blocked by dust | Immune — sensor is buried under solid plastic |
| Color constraints | Black IR components visible | Sensor invisible — any filament color on surface |
| Wire count | 4 wires (VCC, GND, emitter, signal) | 1 wire (sense line to ESP32 touch GPIO) |
| Integration | Separate component bolted to ramp | Printed into the ramp/port/track — it IS the part |
| Artist friendliness | Artists must accommodate a plastic sensor module | Artists never see or think about the sensor |

The cost difference is dramatic. The IR sensors are the second most expensive per-unit component in each node (after the ESP32 itself). Replacing them with printed pads saves ~$6 per node (2 sensors × $3) and eliminates 8 wires (4 per sensor) — a meaningful simplification.

### 2.2 How It Works at a Port

Each KAM port (entry and exit) is a 3D-printed connector piece that the ball rolls through. Currently, the IR sensor mounts beside the port with the beam crossing the ball's path. With the capacitive approach, a conductive pad is embedded inside the port connector wall, one layer (0.4–0.8mm) below the surface the ball rolls past.

```
Cross-section of port connector with embedded capacitive pad:

    ┌─────────────────────────────────────┐
    │               HTPLA                 │  ← Port wall (any color)
    │   ┌───────────────────────────┐     │
    │   │   Conductive PLA pad      │     │  ← Buried 0.4–0.8mm below inner surface
    │   │   (15mm × 25mm)           │     │
    │   └──────────┬────────────────┘     │
    │              │ sense wire            │
    │              │ (routed to ESP32)     │
    ├──────────────┼──────────────────────┤
    │              │                       │
    │    ○ Ball passes through here        │  ← Port bore (~30mm diameter)
    │              │                       │
    ├──────────────┼──────────────────────┤
    │              │                       │
    │              HTPLA (bottom wall)     │
    └─────────────────────────────────────┘

    When ball passes, its steel mass changes the capacitance
    of the buried pad. ESP32 touchRead() detects the change.
```

### 2.3 ESP32 Capacitive Sensing Specs for This Application

**The ESP32 has 10 built-in capacitive touch pins:** GPIO 0, 2, 4, 12, 13, 14, 15, 27, 32, 33. Each can independently sense capacitance changes. No external IC needed.

**Detection through PLA (dielectric constant ~3.0):**

| PLA Thickness | Signal Change (27mm steel ball) | Signal-to-Noise Ratio | Verdict |
|--------------|-------------------------------|----------------------|---------|
| 0.4mm (2 layers) | 20–30% delta | 15–20:1 | Excellent — clean, easy detection |
| 0.8mm (4 layers) | 10–15% delta | 8–12:1 | Good — reliable with basic thresholding |
| 1.6mm (8 layers) | 3–7% delta | 3–5:1 | Marginal — needs filtering, larger pad |

**Recommended: 0.8mm (4 layers at 0.2mm) between pad and inner surface.** This gives 8–12:1 SNR, which is comfortable. The pad is protected by enough material to be durable, and the signal is strong enough for reliable detection without fancy filtering.

**Pad size:** 15mm × 25mm (width × length along ball travel direction). The 25mm length means the ball is "over" the pad for a meaningful duration even at high speed:

| Ball Speed | Time Over 25mm Pad | touchRead() Samples During Transit |
|-----------|--------------------|------------------------------------|
| 50 mm/s | 500ms | ~1000 samples |
| 100 mm/s | 250ms | ~500 samples |
| 200 mm/s | 125ms | ~250 samples |
| 300 mm/s | 83ms | ~166 samples |

Even at 300 mm/s, 166 samples is more than enough to confirm ball presence.

**Sampling approach:** Use `touchRead()` in a tight polling loop or `touchAttachInterrupt()` for edge-triggered detection. A simple moving average filter (5–10 samples) eliminates electrical noise while maintaining fast response.

### 2.4 Sense Wire Routing

The sense wire runs from the buried conductive pad to the ESP32. In a KAM node, this wire routes through the internal cable raceway (already part of the standard frame design).

**Wire length concern:** Runs of 200mm+ add parasitic capacitance (50–200 pF from stray coupling). This shifts the baseline touchRead() value but doesn't kill detection — the ESP32 still sees the *change* when the ball appears. Mitigation: run the sense wire alongside a ground wire (twisted pair). This shields the sense wire from environmental noise and keeps the baseline stable.

**Practical rule:** For runs under 300mm (covers any path within a 24" node), standard hookup wire works fine. For longer runs (between nodes, or to a central controller), use shielded twisted pair or add a local ESP32 near each sensor cluster.

### 2.5 Firmware

Detection is trivial. Here's the core logic:

```
Polling approach:
    threshold = calibrated_baseline × 0.85  (15% drop = ball present)
    if touchRead(ENTRY_PIN) < threshold:
        ball_detected_at_entry()

Interrupt approach (lower CPU overhead):
    touchAttachInterrupt(ENTRY_PIN, entry_callback, threshold)
    // entry_callback() fires automatically when ball appears
```

For the KAM state machine (already defined in the Elevator prototype), the capacitive sensor is a drop-in replacement for the IR sensor. Same event (`ball_enter`, `ball_exit`), same state transitions, just a different physical sensor producing the trigger.

### 2.6 Design for the KAM Standard Port Connector

The current port connector design is a 3D-printed male/female pair that the ball rolls through. To add capacitive sensing:

1. **Model the conductive pad** as a separate body in CAD, embedded in the port connector wall, 0.8mm behind the inner bore surface
2. **Model a wire channel** from the pad location to the exterior of the connector, where the sense wire exits
3. **Print on H2D** with conductive filament for the pad body and HTPLA for everything else
4. **During post-print assembly:** thread a short wire through the channel, attach to the pad with wire glue or a press-fit pin, route to the ESP32

Or, even better: the pad doesn't need a separate wire at all if the conductive filament trace runs continuously from the pad through the interior of the part to an exposed connection point at the base. The H2D prints the entire sense trace — pad + routing — in one shot. The only external wire is from the connector's base pad to the ESP32.

### 2.7 Color Freedom for Artists

This is the feature artists will love. Currently, every detection point has a visible black plastic IR sensor module. With capacitive sensing, the detection pad is invisible — buried under the surface. The surface can be:

- Any color of HTPLA (the conductive pad underneath is carbon-black, but it's hidden)
- Painted, stained, or coated after printing
- Translucent filament with internal LED illumination (the pad doesn't block light if it's small)
- Textured, patterned, or multi-color (the detection works regardless of surface treatment)

**The sensor becomes invisible infrastructure.** Artists design the visible surface however they want. The engineering is hidden.

### 2.8 Capacitive Sensing Beyond Ports: Other KAM Applications

Once capacitive pads are a standard printed-in feature, they can go everywhere:

**Junction detection:** At a Crossroads node, a capacitive pad at each exit path detects which direction the ball went. No mechanical switches, no optical sensors.

**Queue detection:** In the Screwdriver queue trough or Chain Lifter queue ramp, a series of capacitive pads reports how many balls are waiting. The dashboard sees "3 balls queued at Node 7."

**Surface detection on the Magnet Table:** Instead of the conductive grid (Section 1), use an array of buried capacitive pads. Same 2D position tracking but with zero surface wear, zero exposed traces, and total color freedom. Resolution is limited by pad size and spacing (probably 20–30mm grid, coarser than the conductive grid's 8–12mm), but adequate for the Magnet Table's needs (the magnet gantry already knows its own position — the capacitive grid just confirms the ball is following).

**Audience proximity detection:** Capacitive pads in the node's exterior walls detect when a person is standing nearby. Trigger art effects when someone approaches — the node "wakes up" as visitors arrive.

**Ball-in-slot detection for ramps and channels:** Any enclosed channel or track can have a capacitive pad in the wall. Ball passes by, pad registers it. No exposed sensor, no alignment, no wear.

### 2.9 Capacitive vs. Resistive (Direct Contact): When to Use Which

| Application | Use Capacitive | Use Resistive (Direct Contact) |
|-------------|---------------|-------------------------------|
| Port entry/exit detection | Yes — invisible, durable, color-free | Overkill — don't need contact |
| Ball position on a ramp | Yes — if only need presence, not precise position | Yes — if need fine-grained position (quadrature/analog) |
| Ball position on a surface (Magnet Table) | Yes — coarse grid, buried pads | Yes — fine grid, waffle pattern, direct contact |
| Ball speed measurement | Marginal — need close pad spacing, fast scanning | Better — precise timing from sharp contact edges |
| Tone generation from speed | No — pad spacing too coarse for high-frequency data | Yes — many closely spaced traces needed |
| Audience interaction | Yes — detect hands through wall surfaces | Not practical — people won't touch exposed traces reliably |
| Harsh/dusty environment | Yes — immune to surface contamination | Marginal — dust can insulate contact points |
| Long-term wear resistance | Excellent — no surface exposure | Moderate — traces wear from ball contact |

**General rule:** Capacitive for detection (is the ball here? yes/no). Resistive for measurement (where exactly is the ball? how fast? what direction?).

---

## 3. Combined Architecture Recommendation

For a complete KAM node, use **all three detection methods** at different points in the ball's path:

```
Ball journey through a node:

1. ENTRY PORT
   └→ Capacitive pad (buried, invisible)
      "Ball has entered the node"
      → Trigger: state machine → ACTIVE

2. RAMP / TRACK (linear path)
   └→ V-groove with flush conductive bands (direct contact)
      "Ball is at position X, moving at velocity Y, direction Z"
      → Trigger: LED light trail, speed-dependent effects

3. ART SURFACE (open area, Magnet Table)
   └→ Conductive waffle grid (direct contact) OR buried capacitive grid (contactless)
      "Ball is at grid position (row, col)"
      → Trigger: artistic effects, position logging

4. EXIT PORT
   └→ Capacitive pad (buried, invisible)
      "Ball has left the node"
      → Trigger: state machine → IDLE, MQTT ball_exit event
```

**GPIO budget for this setup (on one ESP32):**

| Function | Pin Type | GPIO Pins | Count |
|----------|----------|-----------|-------|
| Entry port capacitive pad | Touch | GPIO 4 | 1 |
| Exit port capacitive pad | Touch | GPIO 32 | 1 |
| Ramp quadrature channel A | Digital input | GPIO 16 | 1 |
| Ramp quadrature channel B | Digital input | GPIO 17 | 1 |
| Ramp bus scan lines (4-line Charlieplexed) | Digital I/O | GPIO 18, 19, 21, 22 | 4 |
| NeoPixel LED strip data | Digital out | GPIO 25 | 1 |
| Speaker/DAC output | Analog out | GPIO 26 | 1 |
| Motor control (if applicable) | PWM + digital | GPIO 27, 14, 12 | 3 |
| **Total** | | | **13 of 34 available** |

Plenty of room left for additional sensors, Wi-Fi (built-in), and future expansion.

---

## 4. Procurement Addition

For capacitive port detector prototyping, no new parts needed beyond what's already in KAM stock:

| Item | Status | Notes |
|------|--------|-------|
| ESP32 with touch-capable pins | On hand (KAM stock) | All ESP32-WROOM-32 boards have 10 touch pins |
| Conductive PLA filament | On hand (ProtoPasta) | For printing the buried pads |
| HTPLA filament | Needed (see main feasibility BOM) | The surface/structural material |
| Hookup wire (22AWG) | On hand (KAM stock) | For sense wire runs |
| M3 hardware (for screw terminal prototyping) | On hand (KAM stock) | For attaching wires to pads during testing |

**New cost to prototype capacitive port detectors: $0.** Everything is already in inventory.

---

## 5. Suggested Prototype Addition

### Prototype #5: Capacitive Port Detector

**Purpose:** Prove that a buried conductive PLA pad reliably detects a passing steel ball through 0.8mm of HTPLA.

**Design:** Print a short tube segment (~50mm long, 30mm bore — mimicking a port connector) on the H2D. Embed a 15mm × 25mm conductive PLA pad in the wall, 0.8mm behind the inner bore surface. Route a conductive PLA trace from the pad to an exposed connection point at the tube's exterior. Connect a wire from the external pad to an ESP32 touch GPIO.

**Test:** Roll the ball through the tube. Read touchRead() values on the Serial Monitor. Compare resting baseline to ball-present value. Compute SNR. Test at different speeds (hand-roll gently vs. gravity drop).

**Success criteria:** Clean detection (>8:1 SNR) at all reasonable rolling speeds. No false positives from nearby hand proximity, vibration, or electrical noise.

**Print time:** ~20 minutes.
**Materials cost:** $0 (all on hand).

If this works — and the physics strongly suggest it will — capacitive port detection becomes a candidate for the KAM standard. Every future port connector rolls off the H2D with a built-in sensor. No separate components, no mounting, no alignment.

---

*End of addendum #2.*
