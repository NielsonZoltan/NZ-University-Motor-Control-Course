---
tags: [concept, pwm, timers, sensing]
status: seed
---
# Centre-Aligned vs Edge-Aligned PWM

## The idea
The shape of the timer's counter decides where each PWM pulse sits in the period.

**Edge-aligned:** the counter counts up, then snaps back to zero. Every high-side pulse starts at the reset; its end moves
with duty. So each phase's low-side window sits at a different place.

```
counter   /|  /|  /|
         / | / | / |
```

**Centre-aligned (up-down):** the counter counts up then down. Each pulse is symmetric about the counter's turning point,
so **all three phases' low-side windows are centred on the same moment** (the counter valley), whatever their duties.

```
counter   /\    /\    /\
         /  \  /  \  /  \
             \/    \/
              ↑ sample here: middle of every low-side window
```

## Why it matters
With centre-aligned PWM, one ADC trigger at the valley reads all three [[Low-Side Shunt Current Sensing|shunts]] cleanly:
the standard for [[Field-Oriented Control]]. With edge-aligned there's often no single clean moment, so you need multiple
triggers or accept bad samples. Centre-aligned also halves the switching harmonics' effective frequency content and
spreads edges, which helps EMI.

## In our designs
- STM32 advanced timers (TIM1/TIM8) and TIM2–5 can count up-down; **TIM15/16/17 count up only** (RM0486 Rev 4 57.2),
  which is why they're a poor stand-in for TIM8 on the second inverter.

## Interactive
- [PWM Current Sampling](https://claude.ai/artifact/6vP9bjD2PcWkJ5Mz3Lei82): switch modes, move duties and the sample point.

## Check yourself
- Push one phase's duty towards 95 % in centre-aligned mode. What breaks, and what do you do about it?

## My notes


## Sources
- RM0486 Rev 4 57.2 (TIM15/16/17 counter modes).
- Claude walkthrough with Landon, 2026-11-17.
