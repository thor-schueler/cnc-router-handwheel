# Working on cncjs

For the cncjs repo (his fork `thor-schueler/cncjs` and PRs to `cncjs/cncjs`). The maintainer is `cheton`. The user is a contributor and wants to become a collaborator, so review quality matters more than speed.

## Repo skills first

The cncjs checkout has its own skills in `.claude/skills`. Use them in every thread on this project:

- `cncjs-workspace`: workspace, widgets, layout, modal and connection-state changes
- `cncjs-controller`: controller, connection, command and state changes
- `cncjs-pr`: commit messages, PR text, changesets
- `cncjs-patterns`: anything else

They only register when the repo is the working directory. If the Skill tool cannot load them, read the `SKILL.md` files directly from the checkout.

## What the maintainer asks for

- **Names that say exactly what a thing does.** A check that returns a boolean is `isRealtimeCommand()`, not `toRealtimeCommand()`.
- **Generalised solutions.** Approaches tied to one controller (Grbl) have been rejected. Work across Grbl, Marlin, Smoothie and TinyG, or say clearly what each controller does and what is left out.
- **Opt-in or opt-out settings** make a behaviour change easier to accept.
- **Robust, with less state.** Pass information as parameters of the call it belongs to (`close(callback, { lost: true })`) rather than instance fields that must be set and reset, even when signatures change in several places.
- **Tests.** Jest test files start with `/* eslint-env jest */`. Put tests in the file of their subject, not a catch-all file. Run `yarn lint`, `yarn test`, `yarn build`, and report the numbers.
- **Changesets.** User-visible changes need `.changeset/cncjs-pr-<number>.md` with the real PR number (open the PR first, then add the file). Bump `patch` (recent entries use it for features too). Double-quoted `"cncjs"` frontmatter, first line a conventional summary. Chore PRs (lint, i18n clean-up) get no changeset.
- **PR body sections, in this order:** Summary, Changes, Testing, Motivation. A Migration section only when something breaks.
- **Commit and PR titles** are conventional: `feat(widgets/Console): ...`, `fix(controller): ...`.

## Testing

- UI test batteries use the real UI like a person: button clicks, what is enabled or disabled. Check the plan against the real UI before handing it over.
- Server behaviour is tested with unit tests plus the Grbl dev board and the Marlin simulator. Smoothie and TinyG have no emulator: check reply rules against the firmware source and say so.
- The PR carries a test table (Grbl dev board / Marlin simulator / Grbl machine) and, for large PRs, a size table.

## Process

- Open PRs from branches named `fix/...` or `feat/...`. Fork-only changes go on `local/...`.
- Keep the submitted branch as `done/<name>` on the fork.
- As of 2026-12-24 he planned no new upstream PRs unless urgent, until the maintainer has caught up with the queue. Check the project docs for the current state before proposing a new PR.
- The maintainer answers PRs, rarely questions. Write PR text so it needs no discussion: motivation, the alternative that was considered and why it was not taken, what is not covered.
