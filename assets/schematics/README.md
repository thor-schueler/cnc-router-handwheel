# Schematics and bills of materials

The electronics of the handwheel are split over two boards that are stacked on top of each other inside the case:

| Board | What it does | Schematic | Editable source | BOM |
|:--|:--|:--|:--|:--|
| **Carrier board** | The human interface and the power: 12 push buttons, the axis and feed selector switches, the wheel and e-stop connectors, USB-B with CH340C USB-to-serial and auto-reset, 3.3 V regulator, battery/charger header, and a PCF8575 I/O expander for the buttons | [PDF](Handwheel%20-%20Carrier%20Board%20-%20Schematic.pdf) | [`.fsch`](Handwheel%20-%20Carrier%20Board%20-%20Schematic.fsch) | [`.xlsx`](Handwheel%20-%20Carrier%20Board%20-%20BOM.xlsx) |
| **ESP32 compute module** | The brain: ESP32-WROOM-32E-N8 with the connector to the TFT display, the battery-monitor header and the 14-pin and 6-pin connections to the carrier board | [PDF](Handwheel%20-%20ESP32%20Compute%20Module%20-%20Schematic.pdf) | [`.fsch`](Handwheel%20-%20ESP32%20Compute%20Module%20-%20Schematic.fsch) | [`.xlsx`](Handwheel%20-%20ESP32%20Compute%20Module%20-%20BOM.xlsx) |

The `.fsch` files are Autodesk Fusion (Electronics) schematic sources. The PDFs are exports of the same sheets for reading without Fusion. The matching board layouts, renderings and manufacturing output are in [`../pcb`](../pcb/README.md); how the boards sit in the case is shown in [`../assembly`](../assembly/README.md).

<p align="center">
  <a href="Handwheel%20-%20Carrier%20Board%20-%20Schematic.pdf">
    <img src="../pcb/Carrier%20Board%20-%20PCB%20-%20Top%203D.png" width="300" alt="Carrier board, 3D rendering">
  </a>
  &nbsp;&nbsp;&nbsp;&nbsp;
  <a href="Handwheel%20-%20ESP32%20Compute%20Module%20-%20Schematic.pdf">
    <img src="../pcb/ESP32%20Compute%20Module%20-%20PCB%20-%20Bottom%203D.png" width="300" alt="ESP32 compute module, 3D rendering">
  </a>
  <br>
  <sub>Carrier board (left) and ESP32 compute module (right). Click an image to open its schematic.</sub>
</p>

## How the two boards work together

```mermaid
flowchart LR
    USB["USB-B<br/>(5 V + data)"] --> CH["CH340C<br/>USB to serial"]
    USB --> D1["D1 Schottky"] --> LDO["NCP1117<br/>3.3 V LDO"]
    BAT["LiPo + charger<br/>(JP3 / JP4)"] -.-> LDO
    CH -- "RXD/TXD, EN, IO0<br/>(auto-reset)" --> ESP
    LDO --> ESP["ESP32-WROOM-32E<br/>(compute module)"]
    ESP -- "I2C" --> IOX["PCF8575<br/>16-bit I/O expander"]
    IOX --- BTN["12 push buttons<br/>feed selector"]
    ESP --- AX["Axis selector (X/Y/Z)"]
    ESP --- WH["Wheel encoder A/B (J4)"]
    ESP --- EM["E-stop (J3)"]
    ESP -- "SPI" --> TFT["TFT display + touch"]
    ESP -- "I2C" --> GAUGE["MAX17048<br/>battery gauge"]
```

The data and power connections between the boards are two header pairs: a 14-pin signal header (`JP1` on the carrier, `J2` on the compute module) and a 6-pin power header (`JP2` on the carrier, `J1` on the compute module).

## Carrier board

<p align="center">
  <a href="Handwheel%20-%20Carrier%20Board%20-%20Schematic.pdf">
    <img src="../pcb/Carrier%20Board%20-%20PCB%20-%20Top.png" width="520" alt="Carrier board layout, top side">
  </a><br>
  <sub>Carrier board layout, top side (the schematic is the PDF linked above).</sub>
</p>

| Function | Reference | Part / value | Notes |
|:--|:--|:--|:--|
| USB connector | `J1` | USB-B receptacle (Amphenol 61729-1011BLF) | Power in and the serial link to a computer |
| USB to serial | `U1` | CH340C | `Q1`/`Q2` (BC817-25) turn the DTR/RTS lines into the EN and IO0 auto-reset sequence so the firmware can be flashed from the Arduino IDE. `S1` is a manual reset (EN) button |
| Reverse-current protection | `D1` | SS12 Schottky | Between the USB 5 V and the rest of the board |
| 3.3 V regulator | `U2` | NCP1117ST33T3G, 1 A LDO | `C3`/`C4` 10 µF and `C5` 100 nF around it; `LED1` (red) with `R7` shows that the rail is up |
| Power-detect switch | `Q3` | BSS138 N-channel MOSFET (220 mA / 50 V) | Lets the bridge on the host see whether the handwheel itself is switched on while the CH340C stays powered over USB (see below) |
| Battery | `JP3`, `JP4` | 1x02 and 1x03 headers | `JP3` is the "battery not present" jumper, `JP4` selects battery or charger. The LiPo and charger sit on the lid, see [`../assembly`](../assembly/README.md) |
| I/O expander | `U4` | PCF8575DWR, I2C, 16 bit | Reads the 12 push buttons and the 4-position feed selector. `R10`/`R11`/`R12` 10 k pull-ups, `C7`/`C9` decoupling |
| Push buttons | `S2`–`S11`, `S16`, `S17` | 12 × tactile switch, 12 × 12 mm | `RN1`–`RN3` (10 k arrays) pull the inputs up. See the table below |
| Feed selector | `S14` | Copal S-2050, 4-position rotary | Selects the step per detent. `RN5` pulls the lines up |
| Axis selector | `S15` | Rotary switch (SS1023) | X, Y or Z. Read directly by the ESP32, `RN4` pulls the lines up |
| Wheel | `J4` | JST XH, 4 position | Quadrature encoder A/B, supply and ground of the manual pulse generator |
| Emergency stop | `J3` | JST XH, 2 position | The e-stop contact. The firmware watches it on GPIO19 and handles it as an emergency stop |
| Config jumper | `J2` | 1x02 header | |
| To compute module | `JP1`, `JP2` | 1x14 and 1x06 reduced-height headers | Signals and power, on the bottom side |

### Buttons

The twelve buttons are read through the PCF8575 (inputs `P0`–`P11`); the feed selector uses `P12`–`P14`. The BOM names give the legend of each button:

| Reference | Legend | Reference | Legend |
|:--|:--|:--|:--|
| `S16` | Home | `S8` | U1 (user) |
| `S2` | X0 | `S9` | U2 (user) |
| `S3` | Y0 | `S10` | U3 (user) |
| `S17` | Z0 | `S11` | U4 (user) |
| `S4` | Origin | `S5` | Safe |
| `S6` | Probe | `S7` | Unlock |

What a button sends is not fixed in hardware. The firmware keeps a table of commands (zero Z, zero XY, probe Z, homing, restore origin, spindle on/off, reset, unlock, and four undefined slots) that can be changed on the handwheel's configuration web page. The defaults are in [`src/wheel/wheel.cpp`](../../src/wheel/wheel.cpp).

### Detecting that the handwheel is powered

The CH340C is powered over USB, so the host cannot tell from the serial port alone whether the handwheel is switched off. `Q3` (gate on the ESP32's EN line, drain on a CH340C modem-control input) pulls that input low when the ESP32 is running. The bridge ([cncjs-handwheel](https://github.com/thor-schueler/cncjs-handwheel)) reads that line and reports "Handwheel switched on/off". The same mechanism works over the Bluetooth RFCOMM link through the modem lines.

## ESP32 compute module

<p align="center">
  <a href="Handwheel%20-%20ESP32%20Compute%20Module%20-%20Schematic.pdf">
    <img src="../pcb/ESP32%20Compute%20Module%20-%20PCB%20-%20Top.png" width="420" alt="ESP32 compute module layout, top side">
  </a><br>
  <sub>ESP32 compute module layout, top side.</sub>
</p>

| Function | Reference | Part / value | Notes |
|:--|:--|:--|:--|
| Microcontroller | `U6` | ESP32-WROOM-32E-N8 (8 MB flash, PCB antenna) | WiFi for the configuration page, Bluetooth SPP for the wireless link to the bridge |
| Display | `J3` | 1x14 pin header, right angle | 3.5″ SPI TFT module, 480 × 320, with touch. The firmware driver uses ILI9488 registers |
| Battery monitor | `J4` | 1x03 pin header | Connection to the battery monitoring, see the firmware's [`battery_gauge`](../../src/battery_gauge/battery_gauge.h) (MAX17048 fuel gauge, MCP73871 charger status) |
| Config jumper | `J5` | 1x02 pin header | Selects configuration mode |
| To carrier board | `J1`, `J2` | 1x06 and 1x14 female headers, reduced height | Power and signals |
| Passives | `C2` 4.7 µF, `C13` 100 µF, `C15` 100 nF, `R1`, `R2`, `R17`, `R18` 10 k | | The 4.7 µF capacitor on EN keeps the ESP32 from restarting when the serial port is opened |

### ESP32 pins used by the firmware

| Signal | GPIO | Signal | GPIO |
|:--|:--|:--|:--|
| Axis X | 18 | Wheel A | 23 |
| Axis Y | 17 | Wheel B | 27 |
| Axis Z | 35 | Touch chip select | 33 |
| E-stop | 19 | PCF8575 interrupt | 4 |
| Fuel gauge interrupt | 34 | Charger status | 39 and 36 |

GPIO16 is deliberately not used for the Z axis: on ESP32 modules with PSRAM it is the PSRAM chip select. The definitions are in [`src/wheel/wheel.h`](../../src/wheel/wheel.h) and [`src/battery_gauge/battery_gauge.h`](../../src/battery_gauge/battery_gauge.h).

## Bills of materials

The BOMs were exported from Fusion. They list the values and footprints, not the vendors, so sourcing is up to you.

* [Carrier board BOM](Handwheel%20-%20Carrier%20Board%20-%20BOM.xlsx): 43 lines
* [ESP32 compute module BOM](Handwheel%20-%20ESP32%20Compute%20Module%20-%20BOM.xlsx): 16 lines

Parts that are *not* on the boards and not in these BOMs: the TFT display module, the LiPo battery with its charger board (see [`../assembly`](../assembly/README.md)), the manual pulse generator (handwheel), the e-stop button and the keycaps.

## Editing

Open the `.fsch` files in Autodesk Fusion. They belong to the Fusion electronics designs stored in [`../pcb`](../pcb/README.md) (`*.f3z`), so open them from there if Fusion asks for the board.
