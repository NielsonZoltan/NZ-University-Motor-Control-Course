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
- **Use the hot row** of the table (for example T_J = 150 °C), since the part will be hot when working hard.
- **Check the units.** They're µJ, and the µ often disappears when you copy text out of a PDF.
- **In a sine-wave inverter the switched current changes every cycle.** A common average is I_pk/π:
  $P_{sw} \approx f_{sw}\,E_{tot}\,\frac{V_{DC}}{V_{\text{test}}}\,\frac{I_{pk}}{I_{\text{test}}}\,\frac{1}{\pi}$.
- **It eats into the same heat budget as [[Conduction Loss]]:** $P_{\text{cond}} + P_{sw} \le P_{\max}$. Since P_sw
  depends on the current, iterate.

## Why it matters
It sets how high you can push f_sw before the FETs run out of thermal headroom. f_sw itself is set by the motor's
electrical frequency: $f_{\text{elec}} = \frac{\text{rpm}}{60}\times\text{pole pairs}$, and as a rule of thumb
$f_{sw} \gtrsim 10\text{–}20\times f_{\text{elec}}$.

## In our designs
Rigid board FET: 245 + 211 = 456 µJ at 400 V, 70 A, 150 °C. At 270 V and an assumed 20 kHz, that's about 0.6 W per
FET, roughly a fifth of the 3 W budget. That drops the board from about 5.8 kW to 5.1 kW. The real f_sw is still to be
confirmed with Mik.

## Check yourself
- The datasheet energies were measured at 400 V. Our bus is 270 V. Which way does that move the loss, and by how much?
- Why can't you simply look up P_sw for your board in the datasheet?
- At 12 krpm with 4 pole pairs, what is f_elec, and roughly what f_sw would you expect?

## My notes


## Sources
- onsemi UJ4SC075009B7S/D Rev. 2, Typical Performance – Dynamic (Notes 4 and 5: the energies include the RC snubber).
- Rigid-board exercise write-up, section 4.6 (iteration table).
