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
- **R_DS(on) rises with temperature, so use the hot value.** For AIMBG120R080M1 at 20 V gate drive and 10 A, the
  typical value rises from 80 mΩ at 25 °C to 159 mΩ at 175 °C.
- **Interpolate only between neighbouring points:**
  $R(T) = R_1 + (R_2 - R_1)\frac{T - T_1}{T_2 - T_1}$. The curve isn't a straight line. On that FET the slope
  goes from 0.43 to 0.63 mΩ/°C. Check the datasheet's R_DS(on)-vs-temperature figure.
- **The loss and the temperature depend on each other.** Hotter means more resistance, which means more loss, which
  means hotter still. Iterate: guess T_J, compute the loss, compute T_J, and repeat until the estimate converges.
- **Worst case:** use the specified hot maximum when available. Applying the 25 °C max/typ ratio to the hot typical
  value is an estimate and needs separate validation for a design limit.
- **Current goes as the square root of the allowed heat:** $I = \sqrt{P/R}$. Twice the cooling buys only √2 ≈ 1.41×
  the current.
- **In an [[Inverter Leg]], the two FETs take turns carrying the phase current,** so each carries about half its
  heating: $I_{\text{FET,rms}}^2 \approx \tfrac12 I_{\text{ph,rms}}^2$, which gives
  $I_{\text{ph,rms}} \approx \sqrt2\, I_{\text{FET,rms}}$. This holds over a full electrical cycle of a sine-driven leg, by
  symmetry. **It fails at stall or very low speed**, where one FET can carry most of the current: use that FET's own
  waveform there.
- **Parallel FETs:** n devices sharing the current each carry I/n, so each one's loss drops by n².

## Why it matters
At motor-drive frequencies it's usually the biggest loss, and it's the step that turns allowed heat into allowed
current ([[Package-Limited Power]]).

## In our designs
Example board (D2PAK SiC FETs, PCB-only cooling): about 2.6 W allowed per FET. That gives $\sqrt{2.64/0.159} = 4.1$ A rms
per FET, or 5.8 A rms per phase. Worked in full in `labs/fet-power-exercise/`.

## Check yourself
- Why must you use R_DS(on) at the hot temperature and not the 80 mΩ headline figure?
- A FET may dissipate 4 W instead of 3 W. By what percentage does its allowed current rise?
- Two identical FETs in parallel carry 30 A between them. What is each one's loss compared with a single FET carrying 30 A?

## My notes


## Sources
- Infineon AIMBG120R080M1 datasheet Rev. 1.30 (2026-02-19), Table 4 (R_DS(on) at V_GS = 20 V, I_D = 10 A, at 25/100/175 °C).
