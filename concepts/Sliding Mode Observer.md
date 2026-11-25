---
tags: [concept, control, sensorless]
status: seed
---
# Sliding Mode Observer

## The idea
Find the rotor angle without a sensor by estimating the [[Back-EMF]].

```
measured V, I ──► [ eSMO ] ──► êα, êβ ──► [ PLL ] ──► θ̂, ω̂ ──► FOC (Park)
```

1. **Run a software copy of the motor** (the α-β equation from [[Motor Equations in d-q and α-β]]) alongside the real
   one. For $L_d = L_q = L$, per axis: $L\,\frac{d\hat\imath}{dt} = v - R\hat\imath - \hat e + z$ (TI Eq. 11).
2. **Compare predicted and measured current** and push the model by a fixed amount based only on the *sign* of the
   error: $z = k\cdot\text{sign}(\hat\imath - i)$ (Eq. 12). That bang-bang switching is the "sliding mode".
3. **On average, the push equals the back-EMF the model didn't know about.** Low-pass filter it:
   $\hat e = \frac{\omega_c}{s+\omega_c}z$ (Eq. 13).
4. **Angle from the arrow:** $\hat\theta = -\tan^{-1}(\hat e_\alpha/\hat e_\beta)$ (Eq. 14), plus a correction for the
   filter's lag, $\Delta\theta = -\tan^{-1}(\omega_e/\omega_c)$ (Eqs. 15–16).

Gain rule: $k$ must exceed the largest back-EMF ($k > \max|e|$), or the observer can't keep up (Lyapunov stability).

"Enhanced" (eSMO) = the SMO followed by a [[Phase-Locked Loop|PLL]] instead of a raw arctangent, which passes noise
straight through.

## Why it matters
- Robust to parameter error and disturbances, cheap to compute: the standard sensorless method on TI C2000.
- **Only works at middle and high speed:** at standstill there's no back-EMF to find.

## In our designs
Use Y-equivalent R and L for our delta motor ([[Y and Delta Windings]], [[Motor Identification]]). Our board also has
Hall and encoder inputs to cover the low-speed range.

## Check yourself
- Why does a filtered ±k switching signal end up equal to the back-EMF?
- What happens to the filter lag (Eq. 15) as speed rises? Why does TI add it back?
- Why must $k$ be larger than the back-EMF?

## My notes


## Sources
- TI SPRUJ26A §2.3.1.1, Eqs. 11–16, Figures 2-14 and 2-15.
- Claude project notes, *Learning Notes – TI Sensorless FOC (SPRUJ26 eSMO + PLL)*, 2026-11-03 (full transcription).
