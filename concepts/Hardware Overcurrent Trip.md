---
tags: [concept, protection]
status: seed
---
# Hardware Overcurrent Trip

## The idea
Compare the measured current against a limit **in hardware** and shut the PWM off directly, with no CPU in the path.
It's the same idea as [[Break Input and Safe State|STM32's break input]], fed by on-chip comparators instead of (or as
well as) an external fault pin.

On TI C2000:
- **CMPSS:** analog comparators on ADC pins, with internal DACs as thresholds (high and low, for both current
  directions).
- **SDFM comparator filter:** a short, fast filter on each [[Sigma-Delta Modulators|ΔΣ]] stream with high/low limits.
- **Trip zones:** these sources (and fault GPIOs through the Input X-BAR) reach the ePWM trip zones through the ePWM
  X-BAR. Set as **one-shot** (latched): the outputs stay off until firmware clears it.

## Why it matters
A short circuit destroys switches in microseconds; software is too slow and can crash. A latched trip can't restart the
bridge by itself after the fault clears.

## In our designs
F28386D board: the UCC21520 [[Gate Drivers|gate drivers]] have no fault pin, so protection is CMPSS on the isolated-amp
current signals, SDFM comparators on the bitstreams, CMPSS7 on Vbus (overvoltage while braking) and PS_nFAULT (GPIO9 →
TZ1) from the power stage. DRV_DIS is a second, independent off path. On the MONK carrier the fault line also clears a
hardware [[Fault Latch]] that holds the drivers off until firmware re-arms.

## Check yourself
- Why latch the trip instead of letting it clear when the current drops?
- Why use two independent trip paths (ADC comparators and SDFM comparators)?

## My notes


## Sources
- *TMS320F28386D Motor Control Board* design doc §4, §6, §12 (Claude project, 2026-10-26).
