---
tags: [concept, protection, power-stage]
status: seed
---
# Fault Latch

## The idea
A **latch** is a circuit that remembers: once a fault turns the power stage off, it **stays off** until firmware
deliberately turns it back on, even after the fault signal itself has gone away.

**Why the fault signal goes away by itself.** An overcurrent comparator trips, the gate drivers switch off, the current
decays, and the comparator releases. Without a latch the drivers come straight back on into the same short circuit,
trip again, and so on: a "hiccup" that stresses the switches thousands of times a second. A latch turns that into one
trip, then silence until someone looks.

The same idea appears inside MCUs: the STM32 break input clears MOE and only firmware sets it again
([[Break Input and Safe State]]); C2000 trip zones in **one-shot** mode stay tripped until firmware clears them
([[Hardware Overcurrent Trip]]). C2000 **cycle-by-cycle** trips are the non-latching kind, used for current limiting,
not for protection from a short.

**The MONK carrier's latch** (one per inverter):

```
fault line (PS_nFAULT) ──┐
                         AND ──► /CLR ┐
module reset (nXRS) ─────┘            │   74LVC1G74
                                 D = 1 ┤   D flip-flop ── Q ──┐
DRV_DIS ─────────────────────────► CLK ┘                      AND ──► ENA of the 3 drivers
DRV_DIS ──► inverter ─────────────────────────────────────────┘
```

| Event | What happens |
|---|---|
| Fault (line low) or module reset | /CLR low: Q = 0, ENA = 0, all six gates off |
| Fault clears | Still off: Q stays 0 |
| Firmware sets DRV_DIS = 1 | Rising edge clocks D = 1 into Q (only if /CLR is high, i.e. no fault); ENA still 0 because DRV_DIS = 1 |
| Firmware clears DRV_DIS = 0 | ENA = Q AND NOT DRV_DIS = 1: drivers run |
| Re-arm while the fault is still present | /CLR held low, Q can't set: stays off |

**Words:** a **D flip-flop** copies its D input to Q on a clock rising edge; **/CLR** (active-low clear) forces Q to 0
whatever the clock does. An **active-low** signal (the "n" or "/" in its name) means "asserted when low", so a broken
wire or a missing pull-up reads as a fault: the safe direction.

## Why it matters
- **No restart by accident.** A fault can't clear itself and restart the bridge; a person or firmware decides.
- **Works without the MCU.** It acts during reset, boot, a crash or a halted debugger, and for any module on the
  carrier, whether or not its timer has a break input.
- **The gate driver's own enable doesn't latch:** NCV51563 ENA low turns both outputs off, but they resume when the pin
  returns (NCV51563/D Rev 1 p. 3 note 3). The latch supplies the memory.
- Firmware should also read the fault line, so it knows *why* it is off, and log it before re-arming.

## In our designs
- **Carrier CR-04 = module MN-19 (approved):** one latch per inverter, cleared by the fault line (wired-OR of the
  overcurrent comparators and the NCV51563 faults, open-drain, pulled up) or by nXRS, re-armed by DRV_DIS / DRV2_DIS set
  then cleared. Parts: 74LVC1G74 + a 2-input AND + an inverter (or one 74LVC1G97), about $0.50 per inverter (DigiKey
  2026-11-17). No FAULT_CLR pad needed.
- **Required by the STM32N6 VFBGA178:** its PA2 (an inverter-2 PWM ball) is toggled by the boot ROM's serial-boot UART.
  The latch, cleared by reset and armed only by firmware, keeps the drivers off through boot (MN-18b). The 178's
  inverter 2 runs on TIM3/TIM5, which have no break input, so the latch is its hardware protection.
- The module still reads the fault line: N6 TIM1_BKIN (and TIM8_BKIN on the VFBGA264), GPIO on the 178, trip zone on
  the F28.
- **MONK-TMS570:** many N2HET pins default to pull-up during reset, and GIOA[5] / pin 55 are the N2HET PWM-disable
  inputs to route to the carrier's hardware trip (TMS570 scope, carrier notes). The latch holding ENA low covers that
  reset window too.
- Lab 2 (break input, re-arm only after a UART "clear fault") practises the same habit in firmware.

## Check yourself
- Walk the table: fault, fault clears, firmware clears DRV_DIS without setting it first. Do the drivers run? Why?
- Why is the clock an edge (DRV_DIS rising) rather than a level?
- Why include nXRS in /CLR, when firmware will set DRV_DIS anyway?
- A comparator that releases 2 µs after tripping: sketch the gate signals with and without the latch.

## My notes


## Sources
- MONK Motor Carrier, *Scope and Decisions* v0.2: 4.2 (circuit, parts), CR-04.
- MONK-STM32N6 (VFBGA178) Scope and Differences: MN-19, MN-18b; Section 11 (superseded expander latch, for reference).
- MONK-TMS570LS3137 Scope and Differences, carrier notes (N2HET reset pull-ups, PWM-disable inputs).
- onsemi NCV51563/D Rev 1 p. 3 note 3 (ENA not latching), via the carrier's datasheet facts.
- D flip-flop clear-over-clock behaviour: general practice, not checked against the 74LVC1G74 datasheet.
