# Flashcards

Anki cards for the things worth memorising: formulas, rules of thumb and definitions. The explanations live in the
concept notes (`concepts/`); each deck's `description` names its note.

## Syncing (close Anki first)

```sh
python tools/nzu/anki/sync_anki.py --suspend-reference --dry-run
python tools/nzu/anki/sync_anki.py --suspend-reference
```

Cards go under the **NZ Motor Control** deck (set in [`course.toml`](../course.toml)). The sync only touches cards
under that deck, so it's safe alongside the Embedded C course's cards. It uses the shared
[NZ University tools](https://github.com/NielsonZoltan/NZ-University-Tools) submodule at `tools/nzu` (after cloning:
`git submodule update --init`). The file format and priority tags (`p1` know cold, `p2` understand, `p3` reference) are
in `tools/nzu/anki/README.md`.

## Decks (learning order)

| # | Deck | Note | Needs |
|---|---|---|---|
| 1.5 | Gate Driver Inputs | [[Gate Driver Inputs - 3-Wire vs 6-Wire]] | nothing |
| 1.6 | Straps | [[Straps]] | 1.5 |
| 1b.1 | Datasheet Ratings | [[Reading Datasheet Ratings]] | nothing |
| 1b.2 | Thermal Resistance | [[Thermal Resistance]] | 1b.1 |
| 1b.3 | PCB Cooling | [[PCB Cooling for SMD Power Packages]] | 1b.2 |
| 1b.4 | Conduction Loss | [[Conduction Loss]] | 1b.2 |
| 1b.5 | Switching Loss | [[Switching Loss]] | 1b.4 |
| 1b.6 | Three-Phase Power | [[Three-Phase Power]] | nothing |
| 1b.7 | Package-Limited Power | [[Package-Limited Power]] | all of the above |
| 2.1 | PWM and Duty Cycle | [[PWM and Duty Cycle]] | nothing |
| 2.7 | Fault Latch | [[Fault Latch]] | 1.5 |
| 3.2 | Two-Shunt Reconstruction | [[Two-Shunt Current Reconstruction]] | 2.1 |
| 4.7 | Space Vector Modulation | [[Space Vector Modulation]] | 2.1, 1b.6 |
| 4.8 | PI Current Loop Tuning | [[PI Current Loop Tuning]] | 4.7 |

Deck numbers follow the note's position in its Map section, leaving gaps for notes without cards yet. Cards for the
other notes are still to write.
