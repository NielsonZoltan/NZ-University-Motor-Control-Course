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

**One leg with an onsemi NCV51563** (one driver per leg):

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
- ANB has a 3.3 µs typical glitch filter. Use it as a [[Straps|strap]] for the input mode (switching characteristics and
  Table 2).

**The floating phase.** Six-step (trapezoidal) drive powers two phases and leaves the third **floating** (both its
switches off) every step. The floating phase is also where sensorless six-step reads the [[Back-EMF]] zero crossing.
6-wire can hold both switches of any leg off through its PWM inputs. A 3-wire driver needs a separate per-leg enable to
hold a leg off.

**Basic [[Field-Oriented Control|FOC]] can use 3-wire drive.** [[Space Vector Modulation|SVM]] commands one duty per leg.
The driver turns each duty into a complementary pair with dead time.

## Why it matters
- 3-wire halves the PWM pins and lets a timer without complementary outputs (STM32 TIM2–5) drive an inverter
  ([[MCU Timers for Motor Control]]).
- 6-wire keeps the options: six-step, back-EMF sensing on the floating phase, active braking patterns, and per-leg
  shutdown.
- With 3-wire, dead time lives only in the driver: the DT resistor becomes the **only** dead time, so its value must be
  right for the FETs.

## In our designs
- **6-wire is the safer default.** It keeps six-step and per-leg shutdown possible. A jumper on the mode strap leaves 3-wire
  open for later.
- **Choose the DT resistor from the FET's switching times**, on every driver, even in 6-wire mode.
- **A shared enable changes 3-wire mode:** if all three drivers of an inverter get the same ENA from a [[Fault Latch]], no
  single leg can be floated.
- **General-purpose timers can still do 6-wire:** six channels, each high/low pair set in firmware, centre-aligned. That's only
  safe because the driver enforces dead time.
- TI's UCC21520 is another common driver: dual input (INA/INB), so 6-wire.

## Check yourself
- In 3-wire mode, what does the driver do with INB?
- Draw the six-step pattern for one electrical turn. In each step, which phase floats?
- With ANB high and one ENA shared by three drivers, how would you stop phase B alone? Can you?
- Why must the DT resistor be right in 3-wire mode, when in 6-wire mode it's "only" a backup?

## My notes


## Sources
- onsemi NCV51563/D Rev 1: p. 3 note 4, p. 22 Table 2 (ANB modes, filter); p. 20, 25 (DT); p. 3 note 3, p. 4 (ENA).
