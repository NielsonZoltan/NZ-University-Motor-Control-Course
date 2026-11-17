---
tags: [concept, power-stage, pwm]
status: seed
---
# Dead Time

## The idea
A short gap at every switching edge where **both** switches of a leg are off, so the outgoing switch has fully turned off
before the incoming one turns on. Prevents [[Shoot-Through]].

```
PWM_xH ‾‾‾‾‾‾‾‾‾|____________________|‾‾‾‾‾‾
PWM_xL __________|‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾|________
                ↑↑                  ↑↑
              dead time          dead time
```

During dead time the motor current keeps flowing (it's an inductor) through a FET's body diode.

## Why it matters
- Too short: shoot-through. Too long: voltage error and distortion (the body-diode interval isn't controlled), worse at
  low speed / low duty.
- Typical values: tens to hundreds of ns, set from the FET and driver switching times.

## In our designs
Generated in hardware by the advanced timers' dead-time generator (TIM1/TIM8 on the N6, ePWM on the F28), or by the
[[Gate Drivers|gate driver]] if it takes one PWM input per leg.

## Check yourself
- In the [PWM Current Sampling](https://claude.ai/artifact/6vP9bjD2PcWkJ5Mz3Lei82) page, raise the dead time: what happens
  to the low-side window you can sample in?

## My notes


## Sources
- Claude walkthrough with Landon, 2026-11-17.
