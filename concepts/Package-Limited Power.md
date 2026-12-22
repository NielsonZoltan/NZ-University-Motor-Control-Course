---
tags: [concept, power-stage, thermal]
status: seed
---
# Package-Limited Power

## The idea
The inverter takes power from the DC bus and sends most of it to the motor:
- **DC input power** is $V_{DC} \times I_{DC,\mathrm{avg}}$ when the bus voltage is nearly constant. Use the average DC bus current here.
- **Motor electrical power** is input power minus inverter losses. For the balanced sinusoidal case below, calculate it
  from fundamental line-to-line RMS voltage, RMS motor lead current and power factor.
- **Power dissipated by each FET** is heat from [[Conduction Loss]] and [[Switching Loss]].

The dissipated power is a tiny fraction (well under 1% in a good SiC stage), but the package can only shed a few watts
of it. That small number is what limits the large one:

$$\text{heat path } (R_\theta) \;\rightarrow\; P_{\text{diss,max}} \;\rightarrow\; I_{\max} \;\rightarrow\; P_{\text{handled}}$$

**Rules to memorise:**
- **Multiplying the maximum voltage by the maximum current doesn't give a power rating.** It skips the thermal steps.
  In the example below, 600 V × 30 A = 18 kW became about 4 kW once heat was counted.
- **High efficiency doesn't mean no thermal limit.** At 99.6% efficient, the example board still overheats above
  about 4 kW, because each FET's few watts have nowhere to go.
- **Check every limit and take the lowest.** That means thermal (R_θ), the current rating I_D (often limited by the
  bond wires), the voltage rating, and the PCB copper. On the example board the thermal limit sits far below the others.
- **Order of work:** thermal limit per FET → current per FET → current per phase → board power. Do the simple version
  first (conduction only, case at 25 °C), then add realism and compare.
- **Power goes as the square root of allowed dissipation** at fixed output voltage and power factor, when conduction
  loss dominates and R_DS(on) is taken at a fixed temperature: $P_{\text{board}} \propto I \propto \sqrt{P_{\text{diss}}}$.

## Why it matters
It's the honest answer to "how much power can this board do?", and it shows where to spend effort: on the
biggest thermal resistance.

## In our designs
Example board (6 × AIMBG120R080M1, 600 V bus, 40 °C ambient, PCB-only cooling):

| Case | Board power |
|---|---|
| Naive V × I | 18 kW |
| Few vias, T_J 175 °C, conduction only | 4.2 kW |
| Same + 30 kHz switching | 3.7 kW |
| Many vias, conduction only | 5.1 kW |

Full working: `labs/fet-power-exercise/fet_max_power.pdf`.

## Check yourself
- Explain to someone why "600 V × 30 A" isn't the board's rating, in two sentences.
- Which single change to the example board would raise its power the most, and why?
- Why does 43% more allowed heat give only about 19% more power?

## My notes


## Sources
- Worked exercise: `labs/fet-power-exercise/`, sections 1 and 5.
