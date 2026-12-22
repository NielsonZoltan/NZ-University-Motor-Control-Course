---
tags: [concept, power-stage]
status: seed
---
# Three-Phase Power

## The idea
The real power a 3-phase inverter delivers to a balanced motor:

$$P = \sqrt3\; V_{LL,\text{rms}}\; I_{\text{ph,rms}}\; \cos\varphi$$

- $V_{LL}$ is the **line-to-line** voltage, between two motor terminals. For a Y-connected motor,
  $V_{LL} = \sqrt3\,V_{\text{phase}}$ (see [[Y and Delta Windings]]).
- $\cos\varphi$ is the **power factor**. φ is the angle between the voltage and current waveforms.

**Rules to memorise:**
- **Real power (W) vs apparent power (VA):** apparent power is just V × I. Real power, the part that does work, is
  apparent power × cos φ. Motors typically run at cos φ ≈ 0.85–0.95.
- **The bus voltage limits the output voltage.** With [[Space Vector Modulation]], the peak line-to-line voltage can
  reach the full DC bus, so $V_{LL,\text{rms,max}} = V_{DC}/\sqrt2$. Plain sine PWM gets only about 87% of that.
- **Shortcut (the maximum, with SVPWM at full modulation):** $P = \sqrt{3/2}\;V_{DC}\;I_{\text{ph,rms}}\cos\varphi \approx 1.22\,V_{DC}\,I_{\text{ph,rms}}\cos\varphi$.
- **Two conversions you'll use constantly:** for a sine wave, $\text{rms} = \text{peak}/\sqrt2$. And
  $I_{\text{ph}} \approx \sqrt2\,I_{\text{FET}}$ in an [[Inverter Leg]] (see [[Conduction Loss]]).
- **Sanity check on the DC side:** $P_{DC} = V_{DC}\,I_{DC}$, which should be close to the AC power ÷ efficiency.

## Why it matters
It's the last step from "current a FET can carry" to "kW the board delivers" ([[Package-Limited Power]]).

## In our designs
Example, 600 V bus: $V_{LL,\text{rms}} = 424.3$ V, so $P = 734.8\text{ V} \times I_{\text{ph,rms}}$ at cos φ = 1.
At 5.77 A rms that's 4.2 kW. At a power factor of 0.9 it would be 3.8 kW.

## Check yourself
- Why is it √3 and not 3?
- What's the most line-to-line rms voltage a 600 V bus can give the motor, and why?
- A motor draws 6 A rms per phase at 400 V line-to-line, with cos φ = 0.85. What are the real and apparent powers?

## My notes


## Sources
- Worked exercise: `labs/fet-power-exercise/`, section 4 (step 0e).
