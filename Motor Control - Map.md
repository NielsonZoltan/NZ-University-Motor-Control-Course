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
