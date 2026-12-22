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
- **Reset-time defaults are straps too.** If an MCU pin floats or pulls up during reset and it drives a gate, an
  external resistor is what keeps the FET off.

## In our designs
| Strap | Where | Levels | Source |
|---|---|---|---|
| **ANB** | NCV51563 gate driver | Low (10–47 k pull-down) = dual input, 6-wire; high = single input, 3-wire. ~3.3 ms internal filter: static | NCV51563/D Rev 1 p. 22. See [[Gate Driver Inputs - 3-Wire vs 6-Wire]] |
| **Interface select** | Ethernet switch or PHY | Pull-up or pull-down picks RMII or RGMII | The part's datasheet |
| **BOOT0** | STM32 | Low = boot from flash, high = serial bootloader | The part's reference manual |
| **DT** | NCV51563 | A resistor value, not a level: t_DT = 10 ns × RDT (kΩ) | NCV51563/D Rev 1 p. 25 |

- **A conflicting-strap example:** a module pulls BOOT0 down with 10 k, and the board it's soldered to pulls it up with 10 k.
  The pin sits at about 1.65 V, neither high nor low, and the MCU may start its serial bootloader. Decide which side owns
  each strap, and mark board variants on the silkscreen.
- **Firmware can read a strap too:** if parts fitted on a board change how a signal is scaled, give the variant an ID pin, and
  have firmware refuse to run control on the wrong one.
- **Pull-ups during reset:** some MCUs pull many pins up while in reset, so gate-drive and enable signals need **external
  pull-downs**. A resistor decides the state while software can't.

## Check yourself
- Why does ANB need a ~3.3 ms filter, and what would happen if you toggled it during PWM?
- An MCU module leaves an interface-select pin floating. What goes wrong if the carrier has no resistor on it?
- A pin is a strap at reset and an LED driver afterwards. What limits the strap resistor's value each way?
- Two boards both pull BOOT0. How do you decide which one owns the strap?

## My notes


## Sources
- onsemi NCV51563/D Rev 1 p. 22, p. 25 (ANB, DT).
- Strap resistor sizing and the two kinds: general practice, not checked against a source.
