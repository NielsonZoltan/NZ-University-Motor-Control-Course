---
tags: [concept, power-stage, thermal]
status: seed
---
# Thermal Resistance

## The idea
Heat flowing out of a chip behaves like current flowing through resistors. This is "thermal Ohm's law":

| Electrical             | Thermal                        |
| ---------------------- | ------------------------------ |
| voltage difference (V) | temperature difference ΔT (°C) |
| current (A)            | heat flow, i.e. power P (W)    |
| resistance (Ω)         | thermal resistance R_θ (°C/W)  |
|                        |                                |

$$\Delta T = P \cdot R_\theta$$

Heat leaves the chip (junction, J) through a chain of resistances in series: into the case (C), then through the board
or heatsink, then to the room air (ambient, A). Series resistances add:

```
T_J ──[R_θJC]── T_C ──[R_θCA]── T_A
chip           case            air
```

$$T_J = T_A + P\,(R_{\theta JC} + R_{\theta CA}) \qquad\Longrightarrow\qquad P_{\max} = \frac{T_{J,\max} - T_A}{R_{\theta JC} + R_{\theta CA}}$$

**Rules to memorise:**
- **The biggest resistance in the chain causes the largest temperature rise.** The sum of the rises sets the
  junction-to-ambient rise.
- **A P_tot rating at T_C = 25 °C assumes the case is held at 25 °C.**
  Then $P_{tot} = (T_{J,\max} - 25\,^\circ\mathrm C)/R_{\theta JC}$. Include the case-to-ambient path for a board estimate.
- **Your actual T_C depends on ambient temperature, dissipation and cooling.** The datasheet's T_C is a rating condition.
- **Use the max R_θJC, not the typical.** Design for the worst part you might receive.
- **JC and j-c both mean junction to case.** If you see Rth without a suffix, check which points it connects.
- **Look-alike ratings are different things.** R_θJA is the whole path to air, so it depends on the board. Z_th is
  transient thermal impedance, for short pulses, usually a graph. For steady running, use R_θ.
- **Heat builds up until heat out equals heat in.** That's steady state. The maximum current is the one whose
  steady-state T_J just reaches the limit.

## Why it matters
It's the step that turns a package into a power rating. See [[Package-Limited Power]].

## In our designs
Example: the AIMBG120R080M1 (7-pin D2PAK) has R_θJC = 0.89 °C/W max (P_tot = 150/0.89 = 168 W). On PCB copper
alone, R_θCA ≈ 50 °C/W ([[PCB Cooling for SMD Power Packages]]). The board side is over 50× the package side, so
each FET can shed only about 2.6 W at T_J = 175 °C and 40 °C ambient.

## Check yourself
- Work out that FET's P_tot from T_J,max and R_θJC. What case temperature does that assume?
- If R_θCA doubles, roughly what happens to P_max? And to the current? (Hint: [[Conduction Loss]].)
- Why does using the typical R_θJC overstate the rating?

## My notes


## Sources
- Worked exercise: `labs/fet-power-exercise/fet_max_power.pdf` (Landon Dahle).
- Infineon AIMBG120R080M1 datasheet Rev. 1.30 (2026-02-19), Tables 1 and 2.
