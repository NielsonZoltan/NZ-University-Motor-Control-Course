---
tags: [concept, power-stage]
status: seed
---
# Gate Drivers

## The idea
The chip between the MCU's 3.3 V PWM pins and the power switches' gates. A MOSFET gate is a capacitor (tens of nC) that
needs ~10–15 V and amps of peak current to switch fast; an MCU pin can't do that. The high-side switch's source also
sits on the switch node, which swings between 0 and Vbus, so its gate drive has to float with it.

What a motor-control gate driver typically adds:

| Feature | What it does |
|---|---|
| Drive strength | Amps of source/sink current, so the switch spends little time half-on |
| High-side supply | [[Bootstrap Supply|Bootstrap]] or isolated supply for the floating high side |
| Isolation | Carries the PWM across a barrier, so the MCU side stays safe ([[Isolation Tiers and Creepage]]) |
| Hardware dead time | A resistor sets a minimum [[Dead Time]], a backup if firmware misconfigures the timer |
| Interlock | Refuses to turn both outputs of a leg on together ([[Shoot-Through]]) |
| Disable pin | A second, independent off switch ([[Break Input and Safe State]]) |
| UVLO | Holds outputs off if the gate supply sags (a half-on FET overheats) |
| Fault output / DESAT | Smart and IGBT/SiC drivers report short circuits; simple ones don't |

**Inputs:** a dual-input driver takes one signal per switch (INA/INB, "6-wire" for three legs); a single-input driver
takes one PWM per leg and makes the complement and dead time itself ("3-wire"). 6-wire keeps the option of turning both
switches off (a floating phase, needed for six-step and back-EMF sensing). More in
[[Gate Driver Inputs - 3-Wire vs 6-Wire]].

## Why it matters
It's the last thing between firmware and the power stage, and the most common place to add hardware protection.

## In our designs
- **F28386D board, first power stage:** TI **UCC21520** ×3, one per leg. Reinforced isolation (5.7 kVrms), 4 A source /
  6 A sink, DT resistor, active-high DIS (pulled up on the power board, so the stage is disabled by default), VCCI
  3–18 V so it takes 3.3 V logic directly. **No fault pin**, so overcurrent protection comes from
  [[Hardware Overcurrent Trip|CMPSS and SDFM trips]].
- Pick the UVLO variant to match the MOSFET gate drive (8 V UVLO for 10–12 V MOSFETs).
- Don't name nets after the driver's VDDA/VSSA pins: they'd collide with the MCU's analog rail names.
- **MONK carrier:** onsemi NCV51563 ×6, one per leg (CR-02). DT resistor sets a hardware minimum dead time,
  t_DT = 10 ns × RDT (kΩ); the ANB [[Straps|strap]] picks dual or single input; ENA is not latching, so the carrier adds
  a [[Fault Latch]] (NCV51563/D Rev 1 p. 3, 22, 25, via the carrier's datasheet facts). Full write-up still to do.

## Check yourself
- Why does the high-side gate need a supply that floats with the switch node?
- Why have both a timer dead time and a driver dead time?
- With a 3-wire driver, how do you leave a phase floating?

## My notes


## Sources
- TI UCC21520 datasheet; *TMS320F28386D Motor Control Board* design doc §4–4A (Claude project, 2026-10-26).
