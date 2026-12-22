# Lab 1 board guide – NUCLEO-L412KB

Use this guide alongside the [shared Complementary PWM handout](../../README.md).

## Bring up the board

Choose **NUCLEO-L412KB** in the STM32CubeIDE Board Selector. Follow the project setup and PB3 blink task in [Embedded C Module 3](https://github.com/NielsonZoltan/NZ-University-Embedded-C-Course/blob/main/03_gpio_uart/README.md). Use the built-in ST-LINK to halt at `main`, then resume and check that PB3 toggles every 500 ms (a full blink period of about 1 s). [First Bring-Up with a Debugger](https://github.com/NielsonZoltan/NZ-University-Embedded-C-Course/blob/main/concepts/23%20Debugging%20and%20Testing/First%20Bring-Up%20with%20a%20Debugger.md) walks through these checks.

Set the clock tree to use **HSI16 directly as SYSCLK**, with the AHB and APB2 prescalers at `/1`. Confirm that the clock diagram shows a **16 MHz APB2 timer clock** for TIM1. Keep the generated clock and startup code. Leave TIM1, PA7 and PA8 unconfigured in the pinout tool so the example can configure them.

## Predict the TIM1 registers

Use edge-aligned up-counting, PWM mode 1 and `PSC = 0`. Calculate `ARR` from `f_PWM = f_TIM1 / ((PSC + 1) × (ARR + 1))` and `CCR1` from `D = CCR1 / (ARR + 1)`. This is the duty of TIM1's internal `OC1REF` signal.

Use `CKD = 00` for `t_DTS = 1 / f_TIM1`. For both target delays, bit 7 of `BDTR.DTG` is clear and `t_dead = DTG × t_DTS`. `PSC` divides the counter clock and `CKD` sets the dead-time clock division. [RM0394 Rev 5, §§26.3.15 and 26.4.20](https://www.st.com/resource/en/reference_manual/rm0394-stm32l41xxx42xxx43xxx44xxx45xxx46xxx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=756).

## Build and wire

1. Compare your predictions with [complementary_pwm.c](complementary_pwm.c). Paste the file contents into `main.c` between `USER CODE BEGIN 0` and `USER CODE END 0`. Put `complementary_pwm_start();` in the `USER CODE BEGIN 2` block after generated initialisation. Remove the blink code and leave the main loop empty. TIM1 produces the waveform in hardware.
2. Build the project. With board power disconnected, connect the analyser leads as listed below. Use inputs that accept 3.3 V logic. Power the board through ST-LINK USB, flash the firmware and let it run.

| Analyser lead | NUCLEO-L412KB header | STM32 signal |
|---|---|---|
| Input 0 | D9, CN3 pin 12 | PA8, AF1, `TIM1_CH1` |
| Input 1 | A6, CN4 pin 6 | PA7, AF1, `TIM1_CH1N` |
| GND | GND, CN3 pin 4 or CN4 pin 2 | Board ground |

UM1956 lists A6 by its ADC function. The STM32L412 alternate-function table confirms PA7 also supports `TIM1_CH1N` on AF1. PB13 appears as `TIM1_CH1N` for other STM32L412 packages and is absent from the NUCLEO-L412KB headers. [UM1956 Rev 6, Table 15](https://www.st.com/resource/en/user_manual/dm00231744-stm32-nucleo32-boards-mb1180-stmicroelectronics.pdf#page=29), [DS12469 Rev 9, Tables 14–15](https://www.st.com/resource/en/datasheet/stm32l412kb.pdf#page=65).

## Change the dead time

After the first capture, change only `DEAD_TIME_DTG` from `8U` to `16U` in `main.c`. Rebuild and reflash, then return to the [measurement procedure](../../README.md#3-measure-twice).

If either output is flat, check its AF1 route, `CC1E`, `CC1NE` and `BDTR.MOE`. If both frequencies are off by the same ratio, check the APB2 timer clock and `ARR`.
