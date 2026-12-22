---
tags: [concept, control]
status: seed
---
# Field-Oriented Control

## The idea
Always push the rotor at **90° ahead of its magnet** (along q), with exactly the current you want, by controlling the
currents in the rotor's own frame.

$$i_{a,b,c} \xrightarrow{\text{Clarke}} i_{\alpha,\beta} \xrightarrow{\text{Park}(\theta)} i_{d,q} \xrightarrow{\text{PI}} v_{d,q} \xrightarrow{\text{inv. Park}} v_{\alpha,\beta} \xrightarrow{\text{SVPWM}} \text{inverter}$$

- Two PI loops: $i_d \to 0$ (no wasted current along the magnet), $i_q \to$ torque command
  ([[PI Current Loop Tuning]]).
- The output voltage arrow becomes three duties by [[Space Vector Modulation]].
- An outer speed loop usually sets the $i_q$ command.
- It needs the rotor angle $\theta$ every PWM period: from [[Hall Sensors]], an [[Quadrature Encoders|encoder]], or a
  sensorless estimate ([[Sliding Mode Observer]] + [[Phase-Locked Loop]]).

**Compared with other drives** (TI Precision Labs video):

| Drive | Pros | Cons |
|---|---|---|
| Trapezoidal (six-step) | Simple, low switching loss | Torque ripple at each step: noise |
| Sinusoidal | Quieter | Weaker at start and braking |
| **FOC** | Quietest, most efficient, precise torque | Needs real-time maths, good current samples, and $\theta$ |

## Why it matters
It's the control method for our motors, and the reason for most of the hardware: centre-aligned PWM and clean
[[Low-Side Shunt Current Sensing|current samples]], fast ADCs, and a position source.

**Sensorless is hard at low speed:** [[Back-EMF]] is proportional to speed, so near standstill there's nothing to
observe. Drives start open-loop or on Halls, then hand off to the observer.

## In our designs
- On a C2000 such as the F28386D: ePWM makes the PWM, SDFM and ADC measure current, eCAP reads Halls, eQEP reads the encoder.
- TI's Universal Lab (SPRUJ26A) builds FOC in levels, each proving one layer before the next: 1 = offsets and PWM check,
  2 = open-loop spin, 3 = current loop, 4 = speed loop. Lab 6 follows the same order.

## Check yourself
- Why does putting current along d produce no torque in a surface-magnet motor?
- What breaks first if $\theta$ is wrong by 30°? By 90°?
- Why must current be sampled at the same point in every PWM period?

## My notes


## Sources
- TI Precision Labs, *Field-Oriented Control* (Andrew Liu), 1:20–8:30.
- TI SPRUJ26A §2.2, §3.5 (build levels).
- Claude project notes, *Motor Control Learning Log* §3, 2026-11-03.
