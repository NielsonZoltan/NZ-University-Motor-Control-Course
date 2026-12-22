---
tags: [concept, sensing]
status: seed
---
# Low-Side Shunt Current Sensing

## The idea
A small resistor in each [[Inverter Leg]]'s low side (between Q_L and GND). The voltage across it, amplified, gives the
phase current. Cheap, and the amplifier sits near ground.

The catch: current flows through the shunt **only while the low-side switch is on**. While the high side conducts, the
shunt reads nothing. And right after each switching edge the signal rings, so don't sample there either.

So the ADC must sample **inside each phase's low-side window, away from the edges**: ideally its middle.

## Why it matters
Three phases have three different duty cycles, so three different low-side windows. You want one trigger moment that is
mid-window for all of them. That's what [[Centre-Aligned vs Edge-Aligned PWM|centre-aligned PWM]] gives you.

When one phase's duty is very high its low-side window gets too short to sample; then measure the other two and use
[[Two-Shunt Current Reconstruction]].

## In our designs
Current sensing sits on the power or carrier board, next to the shunts. Many motor MCUs can also read isolated
[[Sigma-Delta Modulators]] (SDFM on C2000, MDF on the STM32N6).

## Check yourself
- Try the [PWM Current Sampling](https://claude.ai/artifact/6vP9bjD2PcWkJ5Mz3Lei82) page: in edge-aligned mode with
  A = 70 %, B = 45 %, C = 20 %, find the range of sample points where all three read clean. Now raise A to 90 %: what
  happens to that range?

## My notes


## Sources
- Claude walkthrough, 2026-11-17.
