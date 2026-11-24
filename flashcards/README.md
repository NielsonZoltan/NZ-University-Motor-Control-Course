# Flashcards

Anki cards for the things worth memorising: formulas, rules of thumb and definitions. The explanations live in the
concept notes (`concepts/`); each deck's `description` names its note.

## Syncing (close Anki first)

```sh
python tools/nzu/anki/sync_anki.py --dry-run
python tools/nzu/anki/sync_anki.py
```

Cards go under the **NZ Motor Control** deck (set in [`course.toml`](../course.toml)). The sync only touches cards
under that deck, so it's safe alongside the Embedded C course's cards. It uses the shared
[NZ University tools](https://github.com/NielsonZoltan/NZ-University-Tools) submodule at `tools/nzu` (after cloning:
`git submodule update --init`). The file format and priority tags (`p1` know cold, `p2` understand, `p3` reference) are
in `tools/nzu/anki/README.md`.

## Decks (learning order)

| # | Deck | Note | Needs |
|---|---|---|---|
| 1b.1 | Datasheet Ratings | [[Reading Datasheet Ratings]] | nothing |
| 1b.2 | Thermal Resistance | [[Thermal Resistance]] | 1b.1 |
| 1b.3 | PCB Cooling | [[PCB Cooling for SMD Power Packages]] | 1b.2 |
| 1b.4 | Conduction Loss | [[Conduction Loss]] | 1b.2 |
| 1b.5 | Switching Loss | [[Switching Loss]] | 1b.4 |
| 1b.6 | Three-Phase Power | [[Three-Phase Power]] | nothing |
| 1b.7 | Package-Limited Power | [[Package-Limited Power]] | all of the above |

Cards for the other sections of the map are still to write.
