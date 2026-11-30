---
tags: [concept, power-stage]
status: seed
---
# Bootstrap Supply

## The idea
A cheap way to power the floating high-side gate driver. A diode and capacitor hang off the low-side supply (e.g. 12 V):

```
12 V ──►|── diode ──┬── VBOOT (high-side driver supply)
                    ═  bootstrap cap
switch node ────────┴── (high-side driver ground)
```

When the low-side switch is on, the switch node sits at ground and the cap charges to ~12 V. When the high side turns
on, the switch node rises to Vbus and the cap rises with it, so the high-side driver still has 12 V across it.

**The catch:** the cap only recharges while the low side is on.
- **100 % duty doesn't work:** cap the maximum duty (e.g. 95 %) so every leg gets a low-side refresh each period.
- **At start-up the cap is empty:** precharge by turning the low sides on briefly.
- **With PWM off, the rail decays.**

Not to be confused with a bootstrap (strap) *pin*: see [[Straps]].

## Why it matters
It removes three isolated supplies from a 3-phase inverter, at the cost of firmware rules.

## In our designs
The F28386D board's first power stage goes further and also powers each phase's current sensors (modulator + isolated
amp, ~15 mA) from that phase's bootstrap rail through a 5 V LDO, as TI's BP-AMC0106 board does. On a 10 µF cap at
20 kHz that's ~75 mV droop per period, fine while switching. Consequences: precharge before offset calibration, cap the
duty, and accept no current sensing while the stage is disabled.

## Check yourself
- Work out the droop: 15 mA load, 50 µs period, 10 µF. What if PWM drops to 5 kHz?
- Why can't a bootstrap-fed current sensor measure current at standstill with PWM off?

## My notes


## Sources
- *TMS320F28386D Motor Control Board* design doc §10B O-07, §13.1 (Claude project, 2026-10-26).
