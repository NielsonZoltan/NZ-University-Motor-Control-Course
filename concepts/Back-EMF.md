---
tags: [concept, motor, control]
status: seed
---
# Back-EMF

## The idea
The voltage the spinning magnet induces in the coils: the motor acting as a generator. It comes straight out of
Faraday's law and the chain rule.

Flux through coil a (axis at $0^\circ$) is the coil's own field plus the magnet's:
$\psi_a = L\,i_a + \lambda_{pm}\cos\theta$. Then

$$v_a = R\,i_a + \frac{d\psi_a}{dt} = R\,i_a + L\frac{di_a}{dt}\underbrace{-\,\omega\lambda_{pm}\sin\theta}_{e_a}$$

- $\lambda_{pm}$: the magnet's flux linkage, its strength as the coil sees it.
- **It scales with speed** ($\omega = 0$ gives none). That's why sensorless control fails near standstill.
- **It contains $\theta$.** That's why an observer can find the rotor angle from it.

For three coils, use the angle from each coil to the magnet: $e_b = -\omega\lambda_{pm}\sin(\theta-120^\circ)$,
$e_c = -\omega\lambda_{pm}\sin(\theta+120^\circ)$. The three always sum to zero.

In α-β ([[Clarke and Park Transforms|after Clarke]]) back-EMF is one **rotating arrow** of length $\omega\lambda_{pm}$,
pointing along q (90° ahead of the magnet):

$$e_\alpha = -\omega\lambda_{pm}\sin\theta,\qquad e_\beta = \omega\lambda_{pm}\cos\theta$$

## Why it matters
- It's what [[Sliding Mode Observer|the eSMO]] estimates and the [[Phase-Locked Loop|PLL]] locks onto.
- It caps speed: when back-EMF approaches the bus voltage, there's no voltage left to push current.
- Its shape (sine vs trapezoid) tells you the [[Motor Types|motor type]].

## In our designs
It can't be measured directly while driving (the terminal voltage mixes drive, $Ri$, $L\,di/dt$ and back-EMF). A
power board can measure phase voltages through isolated amps ([[Isolated Amplifiers]]) for the observer and for checks.

## Check yourself
- Sign-check habit: at $\theta = 120^\circ$ the magnet is aligned with coil b. Is the flux through b at its maximum with
  $\cos(\theta-120^\circ)$? What went wrong if you wrote $\cos(\theta+120^\circ)$?
- Show $e_a+e_b+e_c = 0$ for all $\theta$ using $\sin(A-B)+\sin(A+B) = 2\sin A\cos B$.

## My notes


## Sources
- Claude project notes, *Motor Control Learning Log* §4 and §6 (Steps 1–2), 2026-11-03.
- TI SPRUJ26A §2.1, Eq. 3.
