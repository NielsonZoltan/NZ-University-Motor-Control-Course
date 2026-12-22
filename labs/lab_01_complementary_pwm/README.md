# Lab 1 – Complementary PWM

Generate a 20 kHz complementary PWM pair. Start with 30% programmed duty and 500 ns dead time. Use a two-channel logic analyser to measure what reaches the pins, then repeat with 1 µs dead time.

Use only the MCU board and the logic analyser. Keep the gate driver, power stage and motor disconnected. Use analyser inputs compatible with the board's logic levels and capable of sampling both channels simultaneously at 50 MS/s or faster.

## 1. Choose a board

- [NUCLEO-L412KB board guide](boards/nucleo-l412kb/README.md) for bring-up, timer clock, firmware and header wiring.

## 2. Predict the settings

Use the timer clock in your board guide. Work these out before opening its firmware example. For background, see [[PWM and Duty Cycle]], [[Complementary PWM]], [[Dead Time]] and the timer exercises in [Embedded C Module 4](https://github.com/NielsonZoltan/NZ-University-Embedded-C-Course/blob/main/04_timers_interrupts/README.md).

- Use edge-aligned up-counting. Find the number of counter ticks per period for 20 kHz, then encode the count in the timer's period setting.
- Find the compare setting for 30% of that count. This is the duty of the timer's internal PWM reference.
- Use your board's dead-time clock and register encoding to find the settings for 500 ns and 1 µs.
- Sketch CH1 (main) and CH1N (complementary) as active-high outputs. Each rising edge is delayed, so each output loses one dead-time interval from its ideal high time. Predict the high time and pin duty for both signals at both dead-time settings. Mark both intervals when the pins are low together.

## 3. Measure twice

Follow your board guide to build, wire and flash the 500 ns configuration. Capture steady-state PWM with the MCU running.

1. Trigger on CH1 rising and record at least 10 full periods with both channels sampled at 50 MS/s or faster (20 ns or finer per sample). Label the traces `CH1` and `CH1N`.
2. For each trace, measure the time between consecutive rising edges and take its reciprocal for frequency. Measure rising-to-falling high time and divide it by the period for duty cycle.
3. Zoom in on each handoff. Measure **CH1 falling → CH1N rising** and **CH1N falling → CH1 rising**. Each gap should have both signals low. Check several consecutive cycles for overlap.
4. Follow your board guide to change only the dead-time setting to 1 µs. Rebuild, reflash and repeat all measurements with the same wiring and sample rate.

Record your results alongside these expected values. The period is 50 µs in both runs.

| Run | Frequency on each pin | CH1 high time and duty | CH1N high time and duty | Gap in each direction |
|---|---:|---:|---:|---:|
| A | 20.0 kHz | 14.5 µs, 29% | 34.5 µs, 69% | 500 ns |
| B | 20.0 kHz | 14.0 µs, 28% | 34.0 µs, 68% | 1,000 ns |

## Pass condition

Hand in your board name, the predicted timer settings, a two-channel capture from each run with both gaps marked, and a table of measured periods, frequencies, high times, duties and gaps. Check all three conditions.

- Both pins in both runs measure 19.6–20.4 kHz. Their measured duties are within 0.5 percentage points of the expected values for that run.
- Each gap is 450–550 ns in run A and 950–1,050 ns in run B. Across the captured periods, both pins are low in each gap and never high together.
- Explain why doubling the dead time leaves the period unchanged and shortens each high pulse by 500 ns nominally.
