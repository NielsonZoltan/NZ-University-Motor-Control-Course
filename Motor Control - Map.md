---
tags: [map]
---
# Motor Control - Map

The path through the material, roughly in learning order. Greyed links are topics not written yet.

## 0. The motor
- [[Motor Types]]: BLDC vs PMSM, surface vs interior magnets, a bench check
- [[Y and Delta Windings]]: why a delta motor looks like a Y motor with R/3, L/3 and a 30° shift
- [[Back-EMF]]: the motor as a generator; where the rotor angle hides

## 1. The power stage
- [[Inverter Leg]]: one half-bridge per motor phase; three make a 3-phase inverter
- [[Shoot-Through]]: both switches of a leg on at once
- [[Dead Time]]: the gap that prevents it
- [[Gate Drivers]]
- [[Bootstrap Supply]]: powering the floating high side, and its firmware rules
- [[Isolation Tiers and Creepage]]: functional, basic, reinforced; what the PCB must do

## 1b. Power stage limits: how much power, really?
From Mik's rigid-board FET exercise (2026-11-20). Read in this order:
- [[Reading Datasheet Ratings]]: conditions, typical vs max, absolute max isn't an operating point
- [[Thermal Resistance]]: thermal Ohm's law, the junction-to-ambient chain, why P_tot is idealised
- [[PCB Cooling for SMD Power Packages]]: copper area, vias, solder mask; R_θCA ≈ 35–50 °C/W
- [[Conduction Loss]]: I²·R_DS(on) when hot, and iterating
- [[Switching Loss]]: f_sw × (E_on + E_off), scaled from the test conditions
- [[Three-Phase Power]]: √3·V_LL·I·cos φ; the bus limits V_LL
- [[Package-Limited Power]]: putting it together; 50 kW naive becomes about 5–6 kW

## 2. Making the PWM
- [[PWM and Duty Cycle]]
- [[Complementary PWM]]
- [[Centre-Aligned vs Edge-Aligned PWM]]
- [[MCU Timers for Motor Control]]: advanced (TIM1/TIM8), general-purpose (TIM2-5), TIM15/16/17
- [[Break Input and Safe State]]
- [[Hardware Overcurrent Trip]]: CMPSS / SDFM comparators → trip zones (C2000)

## 3. Measuring the motor
- [[Low-Side Shunt Current Sensing]]
- [[Two-Shunt Current Reconstruction]]
- [[Inline Shunt Current Sensing]]: always sees current, needs isolated sensors
- [[Isolated Amplifiers]]: ratiometric AMC0x02R / AMC0x11R
- [[Sigma-Delta Modulators]] (isolated current/voltage sensing; MDF on the N6, SDFM on the F28)
- [[Hall Sensors]]
- [[Quadrature Encoders]]

## 4. Control
- [[Clarke and Park Transforms]]: abc → α-β → d-q, and the 3/2
- [[Motor Equations in d-q and α-β]]: TI Eqs. 1–3, read for our motor
- [[Field-Oriented Control]]
- [[Sliding Mode Observer]]: sensorless back-EMF estimate (eSMO)
- [[Phase-Locked Loop]]: angle and speed from the back-EMF
- [[Motor Identification]]: R, L, flux; line-to-line ÷ 2
- [[Space Vector Modulation]]
- [[PI Current Loop Tuning]]

## 5. Our hardware
- [[MONK Modules]]: F28386D and STM32N6 on one carrier footprint

See also: [[Interactive Pages]], [[Sources and Reading]].

## Backlog: notes to write (from the 2026-11-17 sessions)
Each came up while designing the MONK carrier and STM32N6 module; the context is in those repos.
- [[Gate Driver Inputs - 3-Wire vs 6-Wire]]: dual-input vs single-input (NCV51563 ANB pin), why 6-wire keeps the
  floating phase (six-step, back-EMF sensing), what FOC needs. Diagram: one leg, INA/INB/ANB/ENA.
- [[Gate Drivers]] (seed written from the UCC21520; still to add the NCV51563): isolated drivers, hardware dead time from a resistor (NCV51563 DT pin: 10 ns per kΩ), interlock.
- [[Fault Latch]]: why a fault should stay latched until firmware re-arms; the carrier's flip-flop + DRV_DIS re-arm
  (MONK-Motor-Carrier CR-04).
- [[Hall Sensors]] (seed written; expand the VFBGA178 detail): on timer capture (hall-interface mode) vs on plain interrupts with a timestamp (the VFBGA178 choice).
- ~~[[Field-Oriented Control]] and a sensorless observer~~: written 2026-11-17 from the Claude project notes.
- [[Straps]]: a pin held by a resistor to set a mode at power-up (MOD_ID for the Ethernet mode, ANB).
- Answer the "Check yourself" questions in each note under **My notes** (Landon).
- Share the interactive page with the team (its Share menu) so links from the vault open for them.

