---
tags: [concept, power-stage, protection]
status: seed
---
# Shoot-Through

## The idea
Both switches of one [[Inverter Leg]] conducting at the same time: a near-dead short from +VBUS to GND through two
FETs. Even a few nanoseconds of overlap causes a current spike; longer destroys the FETs within microseconds.

## Why it matters
Switches don't turn off instantly (gate charge, driver delay), so commanding one off and the other on at the same
instant still overlaps. Hence [[Dead Time]].

## In our designs
Protected three ways: dead time from the timer (or the [[Gate Drivers|gate driver]]), the timer's
[[Break Input and Safe State|break input]] on the fault line, and the driver's own protection.

## Check yourself
- Why isn't "turn Q_H off, then turn Q_L on" in firmware good enough?

## My notes


## Sources
- Claude walkthrough with Landon, 2026-11-17.
