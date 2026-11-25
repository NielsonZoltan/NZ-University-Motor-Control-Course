---
tags: [concept, motor]
status: seed
---
# Motor Types

## The idea
Every motor here is a three-phase stator (three coils) plus a rotor. What changes is the rotor and the shape of the
voltage the spinning rotor induces ([[Back-EMF]]).

| Type | Rotor | Back-EMF shape | Usual drive |
|---|---|---|---|
| Brushed DC | Wound rotor with brushes | n/a (DC) | One H-bridge |
| **BLDC** | Permanent magnets, usually on the surface | **Trapezoidal** | Six-step, or [[Field-Oriented Control\|FOC]] |
| PMSM, surface magnets (SPM) | Magnets on the surface | Sinusoidal | FOC |
| PMSM, interior magnets (IPM) | Magnets buried in the iron | Sinusoidal | FOC, plus reluctance torque |
| AC induction | Cage, no magnets | None while unpowered | V/f or FOC |
| Stepper / reluctance | Toothed iron or magnets | n/a or sine-ish | Special drives |

**BLDC vs PMSM** is the same physical machine. The winding layout sets the back-EMF shape, and people use the two names
loosely.

**Surface vs interior magnets** matters for the maths: surface magnets give $L_d \approx L_q$, interior magnets give
$L_d < L_q$ (see [[Motor Equations in d-q and α-β]]). TI's examples are IPM; ours is surface-magnet, so the
reluctance terms drop out.

## Why it matters
The motor type decides which model, observer and drive method apply, and which terms in TI's equations you can ignore.

## In our designs
Our first motor: **BLDC, delta-wound, driven with FOC** (see [[Y and Delta Windings]]).

**Bench check for motor type:**
1. Spin it by hand with the leads open. Cogging means magnets.
2. Short all three leads and spin again. Strong drag means magnets.
3. Scope one lead pair while spinning: a sine means PMSM, a trapezoid means BLDC.

## Check yourself
- Why does shorting the leads make a magnet motor hard to turn?
- A motor's back-EMF on the scope is a clean sine. Can you still drive it with six-step? What do you lose?

## My notes


## Sources
- Claude project notes, *Motor Control Learning Log* §1, 2026-11-03.
- TI SPRUJ26A §2.1.
