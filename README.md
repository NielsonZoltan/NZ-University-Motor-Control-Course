# NZ Motor Control Course

> Part of **[NZ University](https://github.com/NielsonZoltan)**, open courses in firmware and hardware engineering from
> Nielson Zoltan: [Embedded C](https://github.com/NielsonZoltan/NZ-University-Embedded-C-Course) ·
> [Motor Control](https://github.com/NielsonZoltan/NZ-University-Motor-Control-Course) ·
> [Hardware](https://github.com/NielsonZoltan/NZ-University-Hardware-Course).
> Questions and ideas go in [Discussions](../../discussions).

NZ University's motor-control course: how BLDC motors work, the power stage that drives them, making the PWM,
measuring the motor, and closing the control loop. It follows the [Embedded C Course](https://github.com/NielsonZoltan/NZ-University-Embedded-C-Course)
(do that first: timers, interrupts and ADC from it are used here) and has two halves that link to each other:

- **Concepts** (`concepts/`): one note per idea, linked like a wiki, with "Check yourself" questions and a "My notes"
  section for your own words. Start at [Motor Control - Map](Motor%20Control%20-%20Map.md).
- **Labs** (`labs/`): hands-on tasks on real hardware, in the same style as the C course's modules (tasks, concepts,
  example code). See [labs/README.md](labs/README.md).
- **Interactive pages**: sliders and simulations for the ideas that are easier to see than read; listed in
  [Interactive Pages](Interactive%20Pages.md).
- **Flashcards** (`flashcards/`): Anki cards for the formulas and rules worth memorising. See
  [flashcards/README.md](flashcards/README.md).

## Tools
The shared [NZ University tools](https://github.com/NielsonZoltan/NZ-University-Tools) (Anki sync, new-course
scaffold, note template) are a git submodule at `tools/nzu`. After a plain clone: `git submodule update --init`.

## Getting started
1. Clone it with its tools submodule:
   `git clone --recurse-submodules https://github.com/NielsonZoltan/NZ-University-Motor-Control-Course.git`
   (to keep your own notes on GitHub, fork it first and clone your fork).
2. Open the folder in [Obsidian](https://obsidian.md) (free) with *Open folder as vault*, and start at the
   Motor Control - Map note. `[[Links]]` jump between notes; a grey link is a note not written yet. It's all plain markdown,
   so GitHub and any editor can read it too.
3. Optional: load the flashcards into Anki (see [flashcards/README.md](flashcards/README.md)).

## Learn with the AI teacher
Open the course in [Claude Code](https://claude.com/claude-code) and ask it to teach or test you. It starts with the
tests, so you skip what you can already do. Your progress stays in one private file on your computer,
`~/NZ-University/Progress.md`, shared by every course. Notes you choose to write go in [`my-notes/`](my-notes/).

## Writing notes
- New concept: use the template in `_templates/Concept.md` (Obsidian: *Insert template*); it lands in `concepts/`.
- Sections: The idea, Why it matters, In our designs, Check yourself, My notes, Sources.
- Cite datasheets by document number and section (e.g. RM0486 Rev 4 57.2).
- `status:` in the frontmatter: `stub`, `seed` (written, not reviewed), `solid` (reviewed by a person).

## Hardware
- Labs 1–4: the C course's **NUCLEO-L412KB** (its TIM1 is an advanced timer with complementary outputs; check the pin-out
  in the L412 datasheet before wiring), a logic analyser or scope, breadboard parts.
- Labs 5+: a small BLDC motor and a 3-phase gate-driver evaluation board (to be chosen).
- Later: NZ's own [MONK Modules](concepts/MONK%20Modules.md) on a carrier.

## License

- **Code** (C sources, scripts, and everything under `tools/`) is under the [MIT License](LICENSE).
- **Notes and course material** (concept notes, labs, flashcards, READMEs and other text) are under
  [CC BY 4.0](LICENSE-docs). You may share and adapt them, including commercially, if you credit
  NZ University (Nielson Zoltan) and link back to this repository.
- `tools/nzu` is a separate repository ([NZ-University-Tools](https://github.com/NielsonZoltan/NZ-University-Tools)) under its own MIT License.
