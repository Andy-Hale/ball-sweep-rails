# Track Health Monitoring — FDC/SPC Concept (Future Consideration)

**Date:** 2026-08-09
**Origin:** Andy, immediately after the 40-roll A/B session localized a stringer via `longestAt`
**Status:** Parked by design — "we don't need to complicate the software at this point." Noted for when the dashboard MVP exists or ≥2 production tracks are in service.

---

## The Idea

Every ball transit is a free metrology run. Treat per-roll summaries (closed%, dropouts, longest, `longestAt`, avgClosed, minADC) as **trace data**, the way a fab treats tool sensor traces — SPC limits on the metrics, spatial clustering rules on the positions, and a warning to the system manager when a track starts reporting bumps of a certain magnitude in the same location. Semiconductor-style FDC (fault detection & classification) running continuously on kinetic art, for zero added hardware.

## The Mapping (fab → mesh)

| Fab concept | KAM equivalent | Status |
|-------------|---------------|--------|
| Tool sensor trace | v2.1 per-roll summary line | **Exists today** |
| Golden run / baseline fingerprint | Track acceptance test at commissioning (v2.1 + ball) | **Exists today** |
| SPC control limits | Per-track limits on closed%, dropouts/roll, avgClosed | Trivial in Node-RED later |
| Spatial defect clustering | N gaps ≥ threshold within ±5% position window across M rolls → flag | The stringer demo, automated |
| Run-to-run drift monitoring | avgClosed / end-to-end R trend = wear gauge | Run-in curve already captured |
| Alarm to MES | MQTT `mesh/nodes/{node-id}/health` → dashboard yellow/red | Namespace already reserved |

## Fault Classification Taxonomy (signatures already catalogued from real data)

- **Contamination/debris:** long gaps, `longestAt` pinned at one position, appears suddenly → "inspect location X" (the stringer, 2026-08-09)
- **Geometry defect:** pinned position present from acceptance test onward (the pad holes)
- **Wear/aging:** avgClosed drifting up over weeks; no positional signature (inverse of the run-in curve)
- **Surface contamination (distributed):** dropout count rising across all positions; IPA-wipe maintenance flag
- **Operator/upstream:** anomalies clustered in first ~15% of transit → upstream handoff problem, not this track

## Why It's Nearly Free When We Want It

The ESP32 already computes every metric in v2.1; production firmware already plans MQTT publishing; the dashboard already plans per-node health states. The delta is ~30 lines of firmware (publish the summary struct instead of printing it) and a Node-RED flow with limit rules. No new sensors, no new wiring — the track *is* the sensor.

## Deliberately Out of Scope Until Revisited

Real-time in-firmware SPC, adaptive limits, multi-ball disambiguation, fleet-wide analytics. Trigger points to revisit: dashboard MVP goes live, or first artist-built track enters service.
