---
tags: [concept, power-stage]
status: seed
---
# Inverter Leg

## The idea
One leg (half-bridge) is two switches in series between the DC bus and ground, with the motor phase connected to the
midpoint:

```
 +VBUS ──┬──
       [ Q_H ]  high side  <- PWM_xH
 phase ──┼────── to the winding
       [ Q_L ]  low side   <- PWM_xL
 GND ────┴──
```

Switching the midpoint between +VBUS and GND fast (tens of kHz) and varying the fraction of time at +VBUS (the
[[PWM and Duty Cycle|duty cycle]]) sets the phase's *average* voltage. Three legs make a 3-phase inverter; vary the
three duties sinusoidally and the motor sees a smooth 3-phase voltage.

## Why it matters
Every timer feature for motor control exists to drive these legs safely: [[Complementary PWM]], [[Dead Time]],
[[Break Input and Safe State]].

## In our designs
The common MONK carrier has two 3-phase inverters (Mik's requirements, 2026-11-16): 6 legs, 12 gate signals.

## Check yourself
- What happens if both switches in a leg are on at once? (→ [[Shoot-Through]])

## My notes


## Sources
- Claude walkthrough with Landon, 2026-11-17.
