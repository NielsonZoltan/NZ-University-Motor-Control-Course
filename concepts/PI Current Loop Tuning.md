---
tags: [concept, control, math]
status: seed
---
# PI Current Loop Tuning

## The idea
[[Field-Oriented Control|FOC]] has two current loops, one for $i_d$ and one for $i_q$. Each is a **PI controller**:

$$v = K_p\,e + K_i\!\int e\,dt,\qquad e = i_{ref} - i_{meas}$$

- **P** (proportional) reacts to the error now.
- **I** (integral) keeps adding up the error, so a steady error can't survive: it removes the steady-state offset.

**What it controls.** After decoupling (the $\omega L i$ and back-EMF terms of [[Motor Equations in d-q and α-β]] are
cancelled by feed-forward), each axis is just a resistor and an inductor:

$$v = R\,i + L\frac{di}{dt}\quad\Rightarrow\quad G(s) = \frac{1}{R + sL} \quad (\text{pole at } -R/L)$$

**Tuning by pole-zero cancellation** (an ideal continuous-time starting point):

$$K_p = \omega_c\,L,\qquad K_i = \omega_c\,R \qquad\Rightarrow\qquad \frac{K_i}{K_p} = \frac{R}{L}$$

The PI's zero ($-K_i/K_p$) sits on the motor's pole ($-R/L$) and cancels it. What's left is $K_p/(sL) = \omega_c/s$, so the
closed loop is a clean first-order lag with bandwidth $\omega_c$ (rad/s), time constant $\tau = 1/\omega_c$ and 10–90 %
rise time ≈ $2.2\,\tau$. You pick **one** number, the bandwidth; the motor's $L$ and $R$ give the gains. That's why
[[Motor Identification]] comes first.

**Picking $\omega_c$:**
- Keep bandwidth well below the control update rate. Sensing, processing and PWM delays reduce phase margin. Rule of
  thumb, with one update per PWM period: start at $f_c \lesssim f_{PWM}/10$ to $/20$, then check stability for the
  actual timing.
- In the rotating frame, steady d–q current commands are DC. A higher electrical frequency increases coupling and
  back-EMF and gives fewer updates per revolution. Check the available voltage and tracking at the intended speed.
- Keep the outer speed loop slower than the current loop, typically 5–10 × (rule of thumb).

**Worked example (made-up motor):** $R$ = 0.1 Ω, $L$ = 200 µH, $f_{PWM}$ = 20 kHz, choose $f_c$ = 1 kHz
($\omega_c$ = 6283 rad/s): $K_p$ = 1.26 V/A, $K_i$ = 628 V/(A·s). In a discrete loop run once per PWM period the
integrator adds $K_i T_s\,e$ = 0.0314 · e per step.

**Anti-windup.** The inverter can only produce $|v| \le V_{DC}/\sqrt3$ ([[Space Vector Modulation]]). If the controller
asks for more, the current can't follow, the error stays, and the integrator keeps growing ("winds up"), causing a big
overshoot when the limit lifts. One anti-windup method is back-calculation: feed the difference between the limited
and requested voltage vector back to the integrator so it recovers from saturation.

## Why it matters
- Too low a bandwidth: sluggish torque, currents lag at high speed. Too high: noise amplified from the current
  samples, ringing or instability from the loop delay.
- Wrong $L$ or $R$ means the zero misses the pole: the loop still works but with a slow tail or overshoot. Wrong by
  10× and it can oscillate.
- **Units:** TI's lab works in per-unit or scaled values; keep $K_p$ in V/A and $K_i$ in V/(A·s) on paper, then convert
  once.

## In our designs
- Lab 6 follows TI's Universal Lab build levels: level 3 is the current loop, tuned and checked before the speed loop
  (SPRUJ26A §3.5). Run [[Motor Identification]] (SPRUJ26A §3.5.4.3) first.
- The loop runs once per PWM period after the current samples: on a C2000 in the CPU or CLA; on an STM32 off the PWM timer's
  update.
- Sigma-delta current sensing (MDF / SDFM) adds filter delay to the loop: count it in the delay budget when you pick
  $\omega_c$.
- **High-speed motors:** check voltage headroom and current tracking with the actual PWM update rate and sensing delay.

## Check yourself
- Derive the closed-loop transfer function with $K_i/K_p = R/L$. Where is its pole?
- With the example motor, what $f_c$ would you choose at a 10 kHz PWM? What are $K_p$ and $K_i$?
- The motor heats up and $R$ rises 40 %. What happens to the cancellation? Does it matter much?
- Why does anti-windup matter most at top speed?

## My notes


## Sources
- TI SPRUJ26A §3.5 (build levels; level 3 = current loop), §3.5.4.3 (motor identification).
- MathWorks, *Surface Mount PM Controller*, current regulator gains, and *PMSM Current Controller*, equations for
  voltage saturation and anti-windup.
- Imperix, *Discrete control delay identification*, source and measurement of loop delays.
