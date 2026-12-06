# Printed circuit boards

Two boards make up the electronics. Both were designed in Autodesk Fusion (Electronics), and both are small enough to be milled on a desktop CNC. The matching schematics and BOMs are in [`../schematics`](../schematics/README.md); how the boards are mounted is in [`../assembly`](../assembly/README.md).

| | Carrier board | ESP32 compute module |
|:--|:--|:--|
| Role | Buttons, selectors, USB, power, I/O expander | ESP32, display connector, link to the carrier |
| Fusion design | [`Carrier Board.f3z`](Carrier%20Board.f3z) (29 MB) | [`ESP32 Compute Module.f3z`](ESP32%20Compute%20Module.f3z) (16 MB) |
| Schematic | [PDF](../schematics/Handwheel%20-%20Carrier%20Board%20-%20Schematic.pdf) | [PDF](../schematics/Handwheel%20-%20ESP32%20Compute%20Module%20-%20Schematic.pdf) |
| BOM | [xlsx](../schematics/Handwheel%20-%20Carrier%20Board%20-%20BOM.xlsx) | [xlsx](../schematics/Handwheel%20-%20ESP32%20Compute%20Module%20-%20BOM.xlsx) |
| Gerbers, drill, pick and place | [`Carrier PCB - CAM Output`](Carrier%20PCB%20-%20CAM%20Output/) [`ESP32 Compute Module - CAM Output`](ESP32%20Compute%20Module%20-%20CAM%20Output/) |
| Milling programs | [Top](Carrier%20PCB%20-%20CNC%20-%20Top/), [Bottom](Carrier%20PCB%20-%20CNC%20-%20Bottom/) | [Top](ESP32%20Compute%20Module%20-%20CNC%20-%20Top/), [Bottom](ESP32%20Compute%20Module%20-%20CNC%20-%20Bottom/) |

Both boards have through-hole and surface-mount parts on the top and the bottom. The renderings below are exported from the Fusion designs.

## Carrier board

The carrier board carries everything the user touches: the twelve buttons and the two rotary selectors on the top, the USB-B connector and the CH340C on the bottom. The compute module plugs into its bottom side.

<table align="center">
  <tr>
    <td align="center"><a href="Carrier%20Board%20-%20PCB%20-%20Top.png"><img src="Carrier%20Board%20-%20PCB%20-%20Top.png" width="380" alt="Carrier board, top layout"></a><br><sub><b>Top</b>, layout</sub></td>
    <td align="center"><a href="Carrier%20Board%20-%20PCB%20-%20Bottom.png"><img src="Carrier%20Board%20-%20PCB%20-%20Bottom.png" width="380" alt="Carrier board, bottom layout"></a><br><sub><b>Bottom</b>, layout</sub></td>
  </tr>
  <tr>
    <td align="center"><a href="Carrier%20Board%20-%20PCB%20-%20Top%203D.png"><img src="Carrier%20Board%20-%20PCB%20-%20Top%203D.png" width="380" alt="Carrier board, top 3D"></a><br><sub><b>Top</b>, 3D &middot; <a href="Carrier%20Board%20-%20PCB%20-%20Top%203D.mp4">turntable video</a></sub></td>
    <td align="center"><a href="Carrier%20Board%20-%20PCB%20-%20Bottom%203D.png"><img src="Carrier%20Board%20-%20PCB%20-%20Bottom%203D.png" width="380" alt="Carrier board, bottom 3D"></a><br><sub><b>Bottom</b>, 3D &middot; <a href="Carrier%20Board%20-%20PCB%20-%20Bottom%203D.mp4">turntable video</a></sub></td>
  </tr>
</table>

## ESP32 compute module

The compute module is a small board carrying the ESP32-WROOM-32E, the display header and the female headers that mate with the carrier. 

<table align="center">
  <tr>
    <td align="center"><a href="ESP32%20Compute%20Module%20-%20PCB%20-%20Top.png"><img src="ESP32%20Compute%20Module%20-%20PCB%20-%20Top.png" width="380" alt="Compute module, top layout"></a><br><sub><b>Top</b>, layout</sub></td>
    <td align="center"><a href="ESP32%20Compute%20Module%20-%20PCB%20-%20Bottom.png"><img src="ESP32%20Compute%20Module%20-%20PCB%20-%20Bottom.png" width="380" alt="Compute module, bottom layout"></a><br><sub><b>Bottom</b>, layout</sub></td>
  </tr>
  <tr>
    <td align="center"><a href="ESP32%20Compute%20Module%20-%20PCB%20-%20Top%203D.png"><img src="ESP32%20Compute%20Module%20-%20PCB%20-%20Top%203D.png" width="380" alt="Compute module, top 3D"></a><br><sub><b>Top</b>, 3D &middot; <a href="ESP32%20Compute%20Module%20-%20PCB%20-%20Top%203D.mp4">turntable video</a></sub></td>
    <td align="center"><a href="ESP32%20Compute%20Module%20-%20PCB%20-%20Bottom%203D.png"><img src="ESP32%20Compute%20Module%20-%20PCB%20-%20Bottom%203D.png" width="380" alt="Compute module, bottom 3D"></a><br><sub><b>Bottom</b>, 3D &middot; <a href="ESP32%20Compute%20Module%20-%20PCB%20-%20Bottom%203D.mp4">turntable video</a></sub></td>
  </tr>
</table>

> [!NOTE]
> The layout images are 3000 × 2000 pixels and the files are several hundred kilobytes; click an image to open it at full size.

## Manufacturing

### Ordering the boards

[`Carrier PCB - CAM Output`](Carrier%20PCB%20-%20CAM%20Output/) is a complete package for a board house (the compute module's package has the same structure):

| Folder | Content |
|:--|:--|
| [`GerberFiles`](Carrier%20PCB%20-%20CAM%20Output/GerberFiles/) | Copper, solder mask, silkscreen and solder paste for top and bottom, the board profile and the `gerber_job.gbrjob` file |
| [`DrillFiles`](Carrier%20PCB%20-%20CAM%20Output/DrillFiles/) | Excellon drill file (`drill_1_16.xln`) |
| [`Assembly`](Carrier%20PCB%20-%20CAM%20Output/Assembly/) | Component list and pick-and-place files for the front and the back, for assembly services |

Board data from `gerber_job.gbrjob`: 2 copper layers, 1.57 mm thick, 109.98 × 80 mm, exported from Fusion Electronics on 2026-12-04 in RS-274X (metric). The drill file holds 207 holes in nine tool sizes (0.64 to 3.0 mm) in a single file, plated and non-plated holes together; the files use plain names (`copper_top.gbr`, `profile.gbr`, …) without the X2 layer attributes, so some fabs need the layers assigned by hand when you upload.

Zip the `GerberFiles` and `DrillFiles` folders and upload them to the fab.

The compute module has the same package in [`ESP32 Compute Module - CAM Output`](ESP32%20Compute%20Module%20-%20CAM%20Output/), exported on 2026-12-06: 2 copper layers, 1.57 mm thick, 53.26 × 56.89 mm, and 103 holes in three sizes (0.65, 0.8 and 1.016 mm) in one drill file. The same fab notes apply. The part list file is spelled `Handwheel - ESP32 Compute Modulele.txt` in the repository.

### Milling the boards yourself

The four `* - CNC - *` folders hold the G-code that Fusion Manufacture generated for isolation milling on a desktop CNC. The files for one side are run in this order, with a tool change (`M6`) in each file:

| Step | Carrier board (top and bottom) | Compute module (top and bottom) | Tool |
|:--|:--|:--|:--|
| 1. Clear copper | `Traces - Pass One - 0.8mm.nc` | `Traces - Pass One - 0.8mm.nc` | 0.8 mm flat end mill |
| 2. Widen the isolation | `Traces - Pass Two - 0.4mm.nc` | `Traces - Pass Two - 0.5mm.nc` | 0.4 mm / 0.5 mm flat end mill |
| 3. Finish the traces | `Traces - Pass Three - 0.1mm.nc` | `Traces - Pass Three - 0.1mm.nc` | 0.13 mm flat end mill (carrier), see file (compute) |
| 4. Drill | top: `Drill - 0.7mm`, `0.95mm`, `1.2mm` | bottom: `Drill - 0.38mm`, `0.9mm` | 118° drills |
| 5. Cut the outline | `Cutout - 0.8mm.nc` | `Cutout - 3.0mm.nc` | 0.8 mm / 3.0 mm flat end mill |

The trace passes cut 0.07 mm deep (`ZMIN=-0.07`), the cutouts go through the board (1.5 mm for the carrier, 1.54 mm for the compute module). Spindle speeds are set in each file (for example `S20000` to `S24000` for the end mills and `S7000`–`S8000` for the larger drills). The files were generated for an i2R W.42 spindle, so check the speeds and the tool list in the header comments of every file against your own machine before the first run, and set your own work zero on the copper surface.

> [!TIP]
> The file headers contain the tool number, diameter and Z limit, so a quick `head` over the `.nc` files gives you the tool list for your tool changer or for manual changes.

## Changing the boards

Open the `.f3z` archives in Autodesk Fusion. They contain the schematic, the board and the 3D model, so they can also be used to regenerate the CAM output. The source schematics in [`../schematics`](../schematics/README.md) are the same sheets as in the archives.
