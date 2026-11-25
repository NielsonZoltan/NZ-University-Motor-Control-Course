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
- **The biggest resistance in the chain sets the limit.** The ΔT splits across the resistances like voltage across a
  divider.
- **The datasheet's P_tot is an idealised number.** It assumes the case is held at 25 °C (a perfect heatsink, so
  R_θCA = 0): $P_{tot} = (T_{J,\max} - 25)/R_{\theta JC}$. No real board achieves it.
- **T_C isn't a datasheet value.** It's set by your board and cooling.
- **Use the max R_θJC, not the typical.** Design for the worst part you might receive.
- **Rth, R_θJC, R_th(j-c) and R_thJC are the same quantity.** Different notations, same number.
- **Look-alike ratings are different things.** R_θJA is the whole path to air, so it depends on the board. Z_th is
  transient thermal impedance, for short pulses, usually a graph. For steady running, use R_θ.
- **Heat builds up until heat out equals heat in.** That's steady state. The maximum current is the one whose
  steady-state T_J just reaches the limit.

## Why it matters
It's the step that turns a package into a power rating. See [[Package-Limited Power]].

## In our designs
For the rigid board's UJ4SC075009B7S (D2PAK-7L), R_θJC = 0.40 °C/W max (P_tot = 150/0.40 = 375 W). On PCB copper
alone, R_θCA ≈ 50 °C/W ([[PCB Cooling for SMD Power Packages]]). The board side is about 100× the package side, so
each FET can shed only about 3 W at T_J = 175 °C.

## Check yourself
- Work out the rigid FET's P_tot from T_J,max and R_θJC. What case temperature does that assume?
- If R_θCA doubles, roughly what happens to P_max? And to the current? (Hint: [[Conduction Loss]].)
- Why does using the typical R_θJC overstate the rating?

## My notes


## Sources
- onsemi UJ4SC075009B7S/D Rev. 2 (Apr 2025), Maximum Ratings and Thermal Characteristics. NZ Datasheets store: Power Stage.
- Rigid-board exercise write-up: `Motor-Control/FET-Power-Exercise/fet_max_power.pdf` (Landon, 2026-11-20).
