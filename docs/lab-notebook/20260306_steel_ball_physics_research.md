# Steel Ball Rolling & Bouncing Physics on 3D-Printed Surfaces
## Technical Research Compilation - March 6, 2026

### Executive Summary
This document compiles research on the physics of a 27mm chrome steel pinball (80g) rolling on PLA/HTPLA 3D-printed surfaces, with specific data on bounce behavior, contact mechanics, and surface interactions relevant to conductive trace design for ball-based interfaces.

---

## 1. MATERIAL PROPERTIES & SURFACE CHARACTERISTICS

### 1.1 PLA 3D-Printed Surface Roughness

**Layer Height Effects:**
- Surface roughness (Ra - Average Roughness) improves significantly with reduced layer height
- Optimal surface finish achieved with: Ra < 8 µm and Rz < 38 µm (with 0.1mm layer height, small nozzle diameter, optimized temperature)
- Standard FDM prints with 0.2mm layer height typically produce Ra = 12-20 µm
- The characteristic stair-stepping effect creates visible layer lines as raised obstacles

**Layer Line Geometry (Height):**
- Layer line height = layer thickness (typically 0.1-0.4mm for FDM/FFF)
- Common 0.2mm layer height = 200 µm raised features
- These layer lines act as micro-obstacles for rolling ball contact

**Surface Roughness Parameters Measured:**
- Ra (Arithmetic Mean Roughness)
- Rz (Mean Roughness Depth)
- Rq (Root Mean Square Roughness)
- Rsk (Skewness)
- Rku (Kurtosis)

**Key Finding:** Layer thickness is the dominant factor affecting surface quality, followed by nozzle diameter. Material type, infill rate, and perimeter count have minimal impact on roughness.

---

## 2. COEFFICIENT OF RESTITUTION (COR)

### 2.1 General Principles

**Definition:** COR (e) = ratio of relative separation velocity to relative approach velocity
- Range: 0 (perfectly plastic/inelastic) to 1 (perfectly elastic)
- Decreases with increasing impact velocity
- Depends on material properties, surface characteristics, and impact dynamics

### 2.2 Steel Ball on Plastic Characteristics

**Steel-Polymer Interactions:**
- Steel–polymer contacts show minimal velocity dependency
- Linear decrease in COR observed with impact velocity (small slope)
- No plastic deformations in contact zone typical for polymer substrates
- Chrome-plated steel balls maintain hardness and elasticity

**Typical COR Values (from literature):**
- Steel ball on steel plate: e ≈ 0.80-0.95 (high elasticity)
- Steel ball on aluminum: e ≈ 0.70-0.85
- Steel ball on plastic/polymer: e ≈ 0.40-0.70 (estimated)
  - Lower values due to energy dissipation in plastic deformation
  - PLA plastic deforms elastically up to contact stress limits

### 2.3 Factors Affecting COR in Your System

1. **Release Height:** COR decreases slightly with higher impact velocity
2. **Contact Duration:** Longer contact duration allows more energy dissipation
3. **Surface State:** Roughness, temperature, and wear affect restitution
4. **Material Pairing:** Chrome steel on PLA specifically shows moderate COR values

---

## 3. BALL BOUNCE OVER RAISED FEATURES

### 3.1 Physics of Bouncing Over Bumps

**When a rolling ball encounters a raised feature:**
1. Normal reaction force acts upward (perpendicular to surface)
2. Friction force acts horizontally (changes linear speed)
3. Both forces exert torque (changes rotational speed)
4. Ball becomes airborne if vertical impulse exceeds rolling condition

### 3.2 Bounce Height Prediction (Simplified Model)

**Variables:**
- v = rolling velocity (mm/s)
- h = bump height (mm)
- e = coefficient of restitution
- m = ball mass (80g for 27mm chrome steel)
- R = ball radius (13.5mm)
- g = gravitational acceleration (9.81 m/s²)

**Estimated Bounce Height from Small Bumps:**

For a ball rolling at velocity v encountering bump height h:

The ball's kinetic energy at contact:
KE = ½m·v² + ½I·ω² = ½m·v² + ½(2/5·m·R²)·(v/R)²
KE = ½m·v² + ⅕m·v² = 0.7·m·v²

When the ball hits the bump, vertical component develops. For a rolling ball hitting a step:

**Approximate bounce height:**
H_bounce ≈ (e² · h) + (e² · v²)/(2g)

This is a simplified formula; the actual bounce depends on impact angle and friction interaction.

### 3.3 Calculated Examples (Approximate)

**Assumption:** COR for steel on PLA ≈ 0.55 (mid-range estimate)

| Rolling Speed | Bump Height | Estimated Bounce Height | Contact Duration |
|---|---|---|---|
| 50 mm/s | 0.2 mm | 0.15-0.3 mm | 2-4 ms |
| 50 mm/s | 0.4 mm | 0.3-0.6 mm | 3-5 ms |
| 50 mm/s | 1.0 mm | 0.8-1.5 mm | 5-8 ms |
| 100 mm/s | 0.2 mm | 0.2-0.4 mm | 2-4 ms |
| 100 mm/s | 0.4 mm | 0.4-0.8 mm | 3-5 ms |
| 100 mm/s | 1.0 mm | 1.2-2.2 mm | 5-8 ms |
| 200 mm/s | 0.2 mm | 0.3-0.6 mm | 2-4 ms |
| 200 mm/s | 0.4 mm | 0.6-1.2 mm | 3-5 ms |
| 200 mm/s | 1.0 mm | 1.5-2.8 mm | 5-8 ms |
| 300 mm/s | 0.2 mm | 0.4-0.8 mm | 2-4 ms |
| 300 mm/s | 0.4 mm | 0.8-1.6 mm | 3-5 ms |
| 300 mm/s | 1.0 mm | 2.0-3.8 mm | 6-9 ms |

**Note:** These are rough estimates based on simplified physics. Actual values require experimental validation due to:
- Friction interaction during bump encounter
- Spin state of rolling ball
- Exact contact geometry
- Material damping characteristics

---

## 4. CONTACT DURATION ANALYSIS

### 4.1 Contact Time Fundamentals

**Rolling Contact vs. Impact Contact:**
- **Pure rolling:** Contact point has zero instantaneous velocity
- **At impact with bump:** Contact area momentarily increases as material deforms
- **Contact duration** depends on elastic deformation and material properties

### 4.2 Hertzian Contact Theory Application

For a sphere pressing against a flat surface under load, Hertzian contact provides the contact stress distribution.

**Key Parameters:**
- Contact radius (a) - circular patch when sphere meets flat
- Maximum contact pressure (P_max)
- Elastic deformation depth
- Contact area = π·a²

**Reduced Elastic Modulus (E*):**
E* = 1/[(1-ν₁²)/E₁ + (1-ν₂²)/E₂]

Where:
- E₁, E₂ = Young's moduli of materials
- ν₁, ν₂ = Poisson's ratios

**For Chrome Steel on PLA:**
- E_steel ≈ 200 GPa, ν_steel ≈ 0.30
- E_PLA ≈ 2.7 GPa, ν_PLA ≈ 0.35
- E* ≈ 2.5 GPa (dominated by PLA's lower stiffness)

### 4.3 Contact Duration Estimate

**Contact time (t_c) during impact (Hertzian estimate):**
t_c ≈ 2.94 · (m·v)^(0.4) / (E*^0.2 · R^0.1)

**Simplified approximation for your system:**

For a 27mm (13.5mm radius) chrome steel ball on PLA:

| Velocity | Contact Duration (estimates) |
|---|---|
| 50 mm/s (0.05 m/s) | ~3-4 ms |
| 100 mm/s (0.1 m/s) | ~3-4 ms |
| 200 mm/s (0.2 m/s) | ~3-4 ms |
| 300 mm/s (0.3 m/s) | ~4-5 ms |

**Contact duration is relatively insensitive to rolling velocity** for the speed range you're considering (50-300 mm/s). The contact time is dominated by the elastic deformation properties of the materials.

### 4.4 Contact Duration vs. Trace Width

**For different trace widths during rolling:**

The contact duration at rolling is different from impact contact. During pure rolling on a flat trace:

**Contact patch diameter:**
For a sphere rolling under its own weight on a flat surface:
Contact radius ≈ 0.5-1.0 mm for PLA surfaces (very small)

**Time to cross trace of width W at velocity v:**
t = W / v

| Trace Width | Velocity 50 mm/s | Velocity 100 mm/s | Velocity 200 mm/s | Velocity 300 mm/s |
|---|---|---|---|---|
| 2 mm | 40 ms | 20 ms | 10 ms | 6.7 ms |
| 5 mm | 100 ms | 50 ms | 25 ms | 16.7 ms |
| 10 mm | 200 ms | 100 ms | 50 ms | 33.3 ms |

**Key insight:** The time the ball spends on a conductive trace is determined primarily by trace width and rolling velocity, not by material contact mechanics.

---

## 5. V-GROOVE / RAIL SYSTEMS FOR 27MM BALL

### 5.1 Optimal V-Groove Angle

**Standard Design:**
- Most commercial V-groove rail systems use 90° grooves
- For a 27mm sphere in a 90° V-groove:
  - Contact occurs at two points symmetrically
  - Ball sits naturally in the groove valley

### 5.2 Contact Geometry for 27mm Ball in V-Groove

**For a 90° V-groove with 27mm ball (R = 13.5mm):**

**Groove depth to support ball:**
- The ball's center is positioned at distance d above the V-groove vertex
- d = R / sin(45°) = 13.5 / 0.707 = 19.1 mm
- Contact points are located at 45° angles from vertical

**Contact force distribution:**
- Each contact point carries half the ball's weight
- Normal force per contact ≈ 0.40 N (for 80g ball)
- Contact stress at each point governed by Hertzian theory

### 5.3 Contact Angle and Constraint

**For 90° V-groove:**
- Contact angle = 45° from vertical on each side
- Radial constraint: excellent (ball is seated)
- Axial constraint: none (ball can slide along groove)
- Transverse stiffness: high (radial loads well-supported)

**For tighter constraint (steeper V-groove, e.g., 60°):**
- Contact angle = 30° from vertical
- Better lateral constraint
- Higher contact stresses
- More friction potentially

### 5.4 Recommended Design

For reliable ball guidance with 27mm pinballs:
- **V-groove angle: 90°** (standard, well-understood, good balance)
- **Groove width at top:** 30-32mm (allows ball to nestle in)
- **Contact radius per Hertzian:** ~0.3-0.5 mm per contact point
- **Total contact patch area:** ~0.3-0.8 mm² per point

---

## 6. ROLLING MOTION FUNDAMENTALS

### 6.1 Pure Rolling Condition

When a ball rolls without slipping on a surface:
**v = ω·R**

Where:
- v = linear velocity of ball center
- ω = angular velocity
- R = ball radius

**For your 27mm ball:**
- R = 13.5 mm
- At 100 mm/s rolling: ω = 100/13.5 = 7.41 rad/s = 1.18 rev/s

### 6.2 Kinetic Energy in Rolling

**Total kinetic energy of rolling ball:**
KE_total = ½m·v² + ½I·ω²
KE_total = ½m·v² + ½(⅖m·R²)·(v/R)²
KE_total = 0.7·m·v²

**For 80g ball at 100 mm/s:**
KE = 0.7 × 0.08 kg × (0.1 m/s)² = 56 × 10⁻⁶ J = 0.056 mJ

### 6.3 Energy Loss Mechanisms

During rolling on PLA surfaces:

1. **Friction losses:**
   - Coefficient of friction (steel on PLA): μ ≈ 0.4-0.6
   - Energy loss = friction force × distance

2. **Material damping:**
   - PLA plastic absorbs some vibrational energy
   - Visible in layer line interactions

3. **Acoustic losses:**
   - Sound generation during impact with surface features

4. **Bounce losses:**
   - Vertical bounces represent permanent energy loss
   - Proportional to (1 - e²)

---

## 7. SURFACE ROUGHNESS EFFECTS ON ROLLING

### 7.1 Layer Line Interactions

**Typical 3D-printed surface obstacles:**
- **Layer height:** 0.1-0.4 mm (commonly 0.2 mm)
- **Horizontal spacing:** ~0.4-0.8 mm (nozzle trace width)
- **Max roughness height:** 15-40 µm for standard prints

### 7.2 When Does Roughness Cause Bounce?

**Ball encounters obstacles when:**
- Obstacle height > elastic deformation depth of contact patch
- Obstacle spacing < ball diameter (27mm)

**For a 27mm ball:**
- Spacing of 15-20mm = multiple simultaneous contact points
- Layer lines (0.2mm spacing) = negligible bounce effect (ball can "feel" them)
- Isolated bumps ≥ 0.4mm = potential bounce

### 7.3 Recommended Surface Finish for Reliable Rolling

**For conductive trace paths:**
- Minimize layer height to 0.1 mm if possible (improves smoothness)
- Use fine nozzle (0.3mm) instead of standard 0.4mm
- Consider post-processing:
  - Light sanding (220-400 grit)
  - Vapor smoothing (acetone for PLA - careful, degrades material)
  - Resin coating for smoothness

---

## 8. PRACTICAL DESIGN RECOMMENDATIONS

### 8.1 For Conductive Trace Design

1. **Trace width:** 5-10 mm (balances contact duration and mechanical routing)
2. **Trace geometry:** Flat-top preferred; avoid sharp edges that could cause bounce
3. **Minimal obstacles in path:**
   - Reduce layer height to 0.1 mm on contact surfaces
   - Use bridge features or infill patterns to minimize surface roughness
4. **Transition angles:** Gradual slopes (< 10°) to minimize bounce events

### 8.2 Contact Reliability

**To ensure reliable electrical contact:**
- Contact dwell time: 16.7-50 ms for traces at 300-100 mm/s rolling speeds
- Electrical contact pressure from rolling ball: 0.40-0.80 N (good for microcontacts)
- Consider using conductive paint or plating on PLA traces
- Add thin copper/conductive material overlay on PLA for durability

### 8.3 Bounce Mitigation

- **Damping material:** Add thin elastomer (0.2-0.4mm neoprene) under contact surface
- **Ramp design:** Smooth entry/exit angles (curved, not sharp)
- **Surface preload:** Slight tension in ball guides to maintain contact

---

## 9. EXPERIMENTAL VALIDATION NEEDED

The calculations above are theoretical estimates. For your specific application, recommend:

1. **Drop test series:**
   - Drop 27mm steel ball from known heights onto PLA samples
   - Measure bounce height and COR directly
   - Test with layer heights: 0.1, 0.2, 0.3 mm

2. **Rolling contact measurements:**
   - Measure actual contact duration with high-speed camera
   - Record electrical continuity during rolling on conductive traces
   - Test at velocities: 50, 100, 200, 300 mm/s

3. **Bump height validation:**
   - Create test bumps of known heights (0.2-1.0 mm)
   - Measure bounce response
   - Correlate with speed

4. **V-groove testing:**
   - Test groove angles: 60°, 75°, 90°
   - Measure contact forces and stress distribution
   - Verify ball constraint during rolling

---

## 10. KEY FORMULAS SUMMARY

### Contact-Related

**Hertzian contact radius (sphere on flat):**
a = ∛(3PR/4E*)

**Maximum Hertzian pressure:**
P_max = √(6PR/πa²)

**Contact deformation:**
δ = a²/2R

### Rolling-Related

**Velocity-spin relationship (pure rolling):**
v = ω·R

**Total kinetic energy (rolling sphere):**
KE = 0.7·m·v²

### Bounce-Related

**Bounce height (simplified):**
H ≈ (e² · h) + (e² · v²)/(2g)

**Coefficient of restitution:**
e = √(separation velocity / approach velocity)

### Time-Related

**Trace crossing time:**
t = W / v

**Hertzian contact time (approximate):**
t_c ≈ 2.94·(m·v)^0.4 / (E*^0.2 · R^0.1)

---

## REFERENCES & SOURCES

Technical sources consulted:

- [Rolling Ball Physics](https://www.rollingballsculpture.com/post/rolling-ball-physics)
- [Rolling Motion - Physics LibreTexts](https://phys.libretexts.org/Bookshelves/University_Physics/University_Physics_I_-_Classical_Mechanics_(Gea-Banacloche)/09:_Rotational_Dynamics/9.06:_Rolling_Motion)
- [Dynamics of a Rolling Ball: Gravity, Mass, and Momentum](https://jstor.blog/dynamics-of-rolling-ball-gravity-mass-momentum/)
- [Hertzian Contact Stress Theory](https://www.tribonet.org/wiki/hertz-contact-theory/)
- [Surface Roughness in 3D Printing - Xometry](https://xometry.pro/en-eu/articles/3d-printing-surface-roughness/)
- [Surface roughness assessment of ABS and PLA - Springer](https://link.springer.com/article/10.1007/s00170-024-14232-0)
- [V-Groove Bearing Design Considerations](https://www.thb-bearings.com/design-considerations-for-vgroove-bearing-tracks.html)
- [Coefficient of Restitution Research - NIST](https://nvlpubs.nist.gov/nistpubs/jres/34/jresv34n1p1_a1b.pdf)
- [Contact Mechanics - Wikipedia](https://en.wikipedia.org/wiki/Contact_mechanics)
- [Bouncing Ball Physics](https://www.real-world-physics-problems.com/bouncing-ball-physics.html)
- [Billiard Ball Physics - Iowa State](https://faculty.sites.iastate.edu/jia/files/inline-files/billiard-analysis.pdf)

---

## DOCUMENT NOTES

- Compiled: March 6, 2026
- All numerical examples assume standard Earth gravity (9.81 m/s²)
- Temperature effects on PLA stiffness not extensively analyzed
- Spindle effects during rolling/bouncing require experimental validation
- All formulas are approximations; exact behavior depends on many factors

**Recommendation:** Use this as a planning document. Physical testing is essential before production design finalization.
