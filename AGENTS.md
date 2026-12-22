# NZ University Motor Control

This course covers BLDC drives, from gate signals and sensing through modulation and current control. Start with [README.md](README.md), [Motor Control - Map.md](<Motor Control - Map.md>), and [CLAUDE.md](CLAUDE.md).

## Editing workflow

- Keep the quantities and assumptions explicit in power calculations. Label per-device, phase, line-to-line, and DC-bus values, and distinguish peak, RMS, and average. Check vendor timing units and pin behavior against the datasheet.
- Keep a worked exercise's notes, flashcards, and source calculations consistent. When editing a published LaTeX exercise, rebuild its PDF with `latexmk -pdf` from the exercise directory and include it with the source change.
- Preserve existing card GUIDs. Use p1 for facts that help catch common mistakes, p2 for transferable reasoning, and p3 for datasheet values and lookups. Keep internal design examples outside this public repo.
- Run `python tools/nzu/vault_check.py`. For flashcards run `python tools/nzu/anki/sync_anki.py --dry-run --suspend-reference` with Anki closed before any requested live sync. Shared tool changes belong in `NZ-University-Tools`. Report any hardware tests actually performed.

For teaching sessions, see [.claude/skills/nzu-teacher/SKILL.md](.claude/skills/nzu-teacher/SKILL.md). Keep the learner's progress in `~/NZ-University/Progress.md` and personal notes out of course commits.
