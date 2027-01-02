# <type>(<scope>): <subject, imperative, no full stop>

<!-- Write it from the user's perspective, but not in the first person (no "I", no "we"): "Adds ...", "The gauge is redrawn ...". -->
<Follow-up to #NN. Only when it is one.>

## Problem

<What was wrong or missing, as the user sees it on the machine or on the wheel. Include the evidence: a log line, a measurement, the file and function where it happens.>

## Change

- **<Area> (`path/to/file`).** <What changed and why. One bullet per behaviour, not per file.>
- **<Area>.** <...>
- **Docs.** <README or Config.md sections touched.>

### Decisions

- <A choice that could have gone the other way, and why this way.>
- <What is deliberately not changed.>

## Testing

- `<command>`: <result and count>. New cases: <what they cover>.
- <Only what was run, with the result. Leave out what Claude could not run (compiling, flashing, the machine); he does those.>

## Checklist

Machine or wheel checks, one observable thing per line, with where to look:

- [ ] <Do this on the machine; this is what you should see; `/status` field to read>
- [ ] <Normal mode / unaffected path still works>

🤖 Generated with [Claude Code](https://claude.com/claude-code)

<session link from the harness reminder>
