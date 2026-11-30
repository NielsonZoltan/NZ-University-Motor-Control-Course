---
tags: [concept, sensing, math]
status: seed
---
# Two-Shunt Current Reconstruction

## The idea
A three-wire motor (Y or delta, no neutral wire brought out) obeys Kirchhoff's current law at its terminals: whatever
flows in on some phases flows out on the others.

$$i_a + i_b + i_c = 0 \quad\Rightarrow\quad i_c = -(i_a + i_b)$$

So **two measured phase currents are enough**; the third is computed. That's the whole trick, and it's used two ways:

1. **Two shunts fitted** (cheaper): [[Low-Side Shunt Current Sensing|low-side shunts]] in legs a and b only; $i_c$ is
   always computed.
2. **Three shunts fitted, two used per period** (more robust): every PWM period, read the two phases with the **lowest
   duty** (longest low-side window) and compute the third. The phase with the highest duty, whose window is too short to
   sample, is the one you skip.

```
duty:      A 92 %     B 40 %     C 15 %
low-side   ▕▏ too     ▕──────▏   ▕──────────▏   ← windows, centred on the counter valley
window:    short      sample B   sample C
                      i_a = -(i_b + i_c)
```

**Why the window gets short.** A low-side shunt only carries current while that leg's low switch is on: $(1-D)\,T$ per
period, minus ringing after each edge, minus the amplifier settling time and the ADC sample time. Call the time the
measurement needs $t_{min}$. Then a leg is measurable only while

$$D \le D_{max} = 1 - \frac{t_{min}}{T}$$

Example (illustrative numbers, not measured): 20 kHz ($T$ = 50 µs) and $t_{min}$ = 2 µs give $D_{max}$ = 96 %.
With three shunts, at most one phase is above that at a time (in centre-aligned [[Space Vector Modulation|SVM]] the
duties are centred, so only the largest one runs high), so two good phases always remain.

**Clarke gets simpler** with $i_c$ eliminated (amplitude-invariant, [[Clarke and Park Transforms]]):

$$i_\alpha = i_a,\qquad i_\beta = \frac{i_a + 2\,i_b}{\sqrt3}$$

## Why it matters
- **With only two shunts** (a and b), there is no third phase to fall back on, so phases a and b must never exceed
  $D_{max}$: a lower modulation limit, losing some of SVM's voltage. With three shunts and dynamic selection you keep almost all
  of it.
- **The assumption can fail.** A ground fault (current leaking to chassis) or a motor with its neutral connected
  breaks $i_a+i_b+i_c=0$. With three shunts you can use it as a check: if all three read cleanly and the sum isn't near
  zero, something is wrong (general practice, not checked against a source).
- **Offsets matter twice:** an offset on a measured phase also lands, negated, on the computed one. Calibrate the zero
  of each channel with the PWM held in a known state (see [[Bootstrap Supply]] for the precharge order on the F28
  board).
- [[Inline Shunt Current Sensing|Inline shunts]] avoid the window problem entirely, at the cost of isolated sensors.

## In our designs
- **MONK carrier current sensing is not decided (O-05).** Mik's direction (2026-11-24) is **2 sigma-delta channels**
  with the current measured at the low side and assigned to a phase by the switching state (carrier Scope and Decisions
  4.7). That reads like **single-shunt** (one DC-return shunt per inverter) reconstruction, a harder cousin of this
  note: only one current is visible per active vector, and windows near sector boundaries have to be opened by shifting
  the PWM. Still open: one shunt per inverter, or two shunts on one inverter. This note's $i_a+i_b+i_c=0$ is the same
  rule either way.
- Sigma-delta adds a delay: the sinc filter's latency (e.g. sinc3, OSR 32 at 20 MHz ≈ 5 µs) has to fit inside the
  window, so $t_{min}$ is larger than for a fast ADC (carrier 4.7, Suggested, not verified).
- F28386D board power stage: inline shunts on all three phases, so no reconstruction needed there.

## Check yourself
- Duties A = 30 %, B = 97 %, C = 55 %, $t_{min}$ = 2 µs, 20 kHz. Which two phases do you sample? Write $i_b$.
- $i_a$ = 3 A, $i_b$ = −1 A. What is $i_c$? What are $i_\alpha, i_\beta$?
- Phase a's amplifier has a +0.1 A offset. With two shunts (a and b), what error appears in $i_c$?
- Why does a single-shunt scheme need PWM shifting, when the three-shunt scheme doesn't?

## My notes


## Sources
- MONK Motor Carrier, *Scope and Decisions* v0.2, 4.7 and O-05 (Mik's 2-SDFM direction, 2026-11-24).
- *TMS320F28386D Motor Control Board* design doc §12.0–12.1 (inline shunts).
- Kirchhoff's current law and the $i_\beta$ simplification: derived here from [[Clarke and Park Transforms]].
- Dynamic two-of-three selection and $D_{max}$: general practice, not checked against a source.
