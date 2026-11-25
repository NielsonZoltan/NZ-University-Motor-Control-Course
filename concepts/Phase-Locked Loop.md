---
tags: [concept, control, sensorless]
status: seed
---
# Phase-Locked Loop

## The idea
A loop that keeps its own guess of a rotating signal's angle and speed, and nudges them until they match.

For angle tracking from the back-EMF arrow $(\hat e_\alpha, \hat e_\beta)$:

1. **Error:** $\varepsilon = \hat e_\beta\cos\hat\theta - \hat e_\alpha\sin\hat\theta = E\sin(\theta - \hat\theta)$
   (TI Eq. 21, with $e_\alpha = E\cos\theta$). For small errors, $\varepsilon \approx E(\theta - \hat\theta)$.
2. **Normalize** by $E = \sqrt{\hat e_\alpha^2 + \hat e_\beta^2}$: back-EMF grows with speed, and dividing it out keeps
   the loop gain the same at every speed. $\varepsilon_n = \theta - \hat\theta$.
3. **PI controller** turns the error into a speed estimate $\hat\omega$.
4. **Integrate** speed to get the angle $\hat\theta$, and feed it back.

```
ε_n ─► [kp + ki/s] ─► ω̂ ─► [1/s] ─► θ̂ ─┐
 ▲                                      │
 └──────────────── (θ − θ̂) ◄────────────┘
```

**Tuning (Eqs. 24–25):** the closed loop is a second-order system, so choose a natural frequency $\omega_n$ (how fast) and
damping $\zeta$ (≈ 0.7 is typical), then $k_p = 2\zeta\omega_n$, $k_i = \omega_n^2$.

## Why it matters
- The loop has inertia, so it averages out noise and harmonics that a raw arctangent would pass straight through.
- Speed $\hat\omega$ comes out for free.

## In our designs
Follows the [[Sliding Mode Observer]] in TI's eSMO. Same idea appears elsewhere: clock recovery, grid-tied inverters,
resolver decoding.

## Check yourself
- Why does the error need to be normalized by the back-EMF magnitude?
- TI Eq. 14 uses $-\tan^{-1}(\hat e_\alpha/\hat e_\beta)$ and Eq. 21 uses $e_\alpha = E\cos\theta$: two different angle
  conventions. Which one does the code you're reading use?
- What happens if $\omega_n$ is set too high? Too low?

## My notes


## Sources
- TI SPRUJ26A §2.3.1.2, Eqs. 21–25, Figures 2-16 and 2-17.
- Claude project notes, *Learning Notes – TI Sensorless FOC*, 2026-11-03.
