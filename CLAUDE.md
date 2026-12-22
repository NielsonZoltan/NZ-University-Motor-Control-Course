# Agent rules for this repo

## What this is
- Open course in BLDC motor control (follows the Embedded C course): Obsidian vault (concept notes, labs, flashcards); part of NZ University. Details: README.md.
- Owner who approves changes: <!-- TODO -->
- CUI: none. Public repo (MIT code, CC BY 4.0 notes).

## Where things are
- `labs/`: outline in labs/README.md; each lab gets `lab_NN_<name>/` with a README and `examples/`. Worked exercises get their own folder (e.g. `fet-power-exercise/`). Entry note: `Motor Control - Map.md`.
- `concepts/`: one note per idea, from `_templates/Concept.md`. `flashcards/*.toml`: Anki cards (see flashcards/README.md).
- `Sources and Reading.md`, `Interactive Pages.md`: add a row when citing a new source or page.
- `course.toml`: course name and Anki root deck, read by the shared tools.
- `tools/nzu`: submodule NZ-University-Tools (Anki sync, vault check, note template), shared by all NZ University courses. Fix shared tools there, never in the copy here.
- `.claude/skills/nzu-teacher/`: the AI teacher, a copy of `templates/teacher/SKILL.md` in NZ-University-Tools (change it there). If the user is learning rather than editing the course, use it. `my-notes/` is the learner's own, and progress stays outside the repo in `~/NZ-University/Progress.md`: don't commit personal progress to this repo.

## How to build, run and check
- After cloning: `git submodule update --init`.
- Check after every change: `python tools/nzu/vault_check.py` (missing notes, unreachable notes, template gaps; report only, never fails).
- Flashcards: `python tools/nzu/anki/sync_anki.py --dry-run` before any real sync.
- LaTeX write-ups: `latexmk -pdf` in the exercise folder; commit the PDF with the `.tex`.

## Rules
- Commit before every editing batch.
- Public repo: no internal design data, prices or customer names; cite internal docs by title/ID only.
- Concept notes keep the template sections; cite sources by document number and section.
- `status:` is `stub`, `seed` (written, not reviewed) or `solid` (reviewed by a person). Never set `solid` yourself.
- Never remove a card's `guid` once stamped; never change `deck_root` before cards are stamped.
- Bump `tools/nzu` only at a checkpoint, commit the bump on its own, then re-run the checks.
- Labs on real hardware: check pin-outs against the datasheet before giving wiring steps; say what was not run on hardware.
- Say what's verified and what isn't.
