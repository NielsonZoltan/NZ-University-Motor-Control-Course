---
tags: [concept, motor, position]
status: seed
---
# Pole Pairs and Electrical Angle

## The idea
A magnet always has a north and a south pole, so rotor magnets come in **pole pairs**. One pair (2 poles) is the
minimum. A motor with $P$ pole pairs has $2P$ magnet poles.

What the controller cares about is the **electrical angle**: where the rotor's field sits relative to the stator
windings. One full **electrical revolution** (360° electrical) is the rotor turning past one pole pair. So:

$$\theta_{elec} = P \cdot \theta_{mech} \qquad f_{elec} = P \cdot \frac{\text{rpm}}{60}$$

**Six-step commutation** switches the inverter 6 times per electrical revolution (every 60° electrical, one step per
[[Hall Sensors|Hall]] state). So:

$$\text{steps per mechanical revolution} = 6 \cdot P$$

**Worked example (Mik, 2026-11-25):** a 3-phase motor with **3 pole pairs** (6 magnet poles) takes
6 steps × 3 pole pairs = **18 commutation steps per mechanical revolution**. Each step is 60° electrical, but only
20° mechanical.

**Watch the words "pole" and "pole pair".** Datasheets and people mix them up:
- "6-pole motor" usually means 6 magnet poles = **3 pole pairs**.
- "3-pole motor" can't mean 3 magnet poles (poles come in pairs). It means either 3 pole pairs, or 3 **stator
  teeth/slots** (small hobby motors). Ask, or check the datasheet for "pole pairs" or "number of poles".
- Count it yourself: spin the motor by hand with a phase pair on a scope; back-EMF cycles per turn = $P$.
  Or count six-step Hall states per turn and divide by 6.

**Phases ≠ pole pairs.** "3-phase" is about the stator windings (three of them, 120° electrical apart). Pole pairs is
about the rotor magnets. A 3-phase motor can have 1, 2, 4, 7 … pole pairs.

## Why it matters
- **Firmware gets $P$ wrong → nothing works.** [[Field-Oriented Control|FOC]] and the [[Clarke and Park Transforms|Park
  transform]] use electrical angle. An encoder gives mechanical angle; multiply by $P$. Wrong $P$ = the d-q frame
  drifts and the motor stalls or runs rough.
- **Speed limits are electrical.** At 10 000 rpm with 4 pole pairs, $f_{elec}$ = 667 Hz. The PWM frequency and the
  current loop must be well above that (rule of thumb: ≥ 10–20 × $f_{elec}$).
- **More pole pairs** = more torque per amp at low speed, smoother at low rpm, but a higher electrical frequency at a
  given speed (more switching per turn, more iron loss).
- [[Back-EMF]] constant and [[Motor Identification]] results are often given per electrical radian; convert with $P$.

## In our designs
- Mik's flight pumps (10k+ rpm, see the STM32N6 project) need $P$ known early: it sets $f_{elec}$, and with it the PWM
  frequency and the loop rate the MCU must hit.
- [[Quadrature Encoders]] count mechanical angle; firmware multiplies by $P$ before the Park transform.

## Check yourself
- A motor's datasheet says "8 poles". How many six-step commutation steps per mechanical revolution?
- A motor with 7 pole pairs runs at 6000 rpm. What is $f_{elec}$? Is a 20 kHz PWM comfortable?
- You spin a motor by hand once and see 4 full back-EMF cycles on one phase. What is $P$?
- Why is a "3-pole" motor never 3 magnet poles?

## My notes
- Mik, 2026-11-25: 3-phase motor with 3 pole pairs, 6 steps per pole pair → 18 steps per revolution; one pole pair is
  the minimum because a magnet always has a N and a S.

## Sources
- Conversation with Mik, 2026-11-25 (via Landon).
- Electrical vs mechanical angle: standard relation, see any motor-drive text (e.g. TI's motor control SDK user
  guides on "motor pole pairs").
