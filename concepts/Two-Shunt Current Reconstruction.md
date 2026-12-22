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
Centre-aligned [[Space Vector Modulation|SVM]] makes it practical to sample two phases near the same carrier extremum.
Verify both low-side intervals meet the timing budget over the full modulation range. If two intervals are too short,
reserve more sampling time or adjust the modulation.

**Clarke gets simpler** with $i_c$ eliminated (amplitude-invariant, [[Clarke and Park Transforms]]):

$$i_\alpha = i_a,\qquad i_\beta = \frac{i_a + 2\,i_b}{\sqrt3}$$

## Why it matters
- **With only two shunts** (a and b), there is no third phase to fall back on, so phases a and b must never exceed
  $D_{max}$: a lower modulation limit, losing some of SVM's voltage. With three shunts and dynamic selection you keep almost all
  of it.
- **Check the current sum.** With a separate current path through a neutral or leakage to chassis, the actual phase
  currents need not sum to zero. Sensor error and differences in sample timing can also produce a nonzero measured sum.
- **Offsets matter twice:** an offset on a measured phase also lands, negated, on the computed one. Calibrate the zero
  of each channel with the PWM held in a known state (see [[Bootstrap Supply]] for the precharge order).
- [[Inline Shunt Current Sensing|Inline shunts]] avoid the window problem entirely, at the cost of isolated sensors.

## In our designs
- **Single-shunt** reconstruction (one DC-return shunt per inverter) is a harder cousin of this note: only one current is visible
  per active vector, and windows near sector boundaries have to be opened by shifting the PWM. The rule $i_a+i_b+i_c=0$ is
  the same.
- Sigma-delta adds a delay: the sinc filter's latency (e.g. sinc3, OSR 32 at 20 MHz ≈ 5 µs) has to fit inside the
  window, so $t_{min}$ is larger than for a fast ADC (Suggested, not verified).
- Inline shunts on all three phases need no reconstruction.

## Check yourself
- Duties A = 30 %, B = 97 %, C = 55 %, $t_{min}$ = 2 µs, 20 kHz. Which two phases do you sample? Write $i_b$.
- $i_a$ = 3 A, $i_b$ = −1 A. What is $i_c$? What are $i_\alpha, i_\beta$?
- Phase a's amplifier has a +0.1 A offset. With two shunts (a and b), what error appears in $i_c$?
- Why does a single-shunt scheme need PWM shifting, when the three-shunt scheme doesn't?

## My notes


## Sources
- Kirchhoff's current law and the $i_\beta$ simplification: derived here from [[Clarke and Park Transforms]].
- TI TIDUCY7, *Current Sensing With <1-µs Settling for 1-, 2-, and 3-Shunt FOC Inverter*, §1.1.1.1–1.1.1.2
  (low-side sample windows).
