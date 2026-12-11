# Agent rules for this repo

## What this is
- Open course in BLDC motor control (follows the Embedded C course): Obsidian vault (concept notes, labs, flashcards); part of NZ University. Details: README.md.
- Owner who approves changes: <!-- TODO -->
- CUI: <!-- TODO owner: none, or what must not leave the repo --> Public repo (MIT code, CC BY 4.0 notes).

## Where things are
- `labs/`: hands-on labs (see labs/README.md). Entry note: `Motor Control - Map.md`.
- `concepts/`: one note per idea, from `_templates/Concept.md`. `flashcards/*.toml`: Anki cards (see flashcards/README.md).
- `course.toml`: course name and Anki root deck, read by the shared tools.
- `tools/nzu`: submodule NZ-University-Tools (Anki sync, vault check, note template), shared by all NZ University courses. Fix shared tools there, never in the copy here.

## How to build, run and check
- After cloning: `git submodule update --init`.
- Check after every change: `python tools/nzu/vault_check.py` (missing notes, unreachable notes, template gaps).
- Flashcards: `python tools/nzu/anki/sync_anki.py --dry-run` before any real sync.

## Rules
- Commit before every editing batch.
- Concept notes keep the template sections; cite sources by document number and section.
- `status:` is `stub`, `seed` (written, not reviewed) or `solid` (reviewed by a person). Never set `solid` yourself.
- Never remove a card's `guid` once stamped; never change `deck_root` before cards are stamped.
- Bump `tools/nzu` only at a checkpoint, commit the bump on its own, then re-run the checks.
- Labs on real hardware: check pin-outs against the datasheet before giving wiring steps; say what was not run on hardware.
- Say what's verified and what isn't.
