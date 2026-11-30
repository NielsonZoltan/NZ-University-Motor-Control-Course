---
tags: [concept, pwm, timers]
status: seed
---
# Complementary PWM

## The idea
A pair of PWM outputs for one [[Inverter Leg]]: the low-side signal is the inverse of the high-side one, with
[[Dead Time]] cut out of each edge. On STM32 advanced timers the pair is **CHx** and **CHxN**.

Firmware writes **one** number (the [[PWM and Duty Cycle|duty cycle]]); the timer produces both outputs, already inverted, with the dead time
inserted, so the pair can never overlap.

## Why it matters
You *can* drive a leg from two ordinary PWM channels (same timer, so same counter; inverted polarity; offset compare
values to make the gap). But then safety lives in firmware: every update must change both numbers consistently, and a
bug, a debugger halt or an update mid-period can cross the edges. Hardware complementary outputs remove that risk.

## In our designs
- One 3-phase inverter = 3 complementary pairs = one advanced timer (TIM1: CH1/1N, CH2/2N, CH3/3N).
- Two inverters need TIM1 **and** TIM8. On the STM32N6 only the VFBGA264 (X0) parts have TIM8 (all 24 N6 parts checked in
  CubeMX 6.15.0, 2026-11-17). See [[MCU Timers for Motor Control]].

## Check yourself
- Why can't one timer channel serve phase A of both motors?

## My notes


## Sources
- STM32N6 RM0486 Rev 4, advanced-control timers chapter.
- Claude walkthrough with Landon, 2026-11-17.
