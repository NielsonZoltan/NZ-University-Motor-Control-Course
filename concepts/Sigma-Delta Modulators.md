---
tags: [concept, sensing]
status: seed
---
# Sigma-Delta Modulators

## The idea
A ΔΣ modulator turns an analog input into a fast **1-bit stream**: the fraction of 1s tracks the input. A digital
filter on the MCU averages the stream into a number. Isolated modulators send that stream across an isolation barrier,
which is easy because it's digital.

```
shunt ──► RC ──► AMC0106M05 ═barrier═ DOUT ──► MCU SDFM ──┬─► data filter (sinc3)  → accurate, for control
                    ▲                                     └─► comparator filter    → fast, for overcurrent trips
     clock ─────────┘ (from the MCU, returned to the SDFM)
```

- **Two filters per channel:** an accurate one for the control loop, and a short fast one for a trip in a few µs.
- **External-clock modulators** take their clock from the MCU. Send the clock out, buffer it to every modulator, and
  bring a copy back to the SDFM clock input, so clock and data see the same delay.
- **Trade-off:** more resolution needs a longer filter, so more delay.

## Why it matters
Isolated, low-noise current measurement without an isolated analog amplifier and without sharing the MCU's ADC. Also
gives a hardware overcurrent detector for free ([[Hardware Overcurrent Trip]]).

## In our designs
- **F28386D board:** AMC0106M05 (±50 mV input, 5–21 MHz external clock, min 21.5 ns high/low) on each phase's
  [[Inline Shunt Current Sensing|inline shunt]], plus one on a Vbus divider → SDFM1 on GPIO16–23. Clock from EPWM7A
  (GPIO12) → LMK1C1106 buffer on the power board → modulators, return on SD1_C1 (GPIO17).
- Clock choice: 200 MHz EPWMCLK ÷ 10 = 20 MHz at a clean 50 % duty. If EPWMCLK is limited to 100 MHz (TRM vs datasheet
  conflict, open), use ÷ 6 = 16.67 MHz: ÷ 5 would give a 20 ns high time and break the 21.5 ns minimum.
- SD pins: asynchronous GPIO qualification, and synchronize in the SDFM. Don't let DOUT drive MCU pins before the MCU is
  powered.
- The LMK1C1106's enable pin defaults to outputs **off** if it floats: tie it high.
- The STM32N6 has the equivalent MDF.

## Check yourself
- Why does returning the clock to the SDFM fix timing, even across a board-to-board connector?
- Why have a separate comparator filter instead of checking the data filter result in software?

## My notes


## Sources
- TI AMC0106M05 datasheet (SBASAS7A); F2838x datasheet SPRSP14E §7.12.5.1 (SDFM timing); TRM SPRUII0F §3.7.3.3.
- *TMS320F28386D Motor Control Board* design doc §6, §10B O-03/O-23 (Claude project, 2026-10-26).
