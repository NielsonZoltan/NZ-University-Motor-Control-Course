---
tags: [concept, sensing]
status: seed
---
# Inline Shunt Current Sensing

## The idea
A shunt resistor **in the phase wire** itself (between the leg's midpoint and the motor), instead of in the leg's low
side.

| | [[Low-Side Shunt Current Sensing\|Low-side shunt]] | Inline shunt |
|---|---|---|
| Sees current | Only while the low-side switch is on | **All the time** |
| Sampling window | Must fit inside the low-side on-time | Any time (still avoid switching edges) |
| Shunt reference | Ground | The switch node, swinging 0 ↔ Vbus |
| Sensor | Plain op-amp | Isolated amp or modulator, with a floating supply per phase |

## Why it matters
Removes the short-window problem at high duty, so no [[Two-Shunt Current Reconstruction|reconstruction]] tricks are
needed, at the cost of three isolated sensors and three floating supplies.

## In our designs
F28386D board power stage: inline shunts, each read by an AMC0106M05 [[Sigma-Delta Modulators|ΔΣ modulator]] and an
AMC0x02R [[Isolated Amplifiers|isolated amp]] in parallel. Each phase is its own hot domain (HOT_A/B/C), powered from
that phase's [[Bootstrap Supply|bootstrap]]. Shunt sizing for the 270 V stage: ~6 mΩ gives ±50 mV at ~8 A peak.

## Check yourself
- Why does an inline shunt's sensor need an isolated (or high common-mode) input even on a 24 V bus?
- With a 6 mΩ shunt, what's the input at 0.5 A? Is that usable on a ±50 mV, 16-bit ΔΣ?

## My notes


## Sources
- *TMS320F28386D Motor Control Board* design doc §12.0–12.1, §10B O-05 sizing (Claude project, 2026-10-26).
