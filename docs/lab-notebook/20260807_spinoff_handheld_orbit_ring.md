# Spin-Off Concept — Handheld Orbit Ring

**Status:** Parked idea, captured 2026-08-07. Develop after #1/#1A validate contact and flush-band architecture.
**Origin:** Andy, mid-CAD on the #1 rig.
**One-liner:** A lollipop-shaped handheld — hollow torus track on a handle, pinball inside. Gyrate the handle like working a ring on a stick and the ball orbits the tube; light and sound chase the ball at whatever speed your wrist creates.

---

## Why the Physics Is On Our Side

Ring and handle are one rigid body; only the ball moves. **No slip rings, no moving wires** — all electronics live in the handle.

**Centripetal preload is the killer feature.** An orbiting ball presses against the tube's outer wall at mv²/r. On a ~100mm-radius ring at 2 orbits/sec: v ≈ 1.26 m/s → ~1.6g → ~1.3N of contact force against the rails, versus 0.8N from gravity at rest. Contact quality *improves* the faster you spin — the sensing is most reliable exactly when the toy is being played hardest. The reward loop writes itself: spin faster → brighter/faster light chase, rising pitch (the #4 tone-ramp concept, transplanted).

## Sensing on a Closed Loop — Key Design Note

The analog voltage-divider trick needs endpoints; a closed ring has none. Options:

| Version | Scheme | Gives | Wires |
|---------|--------|-------|-------|
| v1 (kid-simple) | Alternating 2-wire bands across the outer running zone | Crossing rate = speed (direction irrelevant to the effect) | 2 |
| v2 | Paired bands (A/B pairs + common ring) | Speed + direction | 3 |
| Alt | Ring split into 2–4 resistive arcs, terminals at joints | Coarse absolute position per arc | 4–8 |

Recommend v1 first. Bands should be **flush** (per #1A architecture) — no bumps under a fast orbiting ball.

## Build Sketch

- Torus printed in equatorial halves on the H2D (conductive bands + HTPLA in one job), snap/screw joined with the ball captive inside. Handle solid, houses electronics.
- ESP32-C3 mini (~$3) or similar; Li-ion + USB-C or 3×AAA; NeoPixel strip along the torus face — or fluorescent HTPLA shell with UV LEDs inside so the *material* glows where the ball is (ties to the blacklight module aesthetic); piezo for pitch. BOM target <$15.
- Idle behavior: ball rests at the bottom band by gravity → "asleep"; first orbit wakes it.

## Safety (kids iteration)

An 80g steel ball orbiting at speed is a wrist-rocket in a tube. For a kit version: smaller ball (e.g., 19mm ≈ 28g), fully enclosed torus (ball cannot exit), thicker wall, rounded handle, swing-radius note in instructions.

## Commercial / Community Path

1. **MakerWorld release** — free model, BOM links to ProtoPasta conductive filament. Andy is a professed ProtoPasta fanboy; they actively spotlight community projects — cross-promo is realistic. The model *sells filament by existing*.
2. Iterate ergonomics, battery life, band pitch, sound design from community feedback.
3. **Stretch: CrunchLabs (Mark Rober) build-box pitch.** The educational payload is real and layered: centripetal force you can feel, the ball-as-switch circuit concept, frequency-to-pitch mapping — and the fact that spinning harder *improves* the signal IS the physics lesson. Rober kits favor exactly this "toy first, lesson smuggled inside" structure.

## Dependencies

#1 (contact go/no-go) → #1A (flush bands) → tone-ramp firmware (#4, reusable) → Orbit Ring v1.

## KAM Tie-In

None required — fully standalone. But a wall-mounted, motorized "orbit ring" node (ball driven around a vertical ring by a paddle wheel, same sensing) would be a striking KAM archetype if the handheld proves the ring track. Parked with the rest.
