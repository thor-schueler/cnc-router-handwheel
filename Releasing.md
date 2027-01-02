# Versions and releases

A version of the firmware looks like `0.2.0.12+a1b2c3d`. It is shown in the startup log of the wheel (`Firmware Version: ...`).

| Part | Example | Where it comes from | When it changes |
|---|---|---|---|
| major.minor.patch | `0.2.0` | `version.h`, in git | Only at a release, through `release.py` |
| build | `12` | `build_number.py`: number of git commits since the version last changed | With every commit |
| commit | `a1b2c3d` | `build_number.py`: short git hash | With every commit |
| `*` at the end | `a1b2c3d*` | `build_number.py` | Present if tracked files had uncommitted changes |

The rules behind it:

- **A build changes no file that is in git.** The build number goes to `version_build.h`, which git ignores. There is no counter to check in and nothing to conflict in a merge.
- **The same commit always gives the same number**, on any computer and in the automatic build.
- **The commit that sets the version is build 0.** A released build is therefore `0.2.0.0`.
- **Nobody edits the version by hand.** Features and fixes never touch it. Only `release.py` does, in a commit of its own.
- **Release tags are `v` plus major.minor.patch**, such as `v0.2.0`. The tag is annotated and sits on the commit that brought the version into `master`.
- **The scripts never push.** Publishing stays a deliberate step.

The number alone does not identify a build. Two branches can have the same number, and squashing a pull request turns several commits into one, so the number on `master` can be lower than it was on the branch. Always look at the commit as well.

## How the pieces fit together

```
version.h          in git        major, minor, patch      written by release.py
version_build.h    ignored       build number, commit     written by build_number.py before each build
version.cpp        in git        turns version_build.h into two constants
```

Only `version.cpp` includes `version_build.h`, so a new commit recompiles one small file. If `version_build.h` is missing, `version.cpp` stops the compile with a message that says what to run.

`python build_number.py` has to run before each compile. In VS Code with the Arduino extension the `prebuild` entry of `.vscode/arduino.json` does that. With the Arduino IDE or on the command line, run it by hand first. The automatic build runs it too. It needs the full git history (`git fetch --unshallow` in a shallow clone). A ZIP download has no history: the build number is then 0 and the commit `unknown`.

## Making a release

Choose `patch` for fixes, `minor` for new features and `major` for changes that break something for the user. `release.py` raises that part and sets the parts after it to 0. `master` is protected, so a release goes through a pull request that contains nothing else.

```
git checkout master
git pull --tags
git checkout -b release/v0.2.0
python release.py minor
git push -u origin release/v0.2.0
```

This commits `version.h` as `chore(release): 0.2.0`. It does not tag yet, because merging a pull request can create a different commit. Open the pull request with the same text as its title and merge it. Then tag what arrived on `master`:

```
git checkout master
git pull --tags
python release.py tag
git push origin v0.2.0
```

`release.py tag` finds the commit that brought in the version, and tags the right one even if other work was merged in the meantime.

Build from the tag, not from whatever is checked out:

```
git checkout v0.2.0
python build_number.py
```

It must print `0.2.0.0+` and the commit, with no `*`. Compile, test the result, then open `https://github.com/thor-schueler/cnc-router-handwheel/releases/new?tag=v0.2.0`, write the release notes and attach the compiled `.bin`. No workflow creates the release. Useful headings for the notes are New, Fixed, Known limits and Updating (what happens to stored settings).

## If something goes wrong

| Situation | What to do |
|---|---|
| `release.py` ran with the wrong part, nothing is pushed | Check with `git log -1` that the last commit is the release commit. If it was tagged, run `git tag -d v0.2.0`. Then run `git reset --hard HEAD~1`, which discards that commit and any uncommitted changes. |
| A fault is found after the tag was pushed | Leave the tag alone. Fix the fault and release a `patch`. |
| "There are uncommitted changes" | Commit or stash them. The release commit should only contain the version. |
| "The tag already exists" | That version is already released, or the tag was left over from a failed attempt. |
| "This clone has no full history" | Run `git fetch --unshallow`. In GitHub Actions, set `fetch-depth: 0`. |

Do not try out `release.py` in the real repository, because it makes a real commit and, on `master`, a tag. `test/tests/test_version_scripts.py` covers it in temporary repositories: `python -B test/tests/test_version_scripts.py`.
