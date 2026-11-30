---
tags: [hardware, nz]
status: seed
---
# MONK Modules

NZ's MCU modules: a 50.8 mm square castellated board that solders onto a motor-control carrier. Two modules share one
carrier footprint, so a carrier works with either:

- **MONK-F28386D** (TI C2000): repo `TMS320F28386D-Motor-Control`.
- **MONK-STM32N6** (ST): two package versions, decisions `MN-xx`: repo `STM32N6-VFBGA264-Motor-Control` (TIM8, gigabit) and repo `STM32N6-VFBGA178-Motor-Control` (in stock; inverter 2 on general-purpose timers).

Concepts that show up in the design: [[Complementary PWM]] (TIM1/TIM8 vs ePWM), [[Break Input and Safe State]]
(`PS_nFAULT`), [[Low-Side Shunt Current Sensing]] (ADC on the carrier, dividers for the N6 per MN-04b),
[[Sigma-Delta Modulators]] (MDF / SDFM), [[Hall Sensors]], [[Quadrature Encoders]]. The F28386D board's power stage adds
[[Gate Drivers]], [[Isolation Tiers and Creepage]], [[Isolated Amplifiers]], [[Inline Shunt Current Sensing]] and
[[Hardware Overcurrent Trip]]. The carrier adds [[Gate Driver Inputs - 3-Wire vs 6-Wire|NCV51563 drivers in 6-wire
mode]], a [[Fault Latch]] per inverter and [[Straps]] (MOD_ID, BOOT0, ANB).

## My notes

