# Repos, machines and environment

## Repositories

| Repo | What it is | Notes |
|---|---|---|
| `thor-schueler/cncjs` | his fork of `cncjs/cncjs` | PRs go upstream. Branches `fix/*`, `feat/*` go upstream; `local/*` stays on the fork. A branch he has submitted is kept on the fork under a `done/` prefix. An integration branch is built by a script that merges every local branch starting with `fix/`, `feat/` or `local/`. |
| `thor-schueler/cncjs-handwheel` | the bridge (Node) between the wheel and CNCjs; published to npm as `cncjs-handwheel` | Tests: `node --test test/<file>`. `serialport` may not be installed where Claude works, so `node --check index.js` is the most that can be run for the entry file. `/status` on port 8001 shows the guard state (`cncjs.jobLock`, `cncjs.holdReason`, `guard.*`, `jog.*`). |
| `thor-schueler/cnc-router-handwheel` | ESP32 firmware, hardware files, docs, the wheel's config page (PWA) | Arduino/ESP32. Claude's workspace has no toolchain, so firmware changes are reviewed by reading and are not compiled there. Say so in the reply, not in the PR: he compiles when he applies the patch. Free internal heap is tight (about 10 to 17 KB). WiFi and Bluetooth must not initialise at the same time. |

All three use squash merges. After a squash merge the branch shows as ahead and behind master although its content is in master. `scripts/check_merged_branches.sh` shows which branches are safe to delete.

Master of the two handwheel repos is meant to be protected by a ruleset that requires PRs (required approvals 0, since he merges his own PRs). A version bump therefore goes through a PR too.

## His machines

- `drogon`: Windows 11 with Ubuntu under WSL. He often works on it over ssh with VS Code from another computer, so the repo is not on the machine he is sitting at. cncjs dev instance on port 8000, reachable on the LAN (WSL mirrored networking). A Grbl 1.1h dev board without motors is attached. A Marlin simulator is installed.
- `eagle`: second computer used when travelling, with a Grbl simulator instead of the board (`localhost:8000`).
- The machine: an AnoleX 3030 Evo Pro (1.1 kW spindle) with an MKSK-CNC 7.1 controller board running Grbl 1.1h, driven from CNCjs.
- The Pi (`cnc-pi.lan`) runs cncjs as the systemd service `cncjs.service`. He deploys by building in WSL and copying `dist` over `scp` into the global install at `/usr/lib/node_modules/cncjs`. He prefers typing the sudo password over sudoers rules.
- Caddy on the Pi terminates TLS for the PWA and the wheel's config page.
- He has used the chat rather than Claude Code for cncjs work, so commands and patches have to be easy to copy.

## Testing rigs

- Grbl dev board: for every Grbl step. The repo's Grbl simulator answers some probe moves too early and cannot test a tool change; a timed model or the board is needed there.
- Marlin simulator: for the Marlin column of a PR's test table.
- Machine: last step, with the checklist in the PR text.
- Smoothie and TinyG have no emulator. Rules are checked against the firmware source and the PR asks for testers.

## Releases

- Bridge: bump the version in a PR, merge, then `npm publish`. Right after publishing, `npm update -g` can answer 404 for the tarball for a few minutes (registry propagation). Wait, or install the exact version.
- Firmware: GitHub release with the merged `.bin` (and optionally the `.elf`). Release title and notes in `templates/release-notes.md`.
- Docs: images referenced from README files must exist; check every relative link with a script before handing over.

## Git hygiene he has asked for

- Do not leave stale branches: after a PR is merged, delete its branch (remote and local; `git branch -D` locally because of squash merges). "Automatically delete head branches" is a repo setting worth turning on.
- An accidental push to master is undone with a revert or, if nobody has pulled it, a forced reset plus a coordinated push. Ask whether it was pulled elsewhere first.
