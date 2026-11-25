---
tags: [concept, power-stage, thermal]
status: seed
---
# Conduction Loss

## The idea
While a MOSFET (or SiC FET) is on, it acts like a small resistor, R_DS(on). Current through it makes heat:

$$P_{\text{cond}} = I_{\text{rms}}^2 \cdot R_{DS(on)}(T_J)$$

Power formulas to have on reflex: $P = VI = I^2R = V^2/R$, from $V = IR$.

**Rules to memorise:**
- **Use rms current.** Heat goes as I², and rms is the current that heats the same as an equal DC current.
- **R_DS(on) rises with temperature, so use the hot value.** The rigid board's FET goes from 9 mΩ at 25 °C to
  19.4 mΩ at 175 °C, more than double.
- **Interpolate only between neighbouring points:**
  $R(T) = R_1 + (R_2 - R_1)\frac{T - T_1}{T_2 - T_1}$. The curve isn't a straight line. On the rigid FET the slope
  goes from 0.058 to 0.092 mΩ/°C. Check the datasheet's R_DS(on)-vs-temperature figure.
- **The loss and the temperature depend on each other.** Hotter means more resistance, which means more loss, which
  means hotter still. Iterate: guess T_J, compute the loss, compute T_J, repeat. It settles in 2 or 3 rounds.
- **Worst case:** if the datasheet gives a max only at 25 °C, scale the hot typical value by the same max/typ ratio.
- **Current goes as the square root of the allowed heat:** $I = \sqrt{P/R}$. Twice the cooling buys only √2 ≈ 1.41×
  the current.
- **In an [[Inverter Leg]], the two FETs take turns carrying the phase current,** so each carries about half its
  heating: $I_{\text{FET,rms}}^2 \approx \tfrac12 I_{\text{ph,rms}}^2$, which gives
  $I_{\text{ph,rms}} \approx \sqrt2\, I_{\text{FET,rms}}$.
- **Parallel FETs:** n devices sharing the current each carry I/n, so each one's loss drops by n².

## Why it matters
At motor-drive frequencies it's usually the biggest loss, and it's the step that turns allowed heat into allowed
current ([[Package-Limited Power]]).

## In our designs
Rigid board, PCB-only cooling: about 3 W allowed per FET. That gives $\sqrt{2.97/0.0194} = 12.4$ A rms per FET, or
17.5 A rms per phase.

## Check yourself
- Why must you use R_DS(on) at the hot temperature and not the 9 mΩ headline figure?
- A FET may dissipate 4 W instead of 3 W. By what percentage does its allowed current rise?
- Two identical FETs in parallel carry 30 A between them. What is each one's loss compared with a single FET carrying 30 A?

## My notes


## Sources
- onsemi UJ4SC075009B7S/D Rev. 2, Electrical Characteristics (R_DS(on) at V_GS = 12 V, I_D = 70 A, at 25/125/175 °C).
- Rigid-board exercise write-up, section 4 (step by step).
