---
tags: [concept, power-stage, pwm]
status: seed
---
# Gate Driver Inputs - 3-Wire vs 6-Wire

## The idea
How many PWM wires the MCU sends to the [[Gate Drivers|gate drivers]] of one 3-phase inverter.

| | **6-wire** (dual input) | **3-wire** (single input) |
|---|---|---|
| Wires per leg | 2: one for the high switch, one for the low | 1: the driver makes the low-side signal |
| Who makes the complement | MCU timer ([[Complementary PWM]]) | Driver |
| Who makes [[Dead Time]] | MCU timer (driver may enforce a minimum) | Driver |
| Both switches off on one leg | Yes: drive both inputs low | No: only by the driver's enable pin |
| Timers that can drive it | Advanced timers, or GP channels in pairs | Any timer with 3 PWM channels |

**One leg on the carrier's NCV51563** (one driver per leg):

```
            ┌──────── NCV51563 ────────┐
 PWM_xH ───►│ INA                 OUTA │──► high-side gate
 PWM_xL ───►│ INB                 OUTB │──► low-side gate
 ANB ──┬───►│ ANB  (low = dual input)  │
      [R] 10–47 k to GND             │
 ENA ──────►│ ENA  (low = both off)    │
 DT ──[RDT]─│ DT   t_DT = 10 ns × RDT(kΩ)
            └──────────────────────────┘
```

- **ANB low:** dual input, INA → OUTA, INB → OUTB (6-wire).
- **ANB high:** single input, OUTA and OUTB complementary from INA alone, INB ignored (3-wire).
- Either way the DT resistor sets a hardware **minimum** dead time: the driver only adds dead time if the inputs' own
  gap is shorter (NCV51563/D Rev 1 p. 20, 25).
- ANB has a ~3.3 ms internal filter: it's a [[Straps|strap]], set once, not a signal to toggle (p. 22).

**The floating phase.** Six-step (trapezoidal) drive powers two phases and leaves the third **floating** (both its
switches off) every step. The floating phase is also where sensorless six-step reads the [[Back-EMF]] zero crossing.
6-wire can float any one leg at will. 3-wire can't: each leg is always either high or low.

**FOC doesn't need it.** [[Field-Oriented Control|FOC]] with [[Space Vector Modulation|SVM]] switches all three legs
complementary all the time, so 3-wire is enough for FOC.

## Why it matters
- 3-wire halves the PWM pins and lets a timer without complementary outputs (STM32 TIM2–5) drive an inverter
  ([[MCU Timers for Motor Control]]).
- 6-wire keeps the options: six-step, back-EMF sensing on the floating phase, active braking patterns, and per-leg
  shutdown.
- With 3-wire, dead time lives only in the driver: the DT resistor becomes the **only** dead time, so its value must be
  right for the FETs.

## In our designs
- **MONK carrier:** 3 × NCV51563 per inverter, **ANB low by default** (dual input), with an optional jumper to +3V3 for
  single-input mode (CR-03, proposed). DT resistor on every driver (CR-02); its value waits on the FET's switching times
  (O-02, IMZC140R011M2H).
- **Why 6-wire stays the default:** whether the sensorless backup is an FOC observer or six-step back-EMF is still open
  (carrier O-03); six-step needs the floating phase.
- **On the carrier, ENA is shared:** all three drivers of an inverter get the same ENA from the [[Fault Latch]] (carrier
  4.2), so in 3-wire mode no single leg can be floated.
- **STM32N6 VFBGA178, inverter 2:** six independent GP-timer channels (TIM3 CH1–4, TIM5 CH3/4; phase C later moved to TIM2,
  MN-29), each high/low pair set in firmware, centre-aligned: 6-wire with the floating phase. The same balls run 3-wire
  (xH pads only) if the carrier's ANB is set high (MN-18b). Safe only because the NCV51563 enforces dead time.
- **F28386D board, first power stage:** UCC21520, dual input (INA/INB) from ePWM A/B: 6-wire.

## Check yourself
- In 3-wire mode, what does the driver do with INB?
- Draw the six-step pattern for one electrical turn. In each step, which phase floats?
- With ANB high on our carrier, how would you stop phase B alone? Can you?
- Why must the DT resistor be right in 3-wire mode, when in 6-wire mode it's "only" a backup?

## My notes


## Sources
- onsemi NCV51563/D Rev 1: p. 3 note 4, p. 22 Table 2 (ANB modes, filter); p. 20, 25 (DT); p. 3 note 3, p. 4 (ENA),
  via `MONK-Motor-Carrier/docs/datasheets/facts/ncv51563/gate-driver.md`.
- MONK Motor Carrier, *Scope and Decisions* v0.2: 4.1, 4.2, CR-02, CR-03, O-02, O-03.
- MONK-STM32N6 (VFBGA178) Scope and Differences MN-18b; Firmware Notes (MN-29).
- *TMS320F28386D Motor Control Board* design doc, gate driver comparison (UCC21520).
