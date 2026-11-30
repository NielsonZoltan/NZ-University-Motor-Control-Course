---
tags: [concept, protection, timers]
status: seed
---
# Break Input and Safe State

## The idea
An advanced timer's **break input** (BKIN) is a pin that, when asserted, forces all its PWM outputs to a predefined
**safe (idle) state**, asynchronously, in hardware, within nanoseconds. No interrupt, no CPU: a hung CPU, a stuck
interrupt or a halted debugger can't delay it.

- Safe state is usually **all FETs off**; each output's idle level is a register setting (gate drivers may be active-low).
  Motor current then decays through the FET body diodes.
- Some drives choose **all low-side FETs on** instead (shorts the windings: active braking). Same mechanism.
- Outputs stay off until firmware re-arms them (STM32: the MOE bit, main output enable). A fault can't clear itself and
  restart the bridge. The carrier does the same outside the MCU: [[Fault Latch]].

## Why it matters
A short-circuit or shoot-through destroys FETs in microseconds; firmware reaction time (an interrupt) is too slow and not
guaranteed.

## In our designs
- Carrier fault line `PS_nFAULT` → N6 `TIM1_BKIN` (must-have pad); `PS2_nFAULT` → `TIM8_BKIN` for the second inverter.
- General-purpose timers (TIM2–5) have **no** break input: if they drive an inverter, the fault must reach the gate
  driver's enable pin by a hardware path (our `DRV2_DIS`).

## Check yourself
- Why should the outputs stay off after the fault line clears?

## My notes


## Sources
- STM32N6 RM0486 Rev 4, advanced-control timers: break function, MOE.
- Claude walkthrough with Landon, 2026-11-17.
