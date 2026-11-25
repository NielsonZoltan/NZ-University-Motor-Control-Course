---
tags: [concept, motor]
status: seed
---
# Y and Delta Windings

## The idea
The three coils have six ends but the motor has three terminals. Two ways to join them:

```
        Y (star)                       Delta
           A                             A
           │                            ╱ ╲
         coil                        coil   coil
           ●  ← neutral               ╱       ╲
          ╱ ╲                        C───coil──B
      coil   coil
       ╱       ╲
      C         B
```

- **Y:** one end of every coil goes to a common neutral.
- **Delta:** the coils form a loop, **head to tail**. Reverse one coil and the back-EMFs no longer cancel around the
  loop: a large circulating current flows.

|  | Y | Delta |
|---|---|---|
| Line current | coil current | $\sqrt3\,\times$ coil current |
| Line voltage | $\sqrt3\,\times$ coil voltage | coil voltage |
| Neutral | Accessible | None |
| Circulating current | No | Yes, from the 3rd harmonic of trapezoidal back-EMF |
| R between two leads | $2R$ | $\tfrac23 R$ |

Rewiring the same motor from Y to delta gives each coil $\sqrt3$ more voltage: about $\sqrt3\times$ the speed,
$1/\sqrt3\times$ the torque per amp, and about $\sqrt3\times$ the power at the same heating (not $3\times$).

**A delta motor looks exactly like a Y motor** with $R/3$, $L/3$, and a back-EMF that's $\sqrt3$ smaller and shifted
$30^\circ$. Derivation: write each delta coil as $v = Ri + L\,di/dt + e$, map coil quantities to terminals
($I_A = i_{ab} - i_{ca}$, $V_A = (v_{ab} - v_{ca})/3$ for a balanced system), and it collapses to
$V_A = \tfrac R3 I_A + \tfrac L3 \tfrac{dI_A}{dt} + e_A$. The one thing this misses is the circulating current, which is
invisible at the terminals.

**Back-EMFs "cancel" yet can still be sensed:** $e_a+e_b+e_c=0$ means no loop current, but each one is still a full sine
across its own coil. The 3rd harmonic is the reverse: identical in all three coils, so it *doesn't* cancel around the
loop (circulating current) and *does* cancel line-to-line and in Clarke (invisible to sensors).

> The part that cancels is what you can see. The part that doesn't cancel is what you can't see.

## Why it matters
FOC only sees terminal currents and voltages, so it always works on the **equivalent Y**. The [[Clarke and Park Transforms|Clarke]]
 $\tfrac23$ doesn't change for delta; the $\sqrt3$ and $30^\circ$ live in the motor parameters ($R$,
$L$, $\lambda_{pm}$, angle offset). TI's guide never mentions Y or delta: its `USER_MOTOR1_Rs_Ohm` and `Ls_d_H/Ls_q_H`
are per-phase Y-equivalent values.

## In our designs
Our first motor is delta. **Practical rule:** measure R and L line to line and divide by 2 to get Y-equivalent values,
or let [[Motor Identification]] do it. The $30^\circ$ shift is absorbed by Hall/encoder alignment or by the observer.

## Check yourself
- Feed terminal currents $I_A=1, I_B=I_C=-0.5$ into a Y and a delta motor. Work out each coil's current and the total
  field arrow. (Answer: Y gives length 1.5 at $0^\circ$; delta gives 0.866 at $30^\circ$.)
- Why does line-to-line resistance ÷ 2 give the Y-equivalent R for **both** connections?
- Ask Mik: on our stator, does "alternating" mean the coil winding direction on neighbouring teeth, or the head-to-tail
  delta connection? What are the slot and pole counts?

## My notes


## Sources
- Claude project notes, *Motor Control Learning Log* §2, 2026-11-03.
