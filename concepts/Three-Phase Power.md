---
tags: [concept, power-stage]
status: seed
---
# Three-Phase Power

## The idea
The real power a three-phase inverter delivers in the balanced, sinusoidal approximation:

$$P = \sqrt3\; V_{LL,\text{rms}}\; I_{L,\text{rms}}\; \cos\varphi$$

- $V_{LL}$ is the **line-to-line** voltage, between two motor terminals. For a Y-connected motor,
  $V_{LL} = \sqrt3\,V_{\text{phase}}$ (see [[Y and Delta Windings]]).
- $I_L$ is the current in a motor lead. In a delta connection, the lead current is $\sqrt3$ times the winding current.
- For sinusoidal waveforms, $\cos\varphi$ is the **power factor**, where φ is the displacement between phase voltage
  and current.

**Rules to memorise:**
- **Real power (W) vs apparent power (VA):** for balanced sine waves, apparent power is
  $S = \sqrt3\,V_{LL,\text{rms}} I_{L,\text{rms}}$ and real power is $S\cos\varphi$.
- **The bus voltage limits the output voltage.** At the linear [[Space Vector Modulation]] limit, the fundamental
  line-to-line peak reaches the DC bus voltage, so $V_{LL,\text{rms,max}} = V_{DC}/\sqrt2$. Plain sine PWM gets
  about 87% of that.
- **Shortcut at the linear SVPWM voltage limit:** $P \approx \sqrt{3/2}\;V_{DC}\;I_{L,\text{rms}}\cos\varphi$.
- **Two conversions you'll use constantly:** for a sine wave, $\text{rms} = \text{peak}/\sqrt2$. And
  $I_{\text{ph}} \approx \sqrt2\,I_{\text{FET}}$ in an [[Inverter Leg]] (see [[Conduction Loss]]).
- **Sanity check on the DC side:** with nearly steady bus voltage, $P_{DC} = V_{DC}\,I_{DC,\text{avg}}$, which should
  be close to the AC power ÷ efficiency.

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
