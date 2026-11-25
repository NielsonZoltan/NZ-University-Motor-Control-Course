---
tags: [concept, power-stage, thermal]
status: seed
---
# Package-Limited Power

## The idea
Two different powers flow through a FET:
- **Power handled** is what flows through it to the motor: $V_{DC} \times I$. You want this large.
- **Power dissipated** is what's lost as heat in it: [[Conduction Loss]] + [[Switching Loss]]. You want this small.

The dissipated power is a tiny fraction (well under 1% in a good SiC stage), but the package can only shed a few watts
of it. That small number is what limits the large one:

$$\text{heat path } (R_\theta) \;\rightarrow\; P_{\text{diss,max}} \;\rightarrow\; I_{\max} \;\rightarrow\; P_{\text{handled}}$$

**Rules to memorise:**
- **Multiplying the maximum voltage by the maximum current doesn't give a power rating.** It skips the thermal steps.
  The rigid board's 500 V × 100 A = 50 kW became about 5–6 kW once heat was counted.
- **High efficiency doesn't mean no thermal limit.** At 99.7% efficient, the rigid board still overheats above
  about 6 kW, because each FET's few watts have nowhere to go.
- **Check every limit and take the lowest.** That means thermal (R_θ), the current rating I_D (often limited by the
  bond wires), the voltage rating, and the PCB copper. On the rigid board the thermal limit sits far below the others.
- **Order of work:** thermal limit per FET → current per FET → current per phase → board power. Do the simple version
  first (conduction only, case at 25 °C), then add realism and compare.
- **Power goes as the square root of cooling:** $P_{\text{board}} \propto I \propto \sqrt{P_{\text{diss}}}$.

## Why it matters
It's the honest answer to "how much power can this board do?", and it shows where to spend effort: on the
biggest thermal resistance.

## In our designs
Rigid board (6 × UJ4SC075009B7S, 270 V bus, PCB-only cooling):

| Case | Board power |
|---|---|
| Naive V_max × I_max | 50 kW |
| Few vias, T_J 175 °C, conduction only | 5.8 kW |
| Same + 20 kHz switching | 5.1 kW |
| Many vias | 6.9 kW |

Full working: `Motor-Control/FET-Power-Exercise/fet_max_power.pdf`.

## Check yourself
- Explain to someone why "500 V × 100 A" isn't the board's rating, in two sentences.
- Which single change to the rigid board would raise its power the most, and why?
- Why does 43% more allowed heat give only about 20% more power?

## My notes


## Sources
- Mik's learning exercise, 2026-11-19 (hint: "max dissipation power for the package").
- Rigid-board exercise write-up, sections 1 and 5.
