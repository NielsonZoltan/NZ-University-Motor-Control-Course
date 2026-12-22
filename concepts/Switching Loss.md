---
tags: [concept, power-stage, thermal]
status: seed
---
# Switching Loss

## The idea
Each time a FET turns on or off, for a few nanoseconds it has both high voltage across it and high current through it.
That overlap costs a small energy per edge, which the datasheet gives as E_on and E_off. Multiply by how often it
happens:

$$P_{sw} = f_{sw}\,(E_{on} + E_{off})$$

**Rules to memorise:**
- **Switching loss is proportional to switching frequency.** Double f_sw and you double P_sw. That's the price of a
  smoother current.
- **Read the test conditions.** The energies hold only at the datasheet's voltage, current, gate resistors, junction
  temperature and snubber (an RC network that damps ringing). To estimate other conditions, scale roughly linearly:
  $E \approx E_{\text{test}}\cdot\frac{V}{V_{\text{test}}}\cdot\frac{I}{I_{\text{test}}}$.
- **Use the hot row** of the table (for example T_J = 175 °C), since the part will be hot when working hard.
- **Check the units and prefix in the original table.** For example, µJ can lose its prefix when copied from a PDF.
- **In a sine-wave inverter the switched current changes every cycle.** With continuous PWM, assuming each FET
  hard-switches during one half-cycle and energy scales linearly with current, use the half-wave average I_pk/π:
  $P_{sw} \approx f_{sw}\,E_{tot}\,\frac{V_{DC}}{V_{\text{test}}}\,\frac{I_{pk}}{I_{\text{test}}}\,\frac{1}{\pi}$.
- **It eats into the same heat budget as [[Conduction Loss]]:** $P_{\text{cond}} + P_{sw} \le P_{\max}$. Since P_sw
  depends on the current, iterate.

## Why it matters
More frequent switching costs thermal headroom. Choose a PWM rate well above the synchronous motor's electrical
frequency, $f_{\text{elec}} = \frac{\text{rpm}}{60}\times\text{pole pairs}$, to give the inverter enough updates
per electrical cycle. As a rule of thumb, start at $f_{sw} \gtrsim 10\text{–}20\times f_{\text{elec}}$, then check
current ripple, sensing windows and switching loss.

## In our designs
Example FET (AIMBG120R080M1): 82.6 + 28.5 = 111.1 µJ at 800 V, 10 A, 175 °C. At 600 V and 30 kHz, that's about 0.57 W per
FET, roughly a fifth of a 2.6 W budget. That drops the example board from about 4.2 kW to 3.7 kW.

## Check yourself
- The datasheet energies were measured at 800 V. Your bus is 600 V. Which way does that move the loss, and by how much?
- Why can't you simply look up P_sw for your board in the datasheet?
- At 12 krpm with 4 pole pairs, what is f_elec, and how many PWM updates per electrical cycle would 20 kHz give you?

## My notes


## Sources
- Infineon AIMBG120R080M1 datasheet Rev. 1.30 (2026-02-19), Table 4 (E_on, E_off, E_tot and their test conditions).
