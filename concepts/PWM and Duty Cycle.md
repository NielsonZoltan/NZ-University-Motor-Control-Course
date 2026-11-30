---
tags: [concept, pwm, timers]
status: seed
---
# PWM and Duty Cycle

## The idea
**PWM** (pulse-width modulation) makes an "in-between" voltage from a switch that is only ever fully on or fully off.
An [[Inverter Leg]] connects its phase to +Vbus or to GND, nothing in between. Switch it fast enough and the motor
winding (an inductor) can't follow the individual pulses; it only feels the **average**.

```
          ← T (one PWM period) →
 +Vbus ┐‾‾‾‾‾‾‾‾‾┐          ┌‾‾‾‾‾‾‾‾‾┐
       │  t_on   │  t_off   │         │
  GND  ┘         └__________┘         └____
```

- **Duty cycle** $D = t_{on}/T$, from 0 (always low) to 1 (always high).
- **Average phase voltage** (measured from GND) $\bar v = D \cdot V_{bus}$, ignoring [[Dead Time]].
- **Switching frequency** $f_{sw} = 1/T$, typically 10–40 kHz for motor drives; 20 kHz is common because it is just above
  hearing (general practice, not checked against a source). Lab 1 uses 20 kHz.

**In a timer** the duty is a number: the counter runs from 0 to a top value (ARR on STM32, TBPRD on C2000) and the
output flips when the counter crosses a compare value (CCRx / CMPA). $D = \text{compare}/\text{top}$.

| Quantity | STM32 edge-aligned (up) | STM32 centre-aligned (up-down) |
|---|---|---|
| PWM frequency | $f_{tim}/((PSC+1)(ARR+1))$ | $f_{tim}/(2\,(PSC+1)\,ARR)$ |
| Duty steps | ARR + 1 | ARR |

(Formulas: general practice, not checked against RM0486; confirm in the timer chapter before relying on an off-by-one.)

**Example (made-up clock):** a 100 MHz timer clock, centre-aligned, 20 kHz: ARR = 100 MHz / (2 × 20 kHz) = 2500, so
one count is 0.04 % duty, or 0.1 V on a 270 V bus. Fine resolution comes from a fast timer clock and a low $f_{sw}$.

**Three phases:** only the *differences* between the legs reach a three-wire motor (it has no neutral wire). Adding the
same amount to all three duties shifts the common-mode voltage and changes nothing the motor sees. That freedom is what
[[Space Vector Modulation]] uses.

## Why it matters
- **Choosing $f_{sw}$ is a trade-off.** Higher: smaller current ripple, quieter, and the current loop can run faster.
  Lower: less [[Switching Loss]] (it is $f_{sw} \times (E_{on}+E_{off})$), and more time in each period for ADC sampling
  and the control maths.
- **Ripple:** for one leg driving an inductance $L$, peak-to-peak ripple is about
  $\Delta I \approx V_{bus}\,D(1-D)/(L\,f_{sw})$, worst at $D = 0.5$ (general practice, not checked against a source;
  derive it from $v = L\,di/dt$ as an exercise).
- **$f_{sw}$ must sit well above the motor's electrical frequency** (see [[Pole Pairs and Electrical Angle]]: rule of
  thumb ≥ 10–20 × $f_{elec}$).
- **Duty limits:** 100 % is not allowed with a [[Bootstrap Supply]] (the cap needs a low-side refresh every period),
  and very high duty leaves too short a low-side window for [[Low-Side Shunt Current Sensing]].

## In our designs
- One complementary pair per leg turns one duty into two gate signals: [[Complementary PWM]]; where the pulse sits in
  the period: [[Centre-Aligned vs Edge-Aligned PWM]]; which timers can do it: [[MCU Timers for Motor Control]].
- F28386D: ePWM time-base counters, centre-aligned (F28386D board doc, signal chains). STM32N6: TIM1 (and TIM8 on the
  VFBGA264); on the VFBGA178 inverter 2 runs on TIM3/TIM5/TIM2 channels with the high/low pair set in firmware
  (MONK-STM32N6 scope MN-18b; Firmware Notes, MN-29).
- **Electric supercharger (being looked at):** compressor motors are usually fast (top speed not yet known here), and a
  high $f_{elec}$ pushes $f_{sw}$ up while switching loss pushes it down. Get the top speed and pole pairs early; they
  set this trade-off.

## Check yourself
- 20 kHz, 270 V bus, D = 0.3. What is $t_{on}$, and the average phase voltage?
- Why can you add 10 % to all three duties of a 3-phase inverter without the motor noticing?
- With $L$ = 200 µH, 48 V bus, 20 kHz, what is the ripple at D = 0.5? What if you halve $f_{sw}$?
- Why can't a bootstrap-supplied leg run at D = 1?

## My notes


## Sources
- MONK-STM32N6 (VFBGA178) Scope and Differences MN-18b; Firmware Notes (TIM2 phase C, MN-29).
- *TMS320F28386D Motor Control Board* design doc, signal chains (ePWM1–3 centre-aligned).
- Timer formulas and ripple: general practice, not checked against a source (check RM0486 Rev 4 advanced-control
  timer chapter for the STM32 forms).
