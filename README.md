# NZ Motor Control Course

NZ University's motor-control course. It follows the [Embedded C Course](https://github.com/NielsonZoltan/NZ-University-Embedded-C-Course)
(do that first: timers, interrupts and ADC from it are used here) and has two halves that link to each other:

- **Concepts** (`concepts/`): one note per idea, linked like a wiki, with "Check yourself" questions and a "My notes"
  section for your own words. Start at [[Motor Control - Map]].
- **Labs** (`labs/`): hands-on tasks on real hardware, in the same style as the C course's weeks (tasks, concepts,
  example code). See [labs/README.md](labs/README.md).
- **Interactive pages**: sliders and simulations for the ideas that are easier to see than read; listed in
  [[Interactive Pages]].
- **Flashcards** (`flashcards/`): Anki cards for the formulas and rules worth memorising. See
  [flashcards/README.md](flashcards/README.md).

## Tools
The shared [NZ University tools](https://github.com/NielsonZoltan/NZ-University-Tools) (Anki sync, new-course
scaffold, note template) are a git submodule at `tools/nzu`. After cloning: `git submodule update --init`.

## Reading it
The whole repo is an **Obsidian vault**: in Obsidian, *Open folder as vault* on this folder. `[[Links]]` jump between
notes, the graph view shows how concepts connect, and a link to a note not written yet shows grey (click it to create
it). It's all plain markdown, so GitHub and any editor read it too, minus the link jumping.

## Writing notes
- New concept: use the template in `_templates/Concept.md` (Obsidian: *Insert template*); it lands in `concepts/`.
- Sections: The idea, Why it matters, In our designs, Check yourself, My notes, Sources.
- Cite datasheets by document number and section (e.g. RM0486 Rev 4 57.2).
- `status:` in the frontmatter: `stub`, `seed` (written, not reviewed), `solid` (reviewed by a person).

## Hardware
- Labs 1–4: the C course's **NUCLEO-L412KB** (its TIM1 is an advanced timer with complementary outputs; check the pin-out
  in the L412 datasheet before wiring), a logic analyser or scope, breadboard parts.
- Labs 5+: a small BLDC motor and a 3-phase gate-driver evaluation board (to be chosen).
- Later: NZ's own [[MONK Modules]] on a carrier.

## License

- **Code** (C sources, scripts, and everything under `tools/`) is under the [MIT License](LICENSE).
- **Notes and course material** (concept notes, labs, flashcards, READMEs and other text) are under
  [CC BY 4.0](LICENSE-docs). You may share and adapt them, including commercially, if you credit
  NZ University (Nielson Zoltan) and link back to this repository.
- `tools/nzu` is a separate repository ([NZ-University-Tools](https://github.com/NielsonZoltan/NZ-University-Tools)) under its own MIT License.
