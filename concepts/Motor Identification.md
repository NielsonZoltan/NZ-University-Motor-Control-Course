---
tags: [concept, motor, bench]
status: seed
---
# Motor Identification

## The idea
Measuring the parameters the controller and observer need: stator resistance $R_s$, inductances $L_d$, $L_q$, magnet
flux $\lambda_{pm}$, and pole pairs $P$.

- **By hand:** measure R and L **line to line, then divide by 2**. That gives Y-equivalent per-phase values for both Y and
  delta motors ([[Y and Delta Windings]]). Spin the motor and scope the line-to-line back-EMF for $\lambda_{pm}$ and the
  shape (sine vs trapezoid, [[Motor Types]]).
- **By software:** TI's Universal Lab has a motor-ID build level that injects currents, measures $R_s$, $L_s$ and flux,
  and gives values to paste into `user_mtr1.h`.

## Why it matters
The [[Sliding Mode Observer]], the current-loop gains ([[PI Current Loop Tuning]]) and the torque equation all depend
on these numbers. Wrong R or L gives a wrong angle estimate.

## In our designs
Do it before running our motor closed-loop. Watch the units: TI's `USER_MOTOR1_RATED_FLUX_VpHz` is in V/Hz, not Wb.

## Check yourself
- Why does dividing the line-to-line value by 2 work for a delta motor, where the leads see one coil in parallel with
  the other two? (Delta: $R \parallel 2R = \tfrac23R$; Y-equivalent is $\tfrac R3$.)
- How would you get $\lambda_{pm}$ from a scope trace of a coasting motor at a known speed?

## My notes


## Sources
- TI SPRUJ26A §3.5.4.3 (motor identification), Appendix A (`user_mtr1.h` parameters).
- Claude project notes, *Motor Control Learning Log* §2.4 and §8, 2026-11-03.
