---
tags: [index, sources]
---
# Sources and Reading

## TI SPRUJ26A, *Motor Control SDK Universal Project and Lab* ("the TI bible")
A 121-page user guide for TI's example motor project. Reading map:

| Section | Pages | What it is | When to read it |
|---|---|---|---|
| 1 Introduction | 3 | What the Universal Lab is; supported C2000 devices (F28002x, F28003x, F280013x) | Now |
| 2 intro + 2.1 | 4–5 | How a PM motor makes torque. **Figure 2-2 is the whole FOC system on one page** | After the video |
| 2.2 FOC of PMSM | 6–13 | [[Clarke and Park Transforms]] in detail | After 2.1 |
| 2.3 Sensorless | 14–17 | [[Sliding Mode Observer]] + [[Phase-Locked Loop]] | After 2.2 |
| 2.4–2.5 | 17–24 | Hardware prerequisites; field weakening, MTPA, flying start | Later |
| 3.1–3.4 | 24–60 | Running the lab on TI kits, project setup, debug tools | With a kit on the bench |
| **3.5 Build levels** | 60–83 | **The hands-on core:** 1 offsets and PWM, 2 open-loop spin, 3 current loop, 4 speed loop | Lab 6 |
| 3.5.4.3 | ~77 | [[Motor Identification]] | Before closed-loop on our motor |
| 4.1–4.2 | 84–101 | Moving the lab to a custom board (`hal.c`/`hal.h`) | Custom board bring-up |
| 4.3 | 101 | Porting to another C2000. **F28386D isn't on the guide's device list** | Same |
| Appendix A | 104–118 | Every `user_mtr1.h` parameter | Reference |

The guide never mentions Y or delta: its parameters are per-phase, Y-equivalent ([[Y and Delta Windings]]).
Known typos are listed in [[Motor Equations in d-q and α-β]].

## TI Precision Labs, *Field-Oriented Control* (Andrew Liu, ~10 min, YouTube `_6-_jvZe7iA`)

| Time | Topic |
|---|---|
| 0:44 | BLDC construction, commutation |
| 1:20 | Trapezoidal (six-step) drive |
| 2:08 | Sinusoidal drive |
| 3:07 | FOC: push 90° ahead of the magnet |
| 4:10 | Control variables: UVW, α/β, d/q, θ (its figure draws θ clockwise; the guide uses counter-clockwise) |
| 4:57 | Feedback loop and angle sources |
| 5:59 | FOC block diagram |
| 6:50 | Clarke |
| 7:46 | Park |
| 8:35 | Applications |

Series: [C2000 MCUs – motor control](https://www.ti.com/video/series/c2000-mcus-motor-control.html#tab-1).

## Hardware references
- TMS320F2838x datasheet SPRSP14E; TRM SPRUII0F.

| Source | What it gives | Notes |
|---|---|---|
| TI TIDUCY7, *Current Sensing With <1-µs Settling for 1-, 2-, and 3-Shunt FOC Inverter*, §1.1.1.1–1.1.1.2 | Low-side measurement windows for multiple shunts | [[Two-Shunt Current Reconstruction]] |
| MathWorks, *Surface Mount PM Controller* and *PMSM Current Controller* | Current regulator gains, voltage saturation and anti-windup | [[PI Current Loop Tuning]] |
| Imperix, *Discrete control delay identification* | Sources of current-loop delay and how to measure them | [[PI Current Loop Tuning]] |

## NUCLEO-L412KB and TIM1

| Source | What it gives | Notes |
|---|---|---|
| [ST UM1956 Rev 6, Table 15](https://www.st.com/resource/en/user_manual/dm00231744-stm32-nucleo32-boards-mb1180-stmicroelectronics.pdf#page=29) and [DS12469 Rev 9, Tables 14–15](https://www.st.com/resource/en/datasheet/stm32l412kb.pdf#page=65) | NUCLEO-L412KB header routing and STM32L412 alternate functions | [Lab 1 board guide](labs/lab_01_complementary_pwm/boards/nucleo-l412kb/README.md) |
| [ST RM0394 Rev 5, §§26.3.15 and 26.4.20](https://www.st.com/resource/en/reference_manual/rm0394-stm32l41xxx42xxx43xxx44xxx45xxx46xxx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=756) | TIM1 complementary output timing and dead-time encoding | [Lab 1 board guide](labs/lab_01_complementary_pwm/boards/nucleo-l412kb/README.md) |

## Where these notes came from
Compiled 2026-11-17 from the Claude project "Motor Control": *Motor Control Learning Log – Coils to FOC* and *Learning
Notes – TI Sensorless FOC (SPRUJ26 eSMO + PLL) Transcription* (full transcription of §2.3).

## Power stage thermal limits (worked FET exercise, 2026-11-20)
| Source | What it gives | Notes |
|---|---|---|
| Infineon AIMBG120R080M1 datasheet Rev. 1.30 (2026-02-19) | R_θJC, P_tot, R_DS(on) vs T, E_on/E_off, I_D | [[Thermal Resistance]], [[Conduction Loss]], [[Switching Loss]] |
| Infineon AN-2021-02 V2.0, *Thermal measurement for D2PAK on PCB* | Measured case-to-ambient rise vs copper, vias, mask, heatsink | [[PCB Cooling for SMD Power Packages]] |
| `labs/fet-power-exercise/fet_max_power.pdf` | Worked exercise, every step shown | [[Package-Limited Power]] |
