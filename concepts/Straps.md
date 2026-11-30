---
tags: [concept, hardware, power-stage]
status: seed
---
# Straps

## The idea
A **strap** (also "strapping pin", "configuration pin", "bootstrap pin") is a pin whose level, set by a resistor or a
tie to a rail, tells a chip which **mode** to use. It's configuration in hardware: no firmware, no register write.

```
 +3V3                       +3V3
   │                          │
  [10k]  pull-up = mode 1    chip pin ── read at reset
   │                          │
 chip pin                   [10k]  pull-down = mode 0
                              │
                             GND
```

Two kinds:
- **Sampled at reset:** the chip reads the pin once as it comes out of reset (or power-up) and latches the mode. Later
  changes are ignored until the next reset. Boot-mode pins work this way. Often the pin becomes an ordinary I/O
  afterwards, so the strap resistor must be weak enough not to fight whatever drives it later.
- **Static, read continuously:** the pin is a mode input all the time, usually filtered so noise can't flip it.

Don't confuse it with the [[Bootstrap Supply]]: same word root ("pull yourself up by your bootstraps"), different thing.

**Design rules** (general practice, not checked against a source):
- The resistor must win against the chip's internal pull and any leakage, but lose against a driver if the pin is
  shared (typically a few kΩ to tens of kΩ).
- Only **one** side sets a strap. Two boards that each pull the same pin (one up, one down) give a mid-level voltage:
  an undefined mode.
- Write down every strap and its value in the schematic notes and the firmware notes: they are invisible in code.

## Why it matters
- A wrong or missing strap fails quietly: the board boots in the wrong mode, an Ethernet port comes up in the wrong
  interface, a gate driver ignores half its inputs.
- **Reset-time defaults are straps too.** If an MCU pin floats or pulls up during reset and it drives a gate, a strap
  resistor on the carrier is what keeps the FET off.

## In our designs
| Strap | Where | Levels | Source |
|---|---|---|---|
| **ANB** | NCV51563 gate drivers (carrier) | Low (10–47 k pull-down) = dual input, 6-wire; high = single input, 3-wire. ~3.3 ms internal filter: static | CR-03; NCV51563/D Rev 1 p. 22. See [[Gate Driver Inputs - 3-Wire vs 6-Wire]] |
| **MOD_ID** | Pad 89 → the carrier's TSN switch CPU port | Carrier pull-down = RMII (F28, N6 VFBGA178, which leave it floating); N6 VFBGA264 pulls it up on the module = RGMII | Carrier 4.4; N6 scope (switch control pads, MN-17) |
| **BOOT0** | Pad 116; N6 boot ball / F28 GPIO84 | N6: module 10 k pull-down = flash boot, jumper to +3V3 = serial boot. F28 build: carrier 10 k pull-up fitted, jumper to GND = SCI boot | CR-06 = MN-21 |
| **BOOT1** | N6 PA6, module only | Pull-down, never reaches the carrier, so a carrier can't select development boot | MN-21, MN-06 |
| **DT** | NCV51563 | A resistor value, not a level: t_DT = 10 ns × RDT (kΩ) | CR-02; NCV51563/D Rev 1 p. 25 |

- **A conflicting-strap example:** an N6 module on a carrier built for the F28 puts the carrier's 10 k pull-up against
  the module's 10 k pull-down on BOOT0: about 1.65 V, neither high nor low; it may start the serial bootloader
  (harmless). That's why the carrier silk marks the build (MN-21, CR-05/CR-06).
- **Firmware reads a strap too:** the carrier's build (F28 or N6 ADC dividers) is fixed by parts, so firmware should read
  MOD_ID at start-up and refuse ADC-based control on the wrong build (carrier 4.3).
- **MONK-TMS570:** many N2HET pins default to pull-up during reset, so gate-drive and enable signals need **external
  pull-downs on the carrier** (TMS570 scope, carrier notes). Same idea: a resistor decides the state while software
  can't.

## Check yourself
- Why does ANB need a ~3.3 ms filter, and what would happen if you toggled it during PWM?
- The F28 leaves MOD_ID floating. What would go wrong if the carrier had no pull-down?
- A pin is a strap at reset and an LED driver afterwards. What limits the strap resistor's value each way?
- Which straps on our carrier change between the F28 build and the N6 build?

## My notes


## Sources
- MONK Motor Carrier, *Scope and Decisions* v0.2: 4.1, 4.3, 4.4, CR-02, CR-03, CR-05, CR-06.
- onsemi NCV51563/D Rev 1 p. 22, p. 25 (ANB, DT), via the carrier's datasheet facts.
- MONK-STM32N6 (VFBGA178) Scope and Differences: MN-06, MN-17, MN-21; module pad table (MOD_ID).
- MONK-TMS570LS3137 Scope and Differences, carrier notes.
- Strap resistor sizing and the two kinds: general practice, not checked against a source.
