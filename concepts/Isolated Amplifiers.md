---
tags: [concept, sensing]
status: seed
---
# Isolated Amplifiers

## The idea
An amplifier whose input sits on the hot side and whose analog output sits on the cold side, ready for a normal ADC.

**Ratiometric** parts take the ADC's own reference on a REFIN pin and scale their output to it. If the reference
drifts, the amp's output and the ADC's ruler drift together, so the reading doesn't change.

| Part family | Input | Output (REFIN = 3.0 V) | Use |
|---|---|---|---|
| AMC0x02R (current) | ±50 mV differential, clips at ±64 mV | $V_{OUT} = \tfrac{REFIN}2 + \tfrac{V_{IN}}{64\text{ mV}}\cdot\tfrac{REFIN}2$: 0 A → 1.50 V, ±50 mV → 0.33–2.67 V | Shunt current (bidirectional, so zero sits mid-range) |
| AMC0x11R (voltage) | 0–2.25 V single-ended, GΩ input | $V_{OUT} = \tfrac{V_{IN}}{2.56\text{ V}}\cdot REFIN$; linear from 77 mV | Bottom of a resistor divider: Vbus, phase voltage, NTC |

The middle digit is the [[Isolation Tiers and Creepage|tier]]: 0x = 1 functional, 2 basic, 3 reinforced.

## Why it matters
Gives an isolated measurement that fills the ADC range with no op-amp stage, plus a CMPSS comparator input for a
[[Hardware Overcurrent Trip]].

## In our designs
- F28386D board: AMC0x02R on each phase shunt (the same shunt as the [[Sigma-Delta Modulators|ΔΣ modulator]], an
  independent cross-check), AMC0x11R for the three phase voltages, Vbus and the heatsink NTC.
- **Size dividers so the maximum voltage gives ≤ 2.25 V** at the amp input. For a ~300 V maximum that's about 133:1.
- One REF5030 feeds two buffers: one for the MCU's VREFHI pins, one sent to the power board's REFIN pins. Same
  reference, so ratiometric tracking holds, but connector noise stays off VREFHI.

## Check yourself
- Why is the current amp's zero at mid-scale but the voltage amp's at the bottom?
- What reading error appears if the power board generated its own 3.0 V for REFIN?

## My notes


## Sources
- TI AMC0302R / AMC0311R datasheets; *TMS320F28386D Motor Control Board* design doc §12, §10B O-10/O-11 (Claude
  project, 2026-10-26).
