## Versions and releases

- Versions are major.minor.patch.build+commit. major.minor.patch is in `version.h` and only `release.py` changes it. Never edit it by hand or as part of a feature or fix.
- The build number is the number of git commits since the version last changed. `build_number.py` writes it to `version_build.h`, which is never checked in. Run `python build_number.py` before every build. It needs the full git history.
- Release only when asked. On a branch: `python release.py patch|minor|major`, then merge the pull request. Then on an updated `master`: `python release.py tag`, and push the tag. Tags look like `v0.2.0`. Details are in `Releasing.md`.
- Never move or delete a tag that has been pushed. Fix the fault and release a patch.
- The release workflow, PR and release notes are in the `cnc-project-workflow` skill (`references/repos-and-environment.md`).
