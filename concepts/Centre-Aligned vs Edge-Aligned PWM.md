---
tags: [concept, pwm, timers, sensing]
status: seed
---
# Centre-Aligned vs Edge-Aligned PWM

## The idea
The shape of the timer's counter decides where each PWM pulse sits in the period.

**Edge-aligned:** the counter counts up, then snaps back to zero. Every high-side pulse starts at the reset; its end moves
with duty. So each phase's low-side window starts at a different place, but **they all end at the reset**: a sample just
before the reset is inside all three windows as long as no duty is very high.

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
Both modes give one trigger point that lands in all three [[Low-Side Shunt Current Sensing|shunt]] windows (the
counter valley, or just before the reset), with the same usable width. Centre-aligned is the standard for
[[Field-Oriented Control]] because:
- **The sample is the average current.** The phase current ripples up and down each period; with symmetric pulses the
  valley is exactly the midpoint of that ripple, so one sample reads the average without filtering. Edge-aligned samples
  sit off the midpoint and read slightly high or low.
- **Edges are spread out.** Edge-aligned switches all three high sides at the same instant (the reset), a noise burst
  right next to the sampling point; centre-aligned edges happen at different times for each phase.

(Correction 2026-11-17: an earlier version of this note said edge-aligned often has no single clean moment. It does:
just before the reset.)

## In our designs
- STM32 advanced timers (TIM1/TIM8) and TIM2–5 can count up-down; **TIM15/16/17 count up only** (RM0486 Rev 4 57.2), so on
  the second inverter they give working but less accurate current samples than TIM8 would.

## Interactive
- [PWM Current Sampling](https://claude.ai/artifact/6vP9bjD2PcWkJ5Mz3Lei82): switch modes, move duties and the sample point.

## Check yourself
- Push one phase's duty towards 95 % in centre-aligned mode. What breaks, and what do you do about it?

## My notes


## Sources
- RM0486 Rev 4 57.2 (TIM15/16/17 counter modes).
- Claude walkthrough with Landon, 2026-11-17.
