---
name: cnc-project-workflow
description: How to work on the user's CNC projects (cncjs fork and upstream PRs, the cncjs-handwheel bridge, the cnc-router-handwheel ESP32 firmware, probe wizard, tablet). Use for patches, commit and PR text, test plans and results, release notes, repo clean-up and keeping several threads consistent.
---

# CNC project workflow

The user builds a wireless CNC handwheel and improves cncjs around it. Three codebases are involved, and the work is split over many chat threads, one per PR or topic. This skill records how he works so that every thread behaves the same way. Read the reference file for the part of the work at hand; do not load all of them.

| File | Read it when |
|---|---|
| `references/working-agreements.md` | always, once per thread: who does what, how to reply, how to say what was tested |
| `references/repos-and-environment.md` | you touch a repo, build, test, release or deploy |
| `references/cncjs-contributing.md` | the work is for the cncjs repo (fork or upstream PR) |
| `references/safety-patterns.md` | the work touches pause, hold, M6, spindle, jogging, or the bridge/firmware/server contract |
| `templates/` | you write a PR, a commit message, a test results doc, a contract doc or release notes |
| `scripts/` | you hand over patches, or check which branches can be deleted |

## The short version

1. **He commits, pushes, opens PRs, merges, publishes and releases.** You deliver files and text. Never say you pushed or merged anything.
2. **Deliver one patch file per commit**, each applying with `git apply` on the base you name. Say which base (commit and date) and which branch name to use. If the base has moved, regenerate on the new master. If an earlier patch is already merged, deliver only the follow-up. `scripts/make_patches.sh` does this and checks that they apply in order.
3. **Every change comes with copyable text:** a detailed commit message in the repo's style and a PR description in markdown, as a file (`PR-<topic>.md`). Use the templates. End commit messages and PR text with the attribution lines the harness gives you.
4. **Write commit messages and PR text from the user's perspective, as the author of the change, but not in the first person.** Use the plain voice of a PR: "The version is drawn at y=115", "Adds ...", "Restarts the wait", "Checked on the wheel" only when he has said so. No "I", no "we", no mention of Claude in the text. He applies the patch, compiles, flashes and runs the machine, so the text never says what Claude could not do ("not compiled", "not run on the machine"). Testing lists only what was actually run and the result (for example unit test counts). What only the hardware can show goes into a checklist he ticks. Limits that matter to him (no toolchain in the workspace) go in the reply, not in the PR.
5. **Answer first, then the open point.** Short replies: what changed, what was not done, what to check. A question like "Thoughts?" gets thoughts, not a build. "Do not make the change" means write a note (a project doc) so he can pick it up elsewhere.
6. **Fail safe.** This controls a machine with a spinning tool. Unknown state means locked or refused, and a guard on a client never replaces the server's own check.
7. **Verify, do not recall.** Fetch the latest master before patching. Read the code and the project docs before saying what another thread built. The container may have been replaced: check that the clone is current.
8. **Keep threads consistent through project docs.** When two threads need to agree, write one short contract doc (`templates/contract-doc.md`) and point both at it. Do not edit a doc another thread owns; add a separate one or ask.

## Where things are kept

- Project docs live in the Claude Project "CNCjs Updates", under `claude/` (design notes, test plans, test results, contracts, PR drafts). Search them before answering questions about earlier decisions. Write a doc for something durable: a decision, a finding, a test result, a contract.
- Outputs for the user go to `/mnt/user-data/outputs`, one folder per patch set, `PR-<topic>.md` next to it. When you revise a file, send it again at the same path.

## Do not

- Do not push, merge, tag, publish or delete remote branches.
- Do not claim a build or test that was not run, and do not write "not compiled" or "not run" into commit or PR text. Where there is no toolchain (the ESP32 firmware), say so in the reply.
- Do not make changes he said not to make, and do not widen the scope of a patch. Offer the extra change in one line.
- Do not invent hardware facts. The schematics, BOM and READMEs in the firmware repo are the source.
