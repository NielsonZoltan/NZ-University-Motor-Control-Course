---
tags: [hardware, nz]
status: seed
---
# MONK Modules

NZ's MCU modules: a 50.8 mm square castellated board that solders onto a motor-control carrier. Two modules share one
carrier footprint, so a carrier works with either:

- **MONK-F28386D** (TI C2000): repo `TMS320F28386D-Motor-Control`.
- **MONK-STM32N6** (ST, VFBGA264): repo `STM32N6-Motor-Control`, decisions `MN-xx`.

Concepts that show up in the design: [[Complementary PWM]] (TIM1/TIM8 vs ePWM), [[Break Input and Safe State]]
(`PS_nFAULT`), [[Low-Side Shunt Current Sensing]] (ADC on the carrier, dividers for the N6 per MN-04b),
[[Sigma-Delta Modulators]] (MDF / SDFM), [[Hall Sensors]], [[Quadrature Encoders]].

## My notes

