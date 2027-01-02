<!-- Write it from the user's perspective, but not in the first person (no "I", no "we"): "Adds ...", "The console shows ...". List only tests that were run. Title: type(scope): subject, for example feat(widgets/Console): honor echo: false to hide a command and its reply.
     Open the PR first, then add .changeset/cncjs-pr-<number>.md on the same branch. Chore PRs get no changeset. -->

## Summary

<Two or three sentences: what the user can now do or what no longer goes wrong. Related: #NNN.>

## Changes

- **<Area>**: <what changed, in the code's own terms>
- **<Area>**: <...>
- **Tests**: <files and what they cover; new Jest files start with `/* eslint-env jest */`>

## Testing

| Where | Result |
|---|---|
| `yarn lint` | <unchanged from master / N warnings> |
| `yarn test` | <suites and tests> |
| `yarn build` | <ok> |
| Grbl dev board | <what was run, result> |
| Marlin simulator | <result or "not tested">  |
| Smoothie, TinyG | <not testable: no emulator. Rules checked against the firmware source: ...> |
| Grbl machine | <result or "not yet"> |

## Motivation

<Why this approach. The alternative that was considered and why it was not taken (especially anything controller-specific). What this PR deliberately does not cover.>
