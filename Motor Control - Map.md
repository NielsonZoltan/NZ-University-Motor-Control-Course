---
tags: [map]
---
# Motor Control - Map

The path through the material, roughly in learning order. Greyed links are topics not written yet.

## 1. The power stage
- [[Inverter Leg]]: one half-bridge per motor phase; three make a 3-phase inverter
- [[Shoot-Through]]: both switches of a leg on at once
- [[Dead Time]]: the gap that prevents it
- [[Gate Drivers]]

## 2. Making the PWM
- [[PWM and Duty Cycle]]
- [[Complementary PWM]]
- [[Centre-Aligned vs Edge-Aligned PWM]]
- [[MCU Timers for Motor Control]]: advanced (TIM1/TIM8), general-purpose (TIM2-5), TIM15/16/17
- [[Break Input and Safe State]]

## 3. Measuring the motor
- [[Low-Side Shunt Current Sensing]]
- [[Two-Shunt Current Reconstruction]]
- [[Sigma-Delta Modulators]] (isolated current/voltage sensing; MDF on the N6, SDFM on the F28)
- [[Hall Sensors]]
- [[Quadrature Encoders]]

## 4. Control
- [[Clarke and Park Transforms]]
- [[Field-Oriented Control]]
- [[Space Vector Modulation]]
- [[PI Current Loop Tuning]]

## 5. Our hardware
- [[MONK Modules]]: F28386D and STM32N6 on one carrier footprint

See also: [[Interactive Pages]].

## Backlog: notes to write (from the 2026-11-17 sessions)
Each came up while designing the MONK carrier and STM32N6 module; the context is in those repos.
- [[Gate Driver Inputs - 3-Wire vs 6-Wire]]: dual-input vs single-input (NCV51563 ANB pin), why 6-wire keeps the
  floating phase (six-step, back-EMF sensing), what FOC needs. Diagram: one leg, INA/INB/ANB/ENA.
- [[Gate Drivers]]: isolated drivers, hardware dead time from a resistor (NCV51563 DT pin: 10 ns per kΩ), interlock.
- [[Fault Latch]]: why a fault should stay latched until firmware re-arms; the carrier's flip-flop + DRV_DIS re-arm
  (MONK-Motor-Carrier CR-04).
- [[Hall Sensors]]: on timer capture (hall-interface mode) vs on plain interrupts with a timestamp (the VFBGA178 choice).
- [[Field-Oriented Control]] and a sensorless observer: why it needs clean current samples, why low speed is hard.
- [[Straps]]: a pin held by a resistor to set a mode at power-up (MOD_ID for the Ethernet mode, ANB).
- Answer the "Check yourself" questions in each note under **My notes** (Landon).
- Share the interactive page with the team (its Share menu) so links from the vault open for them.

