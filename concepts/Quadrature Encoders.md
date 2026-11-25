---
tags: [concept, sensing, position]
status: seed
---
# Quadrature Encoders

## The idea
Two square waves, A and B, 90° out of phase, plus an optional once-per-revolution index Z. Count edges for position;
which signal leads tells you the direction. Counting all four edges per cycle ("×4") gives four counts per line.

```
A  ‾‾|__|‾‾|__|‾‾
B  _|‾‾|__|‾‾|__|‾   ← B lags A: forward
```

## Why it matters
Thousands of counts per revolution against six for [[Hall Sensors]]: precise position and low-speed control. An
incremental encoder doesn't know the absolute electrical angle at power-up: align once (Halls or an index), then count.

## In our designs
- F28386D board: eQEP1 on GPIO10/11/13 (mux 5 alternates, since its usual pins are SDFM1's). Industrial encoders are
  usually RS-422 differential: 120 Ω termination, ESD clamp, an RS-422 receiver to 3.3 V.
- STM32: a timer in encoder mode (lab 4 uses TIM2).

## Check yourself
- Which way is the motor turning if B leads A?
- A 1000-line encoder read ×4: how many counts per revolution?

## My notes


## Sources
- *TMS320F28386D Motor Control Board* design doc §5 (Claude project, 2026-10-26).
