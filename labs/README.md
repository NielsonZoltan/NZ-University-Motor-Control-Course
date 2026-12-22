# Labs

Planned sequence. Each lab gets its own folder (`lab_01_complementary_pwm/` …) with a README (tasks, concepts, what to
hand in) and `examples/`, like the C course's weeks. Only the outline exists so far.

| Lab | Build | Concepts it exercises | Hardware |
|---|---|---|---|
| 1. Complementary PWM | TIM1 CH1/CH1N at 20 kHz, 30 % duty, 500 ns dead time; measure the dead time on the logic analyser; change it and re-measure | [[Complementary PWM]], [[Dead Time]] | NUCLEO-L412KB, logic analyser |
| 2. Break input | Wire a button to TIM1_BKIN: outputs go to the safe state instantly; re-arm with MOE from firmware only after a "clear fault" command over UART | [[Break Input and Safe State]] | NUCLEO-L412KB |
| 3. Centre-aligned PWM + ADC trigger | Centre-aligned TIM1 triggering the ADC at the counter valley; an RC on the PWM output stands in for a shunt; compare readings with an edge-aligned trigger | [[Centre-Aligned vs Edge-Aligned PWM]], [[Low-Side Shunt Current Sensing]] | NUCLEO-L412KB, RC parts |
| 4. Reading position | TIM2 in encoder mode (hand-turned encoder) and hall-sensor capture | [[Quadrature Encoders]], [[Hall Sensors]] | NUCLEO-L412KB, encoder |
| 5. Spin a motor (six-step) | Six-step commutation from hall sensors through a gate-driver board | [[Inverter Leg]], [[Hall Sensors]] | BLDC + driver eval board |
| 6. Field-oriented control | Clarke/Park, two PI current loops, SVM | [[Field-Oriented Control]], [[Clarke and Park Transforms]] | same |

For lab 6, follow TI's Universal Lab build levels (SPRUJ26A §3.5): offsets and PWM check, open-loop spin, current
loop, speed loop; run [[Motor Identification]] first. Reading order in [[Sources and Reading]].

Use [PWM Current Sampling](https://claude.ai/artifact/6vP9bjD2PcWkJ5Mz3Lei82) before lab 3.

## Worked exercises

| Exercise | What it is | Concepts |
|---|---|---|
| [FET power exercise](fet-power-exercise/README.md) | An inverter's maximum real power from package dissipation (Landon Dahle, 2026-11-20) | [[Package-Limited Power]], [[Thermal Resistance]] |
