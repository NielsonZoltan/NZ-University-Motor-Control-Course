---
tags: [concept, power-stage, thermal, pcb]
status: seed
---
# PCB Cooling for SMD Power Packages

## The idea
A surface-mount (SMD) power package like the D2PAK (TO-263) has no heatsink bolt. Its heat goes out through the
drain tab into the PCB copper, then into the air. That path is the R_θCA in [[Thermal Resistance]], and on a PCB it's
**tens of °C/W**, against well under 1 °C/W inside the package. Your layout sets it.

Infineon measured it (AN-2021-02). Their temperature rise is case minus ambient at a known power, so
$R_{\theta CA} = \Delta T / P$:

| Layout (4 layers, 1 oz, 0.4 mm vias) | Drain copper | R_θCA |
|---|---|---|
| Few vias (8×4) | 67 mm² | ≈ 50 °C/W |
| Many vias (16×8) | 310 mm² | ≈ 35 °C/W |

**Rules to memorise:**
- **Copper area connected to the drain tab matters most.** Above about 200 mm² (3× the pad area), extra layers and
  thicker copper barely help.
- **Vias carry heat down to the inner layers.** Without them the inner layers sit idle, so a 10-layer board with few
  vias performs like a 2-layer one. Infineon found 0.4 mm vias beat both 0.3 mm (too little copper) and 0.5 mm (too
  much air in the hole).
- **Solder mask over the thermal copper costs about 4 °C/W.** Leave the pour exposed if you can.
- **Layers and copper weight help only when the copper area is small.** Adding layers helps more than thicker copper.
- **Small clip-on heatsinks gave only about 10 °C** in their tests, and only paid off below about 182 mm² of copper.
  Big gains need a real heatsink on the tab or a dedicated pad.
- **R_θCA depends on the package and board, not the die,** so data measured on one D2PAK part carries over to another.

## Why it matters
It's usually the biggest resistance in the chain, so it decides the board's power rating
([[Package-Limited Power]]). It's also a layout decision, made long before anything gets hot.

## In our designs
Rigid board: 10-layer, solder mask on, via count still to be checked against the PCB file. Assuming few vias, about
50 °C/W, about 3 W per FET, about 5.8 kW. Opening the mask and adding a full via field moves it toward 35 °C/W and
about 6.9 kW.

## Check yourself
- Why doesn't a 10-layer board automatically cool better than a 4-layer one?
- Name three layout changes that lower R_θCA, from most to least effective.
- Infineon's test part was a 1700 V FET and ours is 750 V. Why is their R_θCA still usable?

## My notes


## Sources
- Infineon AN-2021-02 V2.0 (2021-05-03), *Thermal measurement for D2PAK on PCB*: Tables 7–8, 11, 14, 15; Conclusions
  1–6. NZ Datasheets store: Power Stage.
