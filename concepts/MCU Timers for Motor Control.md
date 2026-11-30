---
tags: [concept, timers, stm32]
status: seed
---
# MCU Timers for Motor Control

## The idea
On STM32 parts, timers come in families with different motor-control features:

| Timer | Complementary pairs | [[Dead Time]] | Centre-aligned | [[Break Input and Safe State\|Break input]] | Use |
|---|---|---|---|---|---|
| **Advanced: TIM1, TIM8** | 3 (CH1–3 + N) | Yes | Yes | Yes | One 3-phase inverter each |
| **General-purpose: TIM2–5** | 0 | No | Yes | No | Encoders, [[Hall Sensors\|hall]] capture, or 3-PWM gate drivers |
| **TIM15** | 1 | Yes | No (up only) | Yes | Single leg, edge-aligned |
| **TIM16, TIM17** | 1 each | Yes | No (up only) | Yes | Single leg, edge-aligned |

Each channel has one compare register = one duty cycle. A 3-phase inverter needs 3 independent duties, so 3
[[Complementary PWM|complementary pairs]] on **one** timer (they share a counter, so they stay in phase).

## Why it matters
Two inverters = 6 independent duties = TIM1 + TIM8. Usually TIM8 is slaved to TIM1 (same frequency, often shifted half a
period) so the inverters don't switch at the same instant: less DC-bus ripple, staggered current-sampling moments.

Without TIM8, the second inverter can use:
- **TIM2–5 + a [[Gate Drivers|gate driver]] that makes its own complementary outputs and dead time** (3 PWM inputs per
  inverter, [[Gate Driver Inputs - 3-Wire vs 6-Wire|3-wire]]). Keeps centre-aligned PWM; loses independent low-side control; fault shutdown must go to the driver's enable
  in hardware.
- **TIM15/16/17**: dead time and break in hardware, no extra parts, but edge-aligned only: current samples are less
  accurate and noisier ([[Centre-Aligned vs Edge-Aligned PWM]]), and three separate timers must be kept in step.
  Workable for a second inverter, not ideal.

## In our designs
- STM32N6: only the VFBGA264 parts (N645/N647/N655/N657 **X0**) have TIM8: all 24 N6 parts checked in CubeMX 6.15.0,
  2026-11-17. That's why MONK-STM32N6 uses the VFBGA264 (MN-11).
- F28386D: ePWM modules instead (each ePWM = one complementary pair with dead band and trip zones).

## Check yourself
- Why does slaving TIM8 to TIM1 with a half-period shift reduce DC-bus capacitor ripple?

## My notes


## Sources
- RM0486 Rev 4: advanced-control timers, general-purpose timers, 57.2 (TIM15/16/17).
- MONK-STM32N6 scope doc, Section 8 (package fit).
- Claude walkthrough with Landon, 2026-11-17.
