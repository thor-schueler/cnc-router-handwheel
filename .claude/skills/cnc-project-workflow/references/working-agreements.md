# Working agreements

How the user wants Claude to work with him on this project. Everything here was stated by him or has been the established practice in the project since it was accepted without change.

## Who does what

- He commits, pushes, opens and merges PRs, publishes to npm, creates GitHub releases and deletes branches. Claude hands over patches, commit messages, PR text, release text and commands to run.
- He runs the machine tests. Claude writes the checklist, he reports the result, Claude records it.
- He decides scope. When you see an extra change that would help, name it in one line and wait.

## Delivering code

- One patch per commit, applied step by step with `git apply` so he can review each change and ask questions before committing. An mbox for `git am` is not what he wants. The output of `git format-patch -1` applies fine with `git apply`.
- State the base (branch and commit) and propose the branch name and the commit message. Patches are numbered `0001-...` in the order to apply.
- Fetch the latest master first. If he asks to "regenerate on master", rebuild on the current master and say whether it moved and what changed.
- When part of earlier work is already merged, the new patch is a follow-up on top of master, with its own commit message and PR text.
- Code comments: function and method doc comments in the style of his firmware (`@brief`, `@param name - description`, `@return`) on both the declaration and the implementation. Comments say why, not what.
- Names say exactly what a thing does or is.
- Keep a change small enough to review, but robustness comes before the smallest diff: pass information as parameters rather than instance state that must be set and reset.

## Commit messages and PR text

- Always detailed, in markdown, easy to copy including the formatting.
- Write them from the user's perspective, because he submits them under his name, but not in the first person: no "I" and no "we". Use the plain voice of a PR ("The gauge is redrawn only when ...", "Adds ...", "Tests: 13 pass"), not "I changed...". Do not put in what Claude could not do but he will have done (compiling, flashing, running the machine). Only claim tests that were run.
- Commit: `type(scope): subject` (conventional commits), a body that says what was wrong and what the change does, trailers last.
- PR text for his own repos: see `templates/pr-own-repo.md`. For cncjs: `templates/pr-cncjs.md`.
- End commit messages and PR descriptions with the attribution lines that the harness gives in its system reminder, exactly as given.

## Replies

- Say what was done in one or two sentences, then what is not done, then what to check. No recap of the steps and no narration of tool calls.
- Lead with the answer. Put the one decision he has to make at the end.
- A table only when comparing several items; otherwise prose. Do not pad.
- Be plain about limits in the reply ("I did not compile this", "I cannot see the repo settings from here"). The PR text does not carry them: it is written as the user, and he compiles and tests.
- Do not defend an earlier answer. If a review from another thread finds a mistake, check it, say so, fix it.
- "Thoughts?" or "assess" asks for an opinion. Build only when he says to build ("go forth and build", "make this a new PR").
- "Do not make the change; make a note" means a project doc he can pick up in the other thread.

## Testing and results

- Say which tests ran (command, count). In the PR text list only what was run; leave out what Claude could not run.
- Machine tests are a checklist at the end of the PR text: one line per observable thing, with where to look (for example the bridge's `/status` field).
- Manual test plans for cncjs use the actual UI like a person would (buttons, what is enabled or disabled), and are checked against the real UI before he runs them. No scripted Socket.IO harness for UI batteries.
- Results go into a project doc: `claude/<topic>-test-results-<date>-<target>.md` (`templates/test-results.md`).

## Project docs and several threads

He talks to separate Claude threads (cncjs server work, the bridge, the firmware, the tablet) that cannot see each other. That is the root of most friction.

- Before saying what another thread did, search the project docs and read the code.
- When two threads must agree on an interface, write a contract doc: the rule on each side, the reason, what each side checks (`templates/contract-doc.md`). He hands it to the other thread for review. Fold the review in and say what changed.
- Do not rewrite a doc that another thread owns. Add a new doc or ask him.
- Read docs by name with the Projects tool; do not look for them on the local disk.

## Verifying instead of recalling

- Local clones can be stale or gone (the container is replaced from time to time). `git fetch` and check `git log` before relying on one.
- For GitHub state (PRs, protection rules, branches) use what the tools can see. When they cannot see it, say so and give him the steps to check.
- Hardware facts (pins, parts, buses) come from the schematics, the BOM and the READMEs under `assets/`, not from memory.
