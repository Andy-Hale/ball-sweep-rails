# Rail Games — Research Survey & Five Concepts

**Date:** 2026-08-15
**Platform:** The bench rig as of v5 — tilt-controlled steel ball on conductive rails, ±1mm analog position at 500Hz, 43-LED WS2815 rainbow, passive buzzer, ESP32 with WiFi. Everything below runs on this hardware unless noted.
**Origin:** Andy's insight after v5: the sensing rig is a game controller. His proposed game (chase the lit zone, dwell to score, 60s clock) turns out to have a direct 1983 arcade ancestor — which is a good omen.

---

## 1. The Research Landscape

Position-of-a-rolling-object games cluster into five families, all well-documented:

**Tilt-ball target games (electromechanical).** Taito's *Ice Cold Beer* (1983) is the canonical ancestor: two joysticks tilt a metal bar carrying a real ball up a playfield to deposit it in the currently-lit hole while avoiding unlit ones; its family-friendly retheme *Zeke's Peak* (1984) swapped beer bubbles for mountain climbing. Same DNA as Andy's proposal, four decades early — and it remains beloved enough that dedicated home cabinets and remakes exist today. ([Wikipedia](https://en.wikipedia.org/wiki/Ice_Cold_Beer), [Arcade Shenanigans](http://arcadeshenanigans.com/blog/2019/about-ice-cold-beer))

**1D LED-strip video games.** Robin Baumgarten's award-winning *Line Wobbler* (spring-doorstop joystick, LED strip dungeon) spawned the open-source *TWANG* and its ESP32 port *TWANG32* — a full 1D dungeon crawler with enemies, lava, conveyors, and boss fights on a single strip, plus WiFi stats. Proven genre, existing ESP32 code to borrow patterns from. ([Line Wobbler](https://robinb.itch.io/line-wobbler), [TWANG32 GitHub](https://github.com/bdring/TWANG32), [Hackaday](https://hackaday.com/2018/01/24/diy-dungeon-crawler-game-plays-on-single-led-strip/))

**1D Pong.** A staple maker build: light-ball volleys along a strip, players return it from end zones with button presses, speed climbing every volley, deeper-in-the-zone returns = faster ball. Directly adaptable with the physical ball as the paddle. ([Instructables](https://www.instructables.com/DIY-Arduino-1D-Pong-Game-With-WS2812-Led-Strip/), [Hackaday.io](https://hackaday.io/project/177028-diy-arduino-1d-pong-game-with-ws2812-led-strip))

**Timing/stop-the-light games.** Arcade *Cyclone* (and DIY clones): a chasing light, one button, stop it on the jackpot — pure timing skill, endlessly replayable. ([PrimeTime Amusements](https://primetimeamusements.com/product/cyclone-2/), [Instructables clone](https://www.instructables.com/Cyclone-LED-Arcade-Game/))

**Ball-and-beam.** The classic control-engineering lab rig — tilt a beam to drive a ball to a commanded position — including published research on *human* ball-and-beam control modeled as a PD controller with reaction delay. Andy's game is literally human-in-the-loop ball-and-beam with a scoreboard; the control-theory framing suggests difficulty knobs (target tolerance, settling-time requirements) with academic grounding. ([PMC study](https://pmc.ncbi.nlm.nih.gov/articles/PMC7062859/), [Hackster PID build](https://www.hackster.io/nihalsuri/self-balancing-ball-and-beam-using-pid-control-2bfb86))

---

## 2. Five Concepts That Fit This Rig

### Game 1 — LUMEN CHASE (Andy's game; build first)

**Lineage:** Ice Cold Beer / Zeke's Peak, flattened to 1D and made of light.
**Play:** A glowing zone (3–5 LEDs) appears; tilt the ball into it; dwell 1s to score — the zone's LEDs fill like a progress bar during the dwell, then fanfare, then the zone jumps elsewhere. 60-second clock, high score persists.
**Design details:** score = zones captured + speed bonus (transit time under N seconds); zones shrink from 5 → 3 → 1 LEDs as the score climbs (the Ice Cold Beer difficulty ramp); near-miss wobble feedback (zone flickers when the ball overshoots through it); theremin pitch stays live as the "controller feel."
**Hardware needed:** none. **Extra:** high score in ESP32 NVS flash (survives power-off); two-player alternating mode is free.

### Game 2 — TILT DUNGEON

**Lineage:** Line Wobbler / TWANG — *inverted*: their avatar is virtual and the joystick is physical; here the avatar IS the physical ball, and inertia is the game feel.
**Play:** The strip is a dungeon. Red enemy dots march toward the ball — dodge them or kill them with an "attack" (a quick wiggle of the track, detectable as a fast position oscillation, mirroring TWANG's wobble attack). Flickering orange lava zones must be crossed fast; green checkpoints save progress; reach the violet exit to clear the level.
**Design details:** TWANG32's level structures port almost directly; death = respawn at DI end with a sad glissando. The physical ball's momentum makes enemies genuinely scary in a way a virtual avatar can't.
**Hardware needed:** none.

### Game 3 — RAIL PONG (gravity paddle)

**Lineage:** 1D Pong, with the button replaced by physics.
**Play:** A light-ball serves from the far end and accelerates toward Data-In; the player's *physical ball* is the paddle — it must be inside the return zone at the moment of arrival. Deeper/later returns send the light-ball back faster (the classic risk/reward). Miss = point against; first to 5.
**Design details:** solo mode = wall on the far end, survival rally count; two-player = two rigs linked by ESP-NOW (each defends their own strip, light-ball teleports between rigs — a mesh of games, fitting the project).
**Track option:** a shallow **U-curve** gives gravity auto-return — the ball settles to center between volleys, becoming a self-centering paddle with spring feel. First genuinely curved-track application.
**Hardware needed:** none for solo; second rig for head-to-head.

### Game 4 — SUMMIT PUTT

**Lineage:** golf putting + Zeke's Peak's mountain theme + the ball-and-beam control lab.
**Play:** A 9-hole precision course. Each "hole": a pin LED with a tolerance window; get the ball to stop inside it — but the scoring counts **settling quality**: strokes = number of times the ball enters and leaves the window before settling, plus a bonus for short settling time. Overshoot past the pin by >N LEDs = penalty ("in the rough," zone glows amber). Holes get tighter; the final hole is 1 LED wide with a 2-second hold.
**Design details:** this is the human ball-and-beam experiment from the literature, gamified — it directly showcases the rig's ±1mm sensing, and it's the game skilled players will grind. "Wind" variant: the pin drifts slowly, forcing continuous correction.
**Hardware needed:** none. **Track option:** a gentle valley curve = a green with break.

### Game 5 — BEAT RAIL

**Lineage:** Cyclone's stop-the-light timing + rhythm games.
**Play (mode A, Cyclone):** a bright chase light sweeps the strip in a loop, speeding up; a jackpot zone glows gold; "stop" the light by having the ball intercept its position at the exact moment it passes — timing a moving target with a massy ball is a wicked, learnable skill.
**Play (mode B, rhythm):** target zones pulse on a beat the buzzer plays; arriving on-beat scores Perfect/Good/Miss with a combo multiplier — the track becomes a rhythm instrument, and the theremin doubles as the melody line.
**Hardware needed:** mode A none; mode B benefits from real audio — a DFPlayer Mini or I2S amp + small speaker (~$5–8, and the component kit's ICs may already cover the amp) upgrades the buzzer to actual music. This is also the audio path the KAM tone-ramp nodes eventually want anyway.

---

## 3. Shared Game Infrastructure (build once, all five inherit)

- **Game framework in firmware:** state machine (ATTRACT → PLAY → SCORE), the v5 sensing/glow core as the engine, per-game logic as modes selected by... the ball itself (hold it at a menu zone to pick — no buttons needed).
- **Attract mode:** rainbow idle animation + last high score displayed as a lit bar length. Doubles as the Past Lives table-demo magnet.
- **High scores:** NVS flash locally; **WiFi leaderboard via MQTT** to `mesh/nodes/{node-id}/score` — the master doc's dashboard already specs a "Hall of Fame," so game scores become the first real payload of the mesh telemetry standard.
- **Curved tracks as design material:** U-curve = self-centering (Pong paddle spring, King-of-the-Hill variants); valley = putting break; future loop = Cyclone mode played on an actual circle. Curvature changes the physics difficulty without touching code.
- **The tilt handle:** worth printing a proper handle/cradle for the rig soon — 60 seconds of gameplay is a workout on bare rails, and repeatable ergonomics matter once high scores are contested.

## 4. Recommended Order

1. **Lumen Chase** — it's Andy's design, the smallest delta from v5 (one state machine + NVS), and the strongest quick demo.
2. **Summit Putt** — same primitives, deeper skill ceiling.
3. **Beat Rail mode A** — trivial after Chase (moving target instead of static).
4. **Tilt Dungeon** — richest build; borrow TWANG32 structures.
5. **Rail Pong head-to-head** — when a second rig exists; first ESP-NOW link.
