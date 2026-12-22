---
tags: [concept, sensing, position]
status: seed
---
# Hall Sensors

## The idea
Three digital magnetic sensors in the motor, 120° (electrical) apart. Together they give **6 states per electrical
revolution, one per 60°**.

- **Speed** = 60° ÷ time between edges.
- **Angle** = the current 60° sector, interpolated between edges using that speed.

## Why it matters
- Enough for six-step commutation on its own.
- For [[Field-Oriented Control|FOC]] it gives what a sensorless observer can't: a starting angle at zero speed, and a
  speed to cross-check the [[Sliding Mode Observer|observer]] against.

**Two ways to read them:**
1. **Timer capture:** route the three lines into a timer capture unit (STM32 "hall-interface mode", C2000 eCAP), which
   timestamps each edge in hardware.
2. **Plain GPIO interrupts** that read a free-running timer in the handler. Works anywhere, but the timestamp carries
   interrupt latency and jitter.

## In our designs
- On a C2000: GPIO → Input X-BAR → eCAP, plus a GPIO read for the 3-bit state. Put the circuit on the control board, not the
  power board.
- Input conditioning: pull-up (sensors are usually open-collector, 5 V supplied), RC filter, ESD clamp, 5 V → 3.3 V
  level shift. Supply 5 V to the sensor through a fuse or current limit.
- With reinforced isolation, check the motor's Hall-to-winding insulation rating, or isolate the lines.
- With no timer free, Halls can also go on plain interrupts with a timestamp.

## Check yourself
- At 3000 rpm mechanical with 4 pole pairs, how often does a Hall edge arrive?
- What does a Hall state of 000 or 111 mean?

## My notes


## Sources
- General practice and our own design work; not checked against a source.
