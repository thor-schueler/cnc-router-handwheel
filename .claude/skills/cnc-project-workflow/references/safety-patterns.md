# Safety patterns for the pendant, the bridge and cncjs

These are machine controls. A wrong guess here moves a tool or starts a spindle. The rules below were worked out and tested in this project; keep them unless he changes them.

## General

- **Unknown means locked.** If the workflow state, hold reason or Grbl state is not known yet, refuse or hold. A missing field must fail safe and be visible (for example `cncjs.holdReason: null` in `/status`).
- **The server is the authority.** The bridge mirrors cncjs's policy to be polite and to give good messages. It never relies on the server to catch its mistakes, and it never relaxes a limit because the server has the same one.
- **Realtime bytes** (`!`, `~`, `?`, `0x18`, `0x84`, `0x85`, `0x9E`) go through always, but each has meaning only in some Grbl states (`0x9E` spindle stop only in Hold, `0x85` only in a jog).
- **Say why.** A refusal or a drop gives the reason where the operator sees it (wheel message, widget log, Console).

## Pauses

- A paused job has a reason: operator pause, `M0`, `M1`, error, or an `M6` tool change. Only an `M6` pause with Grbl `Idle` and every sent line answered is a place where the operator may jog, probe and re-zero. Everything else stays locked.
- At an `M6` pause cncjs allows read-only queries (`$$ $# $G $I $N`) and, once the machine is at rest, normal commands. While Grbl reports `Jog`, only further `$J=` lines and `jogCancel` are accepted, one unanswered line at a time.
- `feeder:stop` resets the cncjs feeder and drops every queued line. At an `M6` pause under a manual tool change policy the tool change sequence runs through that feeder, so never send `feeder:stop` during a job. Cancel a jog with `jogCancel` alone there.
- Resume restores the spindle and coolant itself (with a spin-up delay) and waits for a running jog to end. Clients must not toggle the spindle between sending Resume and leaving Hold.

## Jogging

- A wheel produces jogs faster than Grbl finishes them. Merge them (same axis, feed and mode: distances add; opposite jogs cancel) and send when the answer to the last one arrives. Never drop detents.
- Normal limit: `jog.maxInFlight` unanswered jogs (protects Grbl's 128-byte receive buffer). At a tool change pause: one.
- A refusal at a tool change pause is "try again shortly" (0.1 s), silently. A run of refusals longer than 3 seconds is a real refusal and is reported.
- Other clients' lines also count as unanswered on the server, so a retry may have a cause that is not the bridge's timing.
- Cancel (`0x85`): discard the held jog, outside a job `feeder:stop` then wait `jog.cancelSettleMs`, then `jogCancel`.

## Console and echo

- Lines the wheel sends often should not clutter the Console: commands go with `echo: false` through `write`. The `spindleStopOverride` command cannot carry that flag.
- `status.pollAfterCommand: false` in the bridge config stops its `?` polling from printing in the Console.

## Firmware

- WiFi and Bluetooth must not initialise at the same time (Guru Meditation). Heap is tight (about 10 to 17 KB free internal): a change that starts the web server, WiFi or Bluetooth in another order needs a heap check on the hardware.
- The screen and input tasks come up first; joining WiFi in configuration mode can take up to about 20 seconds and must not keep the screen dark.
- Tasks that handle input run on core 1, drawing on core 0. One shared transmit path writes whole lines so output from several tasks never interleaves.
