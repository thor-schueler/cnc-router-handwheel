<h1 align="center">CNC Router Handwheel</h1>

<p>
  A wireless, battery-powered handwheel pendant for CNC routers, built around an ESP32. It jogs, zeroes, probes and homes your machine and shows the machine position on a colour display. It works with <a href="https://github.com/cncjs/cncjs">CNCjs</a> (through a small bridge) and with Candle&nbsp;2 as well as any other sender supporting a pendant that streams GCode. 
</p>

<p align="center">
  <img src="assets/docs/handwheel.jpg" width="420" alt="The handwheel on the machine table next to the spindle">
</p>

<p align="center">
  <a href="#features">Features</a> &middot;
  <a href="#how-it-works">How it works</a> &middot;
  <a href="#hardware">Hardware</a> &middot;
  <a href="#building-the-firmware">Firmware</a> &middot;
  <a href="#configuration">Configuration</a> &middot;
  <a href="#repository-layout">Layout</a> &middot;
  <a href="#important-note-uart-clock-and-230400-baud">UART note</a>
</p>

---

## Features

<table>
  <tr>
    <td valign="top" width="58%">

* **Real handwheel jogging.** A manual pulse generator with 100 detents per revolution. Every detent is one Grbl jog command, for the axis (X, Y or Z) and the step size (0.001, 0.01, 0.1 or 1) chosen on the two rotary selectors.
* **Twelve keys.** Home, zero X/Y/Z, restore the work origin, probe, unlock, reset and four user keys. Each key sends a command that you edit on the configuration page.
* **Spindle key.** Switches the spindle on and off and stays in sync with the machine when the status is reported by the host.
* **Emergency stop** button wired to the ESP32 and handled in the firmware.
* **Colour display.** 3.5″ 480 × 320 TFT with the work and machine position of X, Y and Z, the selected axis and step, the connection state (USB, Bluetooth, WiFi) and the battery.
* **Wireless.** Bluetooth (SPP) as the main link, USB as a wired fallback and for charging and flashing. WiFi is used for the configuration page.
* **Battery powered.** LiPo cell with charger, a fuel gauge for percentage and time to full or empty, and a power switch.
* **Configuration web page** on the handwheel, installable as a PWA, to set WiFi, the key commands, the host link and more.
* **Works with a bridge to CNCjs** that guards against commands being sent into a paused job and feeds the real machine status back to the handwheel display.

   </td>
   <td valign="top" align="center" width="42%">
     <img src="assets/docs/wheel-screen.png" width="330" alt="The screen of the handwheel"><br>
     <sub>The handwheel display: position of the three axes, the active message, the selected axis and step size, the connection icons (USB, Bluetooth, WiFi) and the battery state.</sub>
   </td>
  </tr>
</table>

## How it works

```mermaid
flowchart LR
    subgraph Wheel["Handwheel (this repository)"]
        direction TB
        HW["Wheel, keys, selectors,<br/>e-stop"] --> FW["ESP32 firmware"]
        FW --> LCD["TFT display"]
        BATT["LiPo + fuel gauge"] --> FW
    end
    subgraph Pi["Machine computer (Raspberry Pi or PC)"]
        direction TB
        BR["cncjs-handwheel<br/>bridge"] <--> CJS["CNCjs"]
        CJS <--> GRBL["Grbl controller"]
    end
    FW <-- "Bluetooth SPP or USB serial<br/>(230400 baud: jogs, keys, logs  /  status lines)" --> BR
    FW -. "WiFi: configuration page" .-> CFG["Browser"]
```

* **Handwheel to host.** The firmware sends gcode lines for the keys and one jog line per detent, plus log lines and a status report (`(MSG, [HW:bat=…,chg=…,eta=…,st=…])`) over the serial link. All writes go through one class (`HostLink`), so lines never interleave.
* **Host to handwheel.** With the [cncjs-handwheel bridge](https://github.com/thor-schueler/cncjs-handwheel) between the handwheel and CNCjs, the host sends status lines about ten times a second. The handwheel then shows the machine's own position (instead of the detents it counted itself), the state of the machine and the spindle.
* **Without a bridge** the handwheel talks directly to Candle 2 over USB or Bluetooth and counts the position locally.
* **CNCjs.** The bridge runs on the same computer as CNCjs, connects to it as a pendant and also provides a status API for a CNCjs custom widget. See the bridge README for installation, the systemd service and the Bluetooth setup on a Raspberry Pi.

Related projects:

| Project | What it provides |
|:--|:--|
| [thor-schueler/cncjs-handwheel](https://github.com/thor-schueler/cncjs-handwheel) | The bridge between CNCjs and the handwheel, published on npm as `cncjs-handwheel`, with the job guard and the CNCjs status widget |
| [thor-schueler/cncjs](https://github.com/thor-schueler/cncjs) | Fork of CNCjs with the changes that came out of this work (dark theme, console and widget improvements) |

## Hardware

The electronics are two stacked boards in a custom case. Everything needed to build or change them is in this repository.

<table align="center">
  <tr>
    <td align="center" width="33%"><a href="assets/assembly/README.md"><img src="assets/assembly/assembled-wheel.png" width="260" alt="Assembly rendering"></a><br><b><a href="assets/assembly/README.md">Assembly</a></b><br><sub>Case parts (3MF), the Fusion assembly, the build sequence</sub></td>
    <td align="center" width="33%"><a href="assets/pcb/README.md"><img src="assets/pcb/Carrier%20Board%20-%20PCB%20-%20Top%203D.png" width="260" alt="Carrier board"></a><br><b><a href="assets/pcb/README.md">PCBs</a></b><br><sub>Layouts, 3D renderings, Gerbers and milling programs</sub></td>
    <td align="center" width="33%"><a href="assets/schematics/README.md"><img src="assets/pcb/ESP32%20Compute%20Module%20-%20PCB%20-%20Bottom%203D.png" width="260" alt="Compute module"></a><br><b><a href="assets/schematics/README.md">Schematics</a></b><br><sub>Schematics, BOMs, connectors and pin assignments</sub></td>
  </tr>
</table>

| Part | Description |
|:--|:--|
| Carrier board | 12 keys, axis and feed selector switches, USB-B with CH340C (programming and serial link, auto-reset for flashing), 3.3 V regulator, battery and charger connection, PCF8575 I/O expander |
| ESP32 compute module | ESP32-WROOM-32E-N8, 3.5″ SPI TFT connector, battery monitor, link to the carrier board |
| Display | 3.5″ 480 × 320 SPI TFT with touch controller (ILI9488 type) |
| Battery | LiPo cell with charger board and a MAX17048 fuel gauge |
| Wheel and e-stop | Quadrature manual pulse generator and a panel-mount emergency stop button |

<p align="center">
  <a href="assets/assembly/pcb-display-battery-charger-in-case.png"><img src="assets/assembly/pcb-display-battery-charger-in-case.png" width="460" alt="Everything inside the case"></a><br>
  <sub>The inside of the case: carrier board and compute module on the left, display, battery and wheel mount on the right.</sub>
</p>

## Building the firmware

The firmware is an Arduino sketch (`cnc-router-handwheel.ino` is an empty stub, the entry point is [`main.cpp`](main.cpp)) for the ESP32.

| Requirement | Version |
|:--|:--|
| Board package | **esp32 Arduino core 3.3.0 or newer** (`esp32:esp32:esp32`); the CI and the current firmware build use 3.3.8 |
| Libraries | Async TCP 3.4.10, ESP Async WebServer 3.10.3, PCF8575 library 2.0.1 (Renzo Mischianti), ArduinoJson 7.4.3 |
| Board options | `PSRAM=enabled`, `PartitionScheme=custom` (uses the `partitions.csv` of the sketch), `FlashSize=8M`, `LoopCore=1` and `EventsCore=0`, as in the `fqbn` of `sketch.yaml` |
| Partition table | [`partitions.csv`](partitions.csv): 4 MB application, SPIFFS, NVS and a core dump partition |

[`sketch.yaml`](sketch.yaml) holds the board and library list for the Arduino CLI:

```bash
arduino-cli compile --profile esp32 .
arduino-cli upload  --profile esp32 -p /dev/ttyUSB0 .
```

Flashing works over the USB-B connector; the CH340C and the two transistors on the carrier board toggle EN and IO0 for you.

### Tests and checks

The `test` folder contains host-side unit tests for the host link, the status handling and the stack watch. They build with g++ and need no Arduino toolchain, because `test/shim` has stand-ins for the Arduino, Bluetooth and FreeRTOS headers:

```bash
test/run_tests.sh
```

[`.github/workflows/ci.yml`](.github/workflows/ci.yml) runs the same script (job `host-tests`) and compiles the sketch for the ESP32 (job `firmware-build`, core and libraries as in the table above) on every pull request and every push to `master`. The compiled `.bin` is kept as a build artifact for 14 days.

Versions, build numbers and the release steps are described in [`Releasing.md`](Releasing.md). The version is shown in the startup log, and `test/tests/test_version_scripts.py` tests the scripts that make it.

Pull the current `master` before you flash. The firmware and the bridge are developed together, and an older build can behave differently from what the bridge expects (for example in the spindle handling).

## Configuration

The handwheel serves its own configuration page on your WiFi (by default at `http://cnc-handwheel/`), and the page can be installed as an app. It covers:

* WiFi and Bluetooth, including pausing WiFi while a Bluetooth host is connected
* the commands behind the twelve keys, with toggle commands such as the spindle and automatic zeroing of the wheel's position
* the serial speed and how the wheel works with the CNCjs bridge or directly with a sender

<p align="center">
  <a href="Config.md"><img src="assets/docs/config.png" width="300" alt="The configuration page"></a><br>
  <sub>The configuration page, installed as an app. Everything is explained in <a href="Config.md"><b>Config.md</b></a>, including <a href="Config.md#installing-as-an-app-pwa">installing it as an app</a>, <a href="Config.md#why-there-is-no-https-on-the-wheel">why the wheel itself does not use HTTPS</a> and <a href="Config.md#caddy-as-the-https-proxy">how to put Caddy in front of it</a>.</sub>
</p>

The icons and the splash screen of the display are in [`assets/icons`](assets/icons); [`tools`](tools) has the scripts that turn them and the PWA assets into code.

## Repository layout

| Path | Content |
|:--|:--|
| [`main.cpp`](main.cpp) | Firmware entry point: setup, WiFi and Bluetooth tasks, main loop |
| [`src/wheel`](src/wheel) | Keys, selectors, wheel, e-stop, command table, jog and spindle logic |
| [`src/host_link`](src/host_link) | Everything that talks to the host: serial and Bluetooth, status lines in and out |
| [`src/display`](src/display), [`src/display_gui`](src/display_gui), [`src/display_spi`](src/display_spi) | The ILI9488 SPI driver, drawing primitives, fonts and the screens |
| [`src/battery_gauge`](src/battery_gauge) | MAX17048 fuel gauge and charger status |
| [`src/connection_monitor`](src/connection_monitor) | Watches the links (USB, Bluetooth, WiFi) and polls the host link |
| [`src/config`](src/config) | Settings in EEPROM, WiFi, the configuration web server and PWA files |
| [`src/status`](src/status), [`src/logging`](src/logging) | Status report format, stack watch, logger |
| [`test`](test) | Host-side tests |
| [`tools`](tools) | Generators for the display fonts and the PWA assets, Caddy snippet |
| [`assets/assembly`](assets/assembly/README.md) | Case, assembly model and renderings |
| [`assets/pcb`](assets/pcb/README.md) | PCB designs, renderings, Gerbers, milling programs |
| [`assets/schematics`](assets/schematics/README.md) | Schematics and bills of materials |
| [`assets/pwa`](assets/pwa) | Manifest, icons, service worker and offline page of the configuration app |
| [`assets/docs`](assets/docs) | Photograph and screen shots used in this README |
| [`Config.md`](Config.md) | The configuration page, installing it as an app, HTTPS with Caddy |

## Important note: UART clock and 230400 baud

Candle2 and the bridge communicate with the pendant at 230400 baud. On the original ESP32 the Arduino core runs the UART from the 1 MHz `REF_TICK` clock for baud rates up to 250000 (`REF_TICK_BAUDRATE_LIMIT`, in `esp32-hal-uart.c`), and at 230400 baud I saw corrupted and garbled characters with that clock. They go away on the 80 MHz APB clock.

Since ESP32 Arduino core 3.3.0 the clock can be chosen with `HardwareSerial::setClockSource()`, so no change to the core is needed any more. The firmware calls

```cpp
Serial.setClockSource(UART_CLK_SRC_APB);
Serial.begin(speed);
```

in `HostLink` (before the first `begin()` and again whenever the speed is changed). `setClockSource()` has to be called before `begin()` to take effect. **The firmware requires core 3.3.0 or newer.**

The APB clock runs at 80 MHz as long as the CPU runs at 80 MHz or faster. If you lower the CPU frequency below that, the baud rate follows it, which is why the core defaults to `REF_TICK` for lower rates.

### Older cores (before 3.3.0)

There is no `setClockSource()`. Edit `esp32-hal-uart.c` (`packages\esp32\hardware\esp32\<version>\cores\esp32`) and change the define to a limit below 230400, for example

```c
#define REF_TICK_BAUDRATE_LIMIT 200000  // this is maximum UART baudrate using REF_TICK as clock
```

and repeat that after every core upgrade.

## License

[MIT](LICENSE) &copy; Thor Schueler
