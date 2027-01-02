# Configuring the handwheel

The handwheel has a small configuration web page. It is where you give the wheel its WiFi, change what the keys send, and choose how it behaves when it is connected to the CNCjs bridge or straight to a sender such as Candle 2. The page runs on the ESP32 itself, so nothing needs to be installed on the computer, and it can be installed as an app (a PWA) if you put a small HTTPS proxy in front of it, see [Installing as an app](#installing-as-an-app-pwa).

<table align="center">
  <tr>
    <td valign="top" width="48%">

**Contents**

1. [Opening the page](#opening-the-page)
2. [WiFi and Bluetooth](#wifi-and-bluetooth)
3. [Commands](#commands)
4. [Connection settings](#connection-settings)
5. [Saving](#saving)
6. [Installing as an app (PWA)](#installing-as-an-app-pwa)
7. [Why there is no HTTPS on the wheel](#why-there-is-no-https-on-the-wheel)
8. [Caddy as the HTTPS proxy](#caddy-as-the-https-proxy)
9. [Security](#security)
10. [Troubleshooting](#troubleshooting)

   </td>
   <td align="center" width="52%">
     <a href="assets/docs/config.png"><img src="assets/docs/config.png" width="420" alt="The configuration page, installed as an app"></a><br>
     <sub>The configuration page, here running as an installed app. Click to enlarge.</sub>
   </td>
  </tr>
</table>

## Opening the page

The wheel joins your WiFi as a station and serves the page on port 80:

```
http://cnc-handwheel/        (the host name from the page, default "cnc-handwheel")
http://<ip address of the wheel>/
```

Whether the host name resolves depends on your router (the wheel announces it with DHCP; it does not run mDNS). Giving the wheel a fixed address in the router is the most reliable option, and it is also what you need for the [proxy](#caddy-as-the-https-proxy). 

### First start, or when the WiFi is not available

The screen is up while the wheel joins: the status line says `Configuration mode: joining WiFi <name>...` and then shows the address of the page (or of the access point). Joining takes a few seconds, and up to about 20 seconds when the network is slow or gone. With no WiFi stored, or if the stored network cannot be joined after a few attempts, the wheel starts its own access point instead, named `cnc_hand_wheel` (the name and the password are `ACCESS_POINT_NAME` and `ACCESS_POINT_PWD` in [`src/config/config_page.h`](src/config/config_page.h); change the password before you build your own). Join it from a phone or computer, open `http://192.168.4.1/` (the default address of an ESP32 access point), enter the WiFi name and password, save, and restart the wheel. It then joins your network as a station. While the access point is on, the wheel does not connect to any other WiFi, except for this: if a WiFi is stored, the wheel tries it again every 2 minutes (`AP_RETRY_MS` in [`main.cpp`](main.cpp)), so a router that was still starting when the wheel booted is found later without a restart. It tries only while nobody is connected to the access point and no Bluetooth client is connected, so it never interrupts anyone using the page or a host using the wheel. A try takes the access point down for up to about 20 seconds and brings it back if the join fails. When the join works, the wheel continues as after a normal start and the page is served at the address the status line shows. With no WiFi stored there is nothing to retry.

> [!NOTE]
> While a Bluetooth host is connected, the wheel can pause its WiFi to give its memory and radio to Bluetooth (see below). The page is then not reachable. Disconnect Bluetooth, or plug in USB if the bridge is set up for it, and wait for the resume delay.

## WiFi and Bluetooth

| Setting | What it does |
|:--|:--|
| **Enable WIFI** | Turns the station on. Without it the page cannot be reached at all, so leave it on unless you need the radio for Bluetooth only |
| **Host Name** | Name the wheel uses on the network (`cnc-handwheel`) |
| **Wlan Name (SSID)**, **Password** | The network to join. The page shows the password as dots, but see [Security](#security) |
| **Enable Bluetooth** | Turns the Bluetooth serial (SPP) link on |
| **Bluetooth Device Name** | The name the bridge or Candle sees when pairing (`CNC Handwheel`) |
| **Let WIFI sleep between packets** | Modem sleep. Saves power and lets Bluetooth share the radio better. The page answers a little slower. Takes effect when you save |
| **Pause WIFI while a Bluetooth host is connected** | Gives back the memory WiFi uses (about 24 KB) and keeps WiFi and Bluetooth from competing for the radio |
| **Pause WIFI after Bluetooth has been connected for (s)** | Delay before WiFi is stopped (default 10) |
| **Resume WIFI after Bluetooth has been gone for (s)** | Delay before WiFi comes back after the host left (default 30) |
| **Wait for the time server after the boot for at most (s)** | WiFi is not paused before the time has been set from the time server, or this long after the boot if it never answers (default 60) |

The wheel has very little free memory when WiFi and a Bluetooth client are both active, which is why pausing WiFi is on by default. If you only ever use USB, or never need the page while working, this has no downside; if you want the page available while the bridge is connected over Bluetooth, turn pausing off and expect less headroom.

## Commands

The middle section is a table of twelve command slots. Each slot belongs to one key of the handwheel and has:

| Column | Meaning |
|:--|:--|
| **Name** | Label of the command, used in the log |
| **Command** | The gcode that is sent when the key is pressed |
| **Alternate Name**, **Alternate command** | Optional. If filled in, the key **toggles**: the first press sends *Command*, the next press sends *Alternate command*, then back. The default *Start Spindle* / *Stop Spindle* pair is an example |
| **Zero X / Y / Z** | After the command has been sent, the wheel sets its own position counter for the checked axes to zero (when the position comes from the bridge's status, the display follows the machine instead). Use it for commands that zero an axis in the machine (Zero Z, Zero XY, Probe) |

### What goes in a command

* **One line per gcode line.** A command can have several lines. In the text box, the line break is shown as `[CTRL]+J`, so `G92.1[CTRL]+JG10 L20 P1 X0Y0` sends two lines.
* **Comments** start with `;` and are ignored by the machine; use them to say what the command is for.
* **Control characters** are written `[CTRL]+` followed by a letter. The reset command is `[CTRL]+X`, which is the Grbl soft reset byte `0x18`; the jog cancel is `0x85` and is sent by the firmware itself.
* **Leave a slot free** by keeping `; Command 10 not defined`.

### The default commands

| Slot | Name | Command (shortened) |
|:--|:--|:--|
| 1 | Zero Z | `G92 Z0` |
| 2 | Zero XY | `G92.1`, `G10 L20 P1 X0Y0`, `G92 X0Y0`, `G54`: zero X and Y and set the origin of work coordinate system G54 |
| 3 | Probe Z | `G4P3 G21G91G38.2Z-30F80`, then a second slow probe, `G92 Z0`, and a retract |
| 4 | Homing | `$H` |
| 5 | Restore Origin | `G54 G90 G0X0Y0`: go to the G54 origin |
| 6 | Start Spindle / Stop Spindle | `M3 S6000` / `M5`. With the bridge in the path the wheel picks `M3` or `M5` from the machine's real spindle state, so it stays in step when the spindle is switched from CNCjs |
| 7 | Reset | `[CTRL]+X` |
| 8 | Unlock | `$X` |
| 9–12 | not defined | `; Command 9 not defined` and so on |

Slots 9 to 12 are free. The screen shot shows a ninth slot, *Probe with Block*, that was added on the page for a different probing routine (`G4P3 G91G21G38.2Z-50F100 …`). The text of a command is shown in full on the page; the table above is shortened. Review the probing commands (distances, feed rates, the retract height) against your own touch plate and machine before you use them.

> [!WARNING]
> The commands are sent as they are. A job that is paused in CNCjs must not receive them; the [bridge](https://github.com/thor-schueler/cncjs-handwheel) has a job guard that holds back commands that would end up in the middle of a program, while a job is running or paused. Without the bridge the sender decides.

## Connection settings

| Setting | What it does |
|:--|:--|
| **Serial Connection Baudrate** | Speed of the USB and Bluetooth serial link, default 115200. It must match the speed the bridge or Candle uses. Changing it **restarts** the wheel when you save. Rates above 115200 depend on the UART clock, see the [note in the README](README.md#important-note-uart-clock-and-230400-baud) |
| **Cancel the jog (0x85) when the wheel changes direction or axis** | Sends a Grbl jog cancel when you turn the wheel the other way or change the axis. Useful when the wheel talks straight to the controller. Leave it off with the bridge, which already merges opposite jogs |
| **Take the X, Y and Z position from the status the host sends** | With the bridge between the wheel and CNCjs, the display shows where the machine really is and the wheel stops counting detents itself while status keeps arriving. Needs `status.format = grbl` in the bridge config. Without status, or with this off, the wheel counts locally |
| **Do not send log lines to the host** | Stops the wheel from writing its log into the serial link. Use it when a program that is not the bridge is on the other end |
| **Do not send the status report to the host** | Stops the periodic `(MSG, [HW:…])` report (battery, charging, time to empty or full, state, heap and stack) |

The last two are for a direct connection to a sender such as Candle that does not know these lines. With the bridge, leave them off: the bridge uses the log and the status for its health reporting and the CNCjs widget.

## Saving

**Save Configuration** writes everything to the wheel's flash. Most settings apply at once; WiFi settings apply on the next connection, and a changed baud rate restarts the wheel. After the save the page reloads. The blue line at the bottom ("Successfully connected to WiFi!") only tells you that the wheel is on your WiFi; it appears whenever it is.

## Installing as an app (PWA)

The page can be installed as an app on a desktop or a tablet, so it opens in its own window like the screen shot above and has an icon. It does this with a manifest, icons and a small service worker that the wheel serves itself:

| File on the wheel | Purpose |
|:--|:--|
| `/manifest.webmanifest` and `/icons/*` | Name, colours and icons of the app |
| `/sw.js` | Service worker: shows an *offline* page instead of an error when the wheel is switched off, out of WiFi range or has paused WiFi, and tells you when a save did not arrive |
| `/offline.html` | The page shown in that case |

Browsers only install apps and only run service workers on pages served over **HTTPS** (or from `localhost`). The wheel serves plain HTTP, so you need something that terminates TLS in front of it: a small reverse proxy on a machine that is always on, for example the Raspberry Pi that runs CNCjs and the bridge.

> [!NOTE]
> On a desktop, Chrome and Edge have a flag that treats a given HTTP address as secure (`unsafely-treat-insecure-origin-as-secure`). It lets you install the page, but that is a workaround: the installed app does not get updates and does not show the offline page. With a proxy it works as it should.

Once the proxy is running:

1. Open the proxy address, for example `https://cnc-pi.lan:8443/`, in Chrome or Edge. The browser must trust the certificate, see [Caddy](#caddy-as-the-https-proxy).
2. Use the install icon in the address bar, or the menu entry *Apps → Install this site as an app* (Edge: *Apps → Install Handwheel Configuration*). On Android use *Install app* from the menu.
3. Start it from the icon. The window shows the configuration page; if the wheel is off, the offline page appears with a *Try again* button.

To ship a change to the service worker or the offline page, edit the files in [`assets/pwa`](assets/pwa), raise `VERSION` in `sw.js`, run `python3 tools/generate_pwa_assets.py` to rebuild `src/config/pwa_assets.h`, and flash the wheel. Browsers pick up the new worker the next time the app starts.

## Why there is no HTTPS on the wheel

It would be simpler for the user if the wheel served HTTPS itself. It does not, deliberately:

* **Memory.** The ESP32 in the wheel has roughly 17 KB of free heap with WiFi alone and about 10 KB while a Bluetooth client is connected, and the firmware already pauses WiFi to protect the Bluetooth link. A TLS handshake and session need tens of kilobytes at the moment of the connection. That would push the wheel into the low-memory range where Bluetooth and the jog commands suffer, and jogging must never be put at risk for a settings page.
* **The library.** The asynchronous web server used for the page runs on a TCP layer that has no TLS in the standard build. TLS would need a separate fork or a different, blocking web server, and both cost more memory and CPU time on a processor that is also driving the display and the wheel.
* **Certificates.** A browser only trusts a certificate from an authority it knows, issued for a name. A device on a home network has a private address and no public name, so the usual free certificates are not available. A certificate signed by the wheel itself gives a warning on every device, would have to be generated on the device or flashed into it, and would have to be replaced when it expires.
* **One place for security.** A proxy gives you one place to manage the certificate, the access rules and the logs for the wheel and for CNCjs, instead of key material inside a battery-powered device.

So the wheel stays a plain HTTP server that is only meant for the local network, and the proxy adds what browsers require.

## Caddy as the HTTPS proxy

[Caddy](https://caddyserver.com/) is a good fit: it is one small binary, runs well on a Raspberry Pi, and has a built-in certificate authority for private names. If you already run Caddy for CNCjs, add one more site. [`tools/Caddyfile.snippet`](tools/Caddyfile.snippet) is the starting point:

```caddyfile
# Replace the host names with your own and the address with the wheel's.
cnc-pi:8443, cnc-pi.lan:8443, cnc-pi.local:8443 {
	tls internal

	# the configuration page, served by the ESP32
	reverse_proxy 192.168.1.107:80 {
		transport http {
			dial_timeout 3s
			response_header_timeout 8s
		}
	}
}
```

* **`tls internal`** makes Caddy issue the certificate itself from its own local certificate authority, so no public host name or internet access is needed.
* **Port 8443** keeps the site next to another one on port 443.
* **The address** is the wheel's, and should be a fixed one (reserve it in the router).
* **The two timeouts** make Caddy answer `502`/`504` quickly when the wheel is switched off or has paused WiFi. The service worker turns those answers into the offline page.

Install Caddy (`sudo apt install caddy` on Raspberry Pi OS or Debian), put the site into `/etc/caddy/Caddyfile` and run `sudo systemctl reload caddy`.

### Trusting the certificate

A certificate from Caddy's local authority is only trusted by devices that have the authority's root certificate:

1. On the Pi, find the root certificate. With the Debian package it is `/var/lib/caddy/.local/share/caddy/pki/authorities/local/root.crt`. (`sudo caddy trust` installs it on the Pi itself.)
2. Copy it to the computer or tablet and import it as a trusted root: on Windows, double click it and put it into *Trusted Root Certification Authorities*; on Android, install it as a *CA certificate* in the security settings; on macOS add it to the keychain and set it to *Always Trust*.
3. Restart the browser and open the address again. There should be no warning.

### Optional: ask for a password

The page has no login of its own, see below. Caddy can add one:

```caddyfile
	basic_auth {
		wheel <output of: caddy hash-password>
	}
```

## Security

* The page has **no authentication**. Anyone who can reach the wheel's address on your network can read and change the configuration, including the key commands. Keep the wheel on a network that you trust, and do not forward its port or the proxy's port to the internet.
* The WiFi password is part of the page that the wheel sends: it is shown as dots, but the value is in the HTML. Over plain HTTP that is visible to anyone on the network who is listening, which is a second reason to use the HTTPS proxy and to open the page only through it.
* The commands you save are sent to your machine. Treat the page as having the same access as the keys.

## Troubleshooting

| Symptom | What to check |
|:--|:--|
| The page does not open | Is the wheel switched on and on the WiFi (the display shows the WiFi icon)? Is a Bluetooth host connected? Then WiFi is paused; disconnect it and wait for the resume delay |
| The page is slow | Turn off *Let WIFI sleep between packets*, or reload. The wheel's web server is small and does best with one request at a time |
| The host name does not resolve | Use the IP address, or add a DNS entry or a fixed lease in the router |
| Browser warns about the certificate | The root certificate of Caddy is not installed on that device, see [Trusting the certificate](#trusting-the-certificate) |
| No install option | The page must be opened over HTTPS with a trusted certificate. Check that `/manifest.webmanifest` and `/sw.js` load through the proxy |
| An old offline page or icon is shown | Raise `VERSION` in `assets/pwa/sw.js` and reflash; close and reopen the app |
| Saving does nothing and the page shows "not saved" | The wheel did not answer. Check the connection and save again |
| The wheel restarted when I saved | You changed the baud rate; that restarts the wheel on purpose |
