---
tags: [concept, pwm, control, math]
status: seed
---
# Space Vector Modulation

## The idea
The last step of [[Field-Oriented Control|FOC]]: turn the voltage arrow the controller wants ($v_\alpha, v_\beta$, from
the inverse [[Clarke and Park Transforms|Park transform]]) into three [[PWM and Duty Cycle|duty cycles]].

**Eight switch states.** Each of the three legs is either high (1) or low (0), so a 3-phase inverter has $2^3 = 8$
states:
- **6 active vectors** (100, 110, 010, 011, 001, 101): each puts a fixed voltage arrow on the motor. In α-β
  (amplitude-invariant) each has length $\tfrac23 V_{DC}$, 60° apart: the corners of a **hexagon**.
- **2 zero vectors** (000 and 111): all legs on the same rail, no voltage across the motor.

```
              010 ●───────● 110
                 ╱    β    ╲
                ╱  sector 2 ╲
         011 ● ─── 000/111 ─── ● 100   → α
                ╲           ╱
                 ╲         ╱
              001 ●───────● 101
```

Check the corner length: state 100 puts $+\tfrac23V_{DC}$ on phase a and $-\tfrac13V_{DC}$ on b and c (measured from the
motor's star point); Clarke gives $v_\alpha = \tfrac23V_{DC}$, $v_\beta = 0$.

**Any arrow inside the hexagon** is made by averaging over one PWM period: spend time $T_1$ on one neighbouring active
vector, $T_2$ on the other, and the rest $T_0 = T_s - T_1 - T_2$ on the zero vectors. Centre-aligned PWM splits $T_0$
equally between 000 and 111 at the ends and middle of the period ([[Centre-Aligned vs Edge-Aligned PWM]]).

**The 2/√3 gain.** A sine arrow of constant length turns in a circle, so the largest usable circle is the one that fits
inside the hexagon: radius $\tfrac23V_{DC}\cos30^\circ = V_{DC}/\sqrt3$ (phase peak). Plain sine PWM (each leg a sine
around 50 % duty) tops out at $V_{DC}/2$. Ratio:

$$\frac{V_{DC}/\sqrt3}{V_{DC}/2} = \frac{2}{\sqrt3} \approx 1.155 \quad\text{(15.5 % more voltage from the same bus)}$$

In line-to-line terms SVM reaches a peak of $V_{DC}$, so $V_{LL,rms,max} = V_{DC}/\sqrt2$; sine PWM gets 87 % of that
([[Three-Phase Power]]).

**The easy way to code it (min-max injection).** Work out the three phase references $v_a, v_b, v_c$ (inverse Clarke),
then add the same offset to all three:

$$v_{off} = -\tfrac12\big(\max(v_a,v_b,v_c) + \min(v_a,v_b,v_c)\big),\qquad D_x = \tfrac12 + \frac{v_x + v_{off}}{V_{DC}}$$

This centres the three duties in the period, which is the same as splitting $T_0$ equally between 000 and 111. It
works because the motor can't see a voltage added to all three legs ([[PWM and Duty Cycle]], three-phase section). No
sector lookup needed. (Equivalence: general practice, not checked against a source; prove it as an exercise.)

## Why it matters
- **15.5 % more voltage** means 15.5 % more speed before the [[Back-EMF]] eats the bus, or the same speed from a lower
  bus.
- **Voltage limit for the current loop:** the controller can't ask for more than $|v_{\alpha\beta}| = V_{DC}/\sqrt3$
  in the linear region. Clamp $v_d, v_q$ to that circle and stop the integrators winding up ([[PI Current Loop Tuning]]).
- **Overmodulation:** asking for more than the circle (up to the hexagon corners, finally six-step) gives more voltage
  but distorted currents. Avoid it at first.
- **High modulation means very high duties** at the peaks, which shrinks the low-side shunt window: see
  [[Two-Shunt Current Reconstruction]] and the duty cap from the [[Bootstrap Supply]].

## In our designs
- Power-stage sizing usually assumes SVPWM: line-to-line rms ≈ Vbus/√2. TI's Universal Lab uses SVM as the FOC output stage
  (SPRUJ26A §2.2).
- The same min-max code serves any centre-aligned PWM hardware: STM32 advanced or general-purpose timers, and C2000 ePWM.
- **High-speed motors** need all the bus voltage they can get at top speed: plan on full SVM (2/√3) and check how close to the
  circle the top speed sits before choosing the bus voltage.

## Check yourself
- Which two active vectors build an arrow at 30° (sector 1)? Which pair at 100°?
- 48 V bus: what is the largest phase peak with sine PWM? With SVM? What line-to-line rms does SVM allow?
- Apply min-max injection to $v_a = 10$, $v_b = -2$, $v_c = -8$ V on a 48 V bus. What are the three duties? Check that
  their differences are unchanged.
- Why does the controller need to know the SVM voltage limit?

## My notes


## Sources
- TI SPRUJ26A §2.2 (FOC system, SVM as output stage).
- Hexagon geometry, 2/√3 and min-max injection: derived here; general practice, not checked against a source.
