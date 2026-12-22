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

**A small external latch** (one per inverter):

```
fault line (nFAULT) ─────┐
                         AND ──► /CLR ┐
MCU reset (nRESET) ──────┘            │   74LVC1G74
                                 D = 1 ┤   D flip-flop ── Q ──┐
DRV_DIS ─────────────────────────► CLK ┘                      AND ──► ENA of the 3 drivers
DRV_DIS ──► inverter ─────────────────────────────────────────┘
```

| Event | What happens |
|---|---|
| Fault (line low) or MCU reset | /CLR low: Q = 0, ENA = 0, all six gates off |
| Fault clears | Still off: Q stays 0 |
| Firmware sets DRV_DIS = 1 | Rising edge clocks D = 1 into Q (only if /CLR is high, i.e. no fault); ENA still 0 because DRV_DIS = 1 |
| Firmware clears DRV_DIS = 0 | ENA = Q AND NOT DRV_DIS = 1: drivers run |
| Re-arm while the fault is still present | /CLR held low, Q can't set: stays off |

**Words:** a **D flip-flop** copies its D input to Q on a clock rising edge; **/CLR** (active-low clear) forces Q to 0
whatever the clock does while the asynchronous set input is inactive. An **active-low** signal (the "n" or "/" in
its name) asserts when low. A break in an open-drain fault wire can leave the receiver at its pulled-up, inactive
level. Fault-wire continuity needs its own check if the design requires it.

## Why it matters
- **No restart by accident.** A fault can't clear itself and restart the bridge; a person or firmware decides.
- **Works without the MCU.** It acts during reset, boot, a crash or a halted debugger, and whether or not the
  timer has a break input.
- **The gate driver's own enable doesn't latch:** NCV51563 ENA low turns both outputs off, but they resume when the pin
  returns (NCV51563/D Rev 1 p. 3 note 3). The latch supplies the memory.
- Firmware should also read the fault line, so it knows *why* it is off, and log it before re-arming.

## In our designs
- **One latch per inverter**, cleared by the fault line (wired-OR of the overcurrent comparators and the gate drivers' fault
  outputs, open-drain, pulled up) or by reset, and re-armed by setting then clearing the disable line. A small flip-flop
  such as a 74LVC1G74, a 2-input AND and an inverter are enough.
- **It matters most when a general-purpose timer drives the inverter.** Those have no break input, so the latch is the
  hardware protection.
- **It covers boot too.** A boot ROM may toggle a pin you use for PWM, and some MCUs pull pins up during reset. The latch,
  cleared by reset and armed only by firmware, keeps the drivers off through both.
- The MCU still reads the fault line: a break input, a trip zone or a GPIO.
- Lab 2 (break input, re-arm only after a UART "clear fault") practises the same habit in firmware.

## Check yourself
- Walk the table: fault, fault clears, firmware clears DRV_DIS without setting it first. Do the drivers run? Why?
- Why is the clock an edge (DRV_DIS rising) rather than a level?
- Why include nRESET in /CLR, when firmware will set DRV_DIS anyway?
- A comparator that releases 2 µs after tripping: sketch the gate signals with and without the latch.

## My notes


## Sources
- onsemi NCV51563/D Rev 1 p. 3 note 3 (ENA not latching).
- D flip-flop clear-over-clock behaviour: general practice, not checked against the 74LVC1G74 datasheet.
