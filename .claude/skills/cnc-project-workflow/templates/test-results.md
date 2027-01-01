# <PR or topic>: test results, <target>, <date>

**Result:** <one sentence: what passes, what fails, what is open.>

## Setup

- Target: <Grbl 1.1h dev board without motors / Marlin simulator / the machine / eagle with the Grbl simulator>
- Build: <branch and commit, rebuilt with `yarn dev` or `build-dev`, how the build was confirmed>
- Settings that matter: <tool change policy, hooks, probe distances, bridge config>

## Results

| Case | Result | Notes |
|---|---|---|
| <A1 ...> | pass / **FAIL** / not run | <what was seen, numbers> |

## Failures

<For each: what happened, what was expected, the cause if known, the patch that fixes it.>

## Retest

<After which patch, what now passes.>

## Open

- <Not tested and why. Behaviour changes the reader should know about.>

State restored afterwards: <board, settings, loaded program, hooks deleted.>
