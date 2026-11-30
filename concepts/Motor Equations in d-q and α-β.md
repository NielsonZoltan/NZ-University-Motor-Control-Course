---
tags: [concept, motor, math]
status: seed
---
# Motor Equations in d-q and α-β

## The idea
The same motor, written in the two frames from [[Clarke and Park Transforms]]. $p = \tfrac{d}{dt}$ acts on the current.

**d-q (rotor view), TI Eq. 1:**

$$v_d = R_s i_d + L_d\frac{di_d}{dt} - \omega_e L_q i_q$$
$$v_q = R_s i_q + L_q\frac{di_q}{dt} + \omega_e L_d i_d + \omega_e\lambda_{pm}$$

| Term | Meaning |
|---|---|
| $R_s i$ | Resistive drop |
| $L\,di/dt$ | Voltage to change the current |
| $\omega_e L i$ | Cross-coupling, an artifact of the rotating frame. Software cancels it ("decoupling"), leaving an R-L plant per axis ([[PI Current Loop Tuning]]) |
| $\omega_e\lambda_{pm}$ | [[Back-EMF]]; only in the q row |

Flux: $\psi_d = L_d i_d + \lambda_{pm}$, $\psi_q = L_q i_q$. Inductance is the amps → flux factor.

**Why $L_d \ne L_q$ sometimes:** buried magnets (IPM) act like air along d, so $L_d < L_q$. Surface magnets (ours):
$L_d \approx L_q$. In abc an IPM's inductance changes with rotor angle; in d-q it's constant, which is the point of d-q.

**α-β (stator view), TI Eqs. 2–3, for $L_d = L_q = L$:**

$$v_\alpha = R_s i_\alpha + L\frac{di_\alpha}{dt} + e_\alpha,\qquad v_\beta = R_s i_\beta + L\frac{di_\beta}{dt} + e_\beta$$

Two independent R-L-back-EMF circuits. The cross terms vanish because they came from the rotating frame. Every input is
measurable, so this is the form the [[Sliding Mode Observer|observer]] copies.

**EEMF** (extended EMF) adds $(L_d - L_q)i_d$ to the back-EMF for IPM motors. For us it's just back-EMF.

**Torque** (amplitude-invariant): $T_e = \tfrac32 P(\psi_d i_q - \psi_q i_d)$, which for a surface-magnet motor with
$i_d = 0$ is $T_e = \tfrac32 P\lambda_{pm} i_q$. $P$ = pole pairs; $\theta_{mech} = \theta_e / P$.

```
Eq. 1  motor in d-q        → FOC current controllers
  │ inverse Park (rotate by θ)
Eq. 2  motor in α-β        → R + L + back-EMF, no θ needed
Eq. 3  back-EMF arrow      → θ hidden in eα, eβ
Eq. 11 eSMO = software copy of Eq. 2 → êα, êβ
Eq. 14 / PLL               → θ̂, ω̂
```

## Why it matters
Eq. 1 is what the current loops control; Eq. 2 is what the observer runs. Knowing which terms vanish for our motor makes
TI's IPM-flavoured guide much simpler to read.

## In our designs
Surface magnets, so $L_d = L_q$: drop every $(L_d - L_q)$ term. $\lambda_{pm}$ is the per-phase peak flux linkage,
Y-equivalent for our delta motor.

**Guide typos to know:** the sentence under SPRUJ26A Eq. 1 swaps the d and q labels (trust the equation). Eq. 2's
bottom-right term should be $R_s + pL_d$ (consistent with Eq. 11); it doesn't matter when $L_d = L_q$.

## Check yourself
- Next derivation step: start from α-β, apply Park, and show where the $\omega L$ cross terms come from (product rule on
  a rotating frame).
- TI's `USER_MOTOR1_RATED_FLUX_VpHz` is in V/Hz, not Wb. Work out the conversion to $\lambda_{pm}$ before mixing code
  values with these equations.

## My notes


## Sources
- TI SPRUJ26A §2.1, Eqs. 1–3.
- Claude project notes, *Motor Control Learning Log* §5 and §7, 2026-11-03.
