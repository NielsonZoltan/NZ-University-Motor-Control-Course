---
tags: [concept, safety, power-stage]
status: seed
---
# Isolation Tiers and Creepage

## The idea
An isolation barrier lets a signal or power cross between a **hot** side (bus voltage, switch nodes) and a **cold** side
(MCU, debug probe, people) with no conducting path. Parts come in grades:

| Tier | What it means | TI example (AMC family) | Use when |
|---|---|---|---|
| Functional | Blocks common-mode noise. **Not a safety barrier** | AMC01xx, DEN package | Low voltage, nobody relies on it for shock protection |
| Basic | One safety-rated layer (~3 kVrms) | AMC02xx, D (SOIC-8) | Moderate voltage, plus another measure (enclosure, earthing) |
| Reinforced | Equivalent to double insulation (~5 kVrms) | AMC03xx, DWV (wide SOIC, ≥ 8.5 mm) | A person or a connected PC can touch the cold side at hazardous voltage |

Within a family the pinout stays the same; only the package and grade change. A footprint only takes its own package.

**The PCB matters as much as the part:**
- **Creepage:** distance along the board surface. On ordinary FR4 at pollution degree 2: about 6.4 mm reinforced at
  320 V working, 8 mm at 400 V.
- **Clearance:** distance through air, set by the spikes the bus can see.
- Keep the barrier free of copper on **every** layer: no pours, vias, screws, standoffs or heatsinks across it. A metal
  screw that bridges it cancels it.
- Slots count toward creepage only if ≥ 1 mm wide. Don't count on conformal coating.
- Isolated DC/DC modules are often the weakest link: check their working-voltage rating and creepage too.

## Why it matters
Above about 60 V DC (extra-low-voltage limits), the barrier is what keeps a person, or the PC on the JTAG cable, safe.
Below that it mainly keeps switching noise out of the measurements.

## In our designs
- F28386D board: the barrier lives **entirely on the power board**. The control board is all cold, and J1 carries only
  low-voltage signals, so each power stage chooses its own tier.
- ≤ 48 V bench stage: functional AMC0106M05 modulators (on hand) are acceptable.
- 270 V stage: decisive voltage class C, so IEC 61800-5-1 protective separation applies → **reinforced**, with an 8 mm
  barrier target on all layers (UCC21520 and AMC03xx DWV meet it).
- Debug link: a 3-pin UART header plus an isolated adapter, not a USB-UART chip on the cold ground. That's a second
  layer of protection, not a replacement for the barrier.
- Have a compliance engineer review the final 270 V board.

## Check yourself
- Why is a functional-isolation part fine at 24 V but not at 270 V with a laptop plugged into JTAG?
- Name three things on a PCB that can bridge a barrier even when every isolator is rated correctly.

## My notes


## Sources
- TI SLYY080 (isolation in motor drives, IEC 61800-5-1); TI SLUAAR5 (PCB insulation to IEC 60664).
- *TMS320F28386D Motor Control Board* design doc §10.4, §10B item 2 (Claude project, 2026-10-26).
