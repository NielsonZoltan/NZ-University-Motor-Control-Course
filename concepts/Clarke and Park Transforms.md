---
tags: [concept, control, math]
status: seed
---
# Clarke and Park Transforms

## The idea
Three ways to describe the same currents and voltages:

| Frame | Axes | Fixed to | Used for |
|---|---|---|---|
| abc (UVW) | 3 axes, 120° apart | Stator | What's physically measured |
| α-β | 2 axes, 90° apart (α = coil a) | Stator | The observer: no $\theta$ needed |
| d-q | d = along the magnet, q = 90° ahead | **Rotor** (turns at $\theta$) | Current control: torque $\propto i_q$ |

```
              β (90°)
              ↑
   b (120°) ↖ │
             ╲│
   ───────────┼──────────► α = a (0°)
             ╱│
   c (240°) ↙ │
```

**Clarke (abc → α-β).** $a+b+c=0$, so three signals carry only two signals' worth of information. Add the three coil
arrows by their horizontal and vertical parts, then scale by $\tfrac23$ so a balanced set keeps its amplitude:

$$x_\alpha = \tfrac23\Big(x_a - \tfrac12x_b - \tfrac12x_c\Big),\qquad x_\beta = \tfrac{1}{\sqrt3}(x_b - x_c)$$

Check: $(1, -0.5, -0.5) \to (1, 0)$.

**Park (α-β → d-q).** Rotate by the rotor angle so the frame turns with the magnet:

$$x_d = x_\alpha\cos\theta + x_\beta\sin\theta,\qquad x_q = -x_\alpha\sin\theta + x_\beta\cos\theta$$

In steady state the sinusoidal phase currents become **two constants**, which a PI controller can hold.

**Quadrature** means "at 90° to". Pushing on the magnet along d does nothing, like pushing along a wrench handle;
pushing along q turns it.

**Conventions (pick one and stick to it):**

| Convention | Clarke scale | Preserves | Torque equation |
|---|---|---|---|
| Amplitude-invariant (TI) | $\tfrac23$ | Phase-current peak | $T_e = \tfrac32 P\lambda_{pm} i_q$ |
| Power-invariant | $\sqrt{2/3}$ | Power | No $\tfrac32$; $\lambda$ rescaled |

The $\tfrac32$ comes from **power equivalence**: amplitude-invariant Clarke keeps amplitude, not power, so
$v_ai_a+v_bi_b+v_ci_c = \tfrac32(v_\alpha i_\alpha+v_\beta i_\beta)$. Both 1.5s come from
$\cos^2\theta + \cos^2(\theta-120^\circ) + \cos^2(\theta+120^\circ) = \tfrac32$.

## Why it matters
These are the first and last steps of every [[Field-Oriented Control|FOC]] loop, and α-β is where the
[[Sliding Mode Observer|observer]] works. Clarke outputs a *current arrow in amps*, not a field: field strength also
depends on turns and iron.

## In our designs
TI's Universal Lab and C2000 libraries use amplitude-invariant Clarke. The $\tfrac23$ is pure geometry, so it's the same
for our delta motor ([[Y and Delta Windings]]).

## Check yourself
- Exercise (open in the learning log): starting from the three back-EMFs in [[Back-EMF]], show that Clarke gives
  $e_\alpha = -\omega\lambda_{pm}\sin\theta$ and $e_\beta = \omega\lambda_{pm}\cos\theta$. Hints:
  $\sin(\theta-120^\circ)+\sin(\theta+120^\circ) = -\sin\theta$ and
  $\sin(\theta-120^\circ)-\sin(\theta+120^\circ) = -\sqrt3\cos\theta$.
- Next step: derive $P_{abc} = \tfrac32 P_{\alpha\beta}$.
- Apply Clarke to delta coil currents $(0.5, 0, -0.5)$. Why is the length $1/\sqrt3$?

## My notes


## Sources
- Claude project notes, *Motor Control Learning Log* §3, §6 (Step 3) and §7, 2026-11-03.
- TI SPRUJ26A §2.2; TI Precision Labs *Field-Oriented Control* video, 6:50–8:30.
