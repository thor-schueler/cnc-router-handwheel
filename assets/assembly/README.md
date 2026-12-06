# Assembly

How the handwheel goes together: the case, the two circuit boards, the display, the battery and the wheel. The images are renderings from the Fusion assembly model, so they show the intended arrangement; the finished device is shown in the [project README](../../README.md).

<p align="center">
  <a href="assembled-wheel.png"><img src="assembled-wheel.png" width="560" alt="The assembled handwheel, rendering"></a><br>
  <sub>The assembled handwheel: cover plate with display cut-out, twelve keys, the two selector knobs and the manual pulse generator at the bottom.</sub>
</p>

## Contents of this folder

| File | What it is |
|:--|:--|
| [`Handwheel Assembly.f3z`](Handwheel%20Assembly.f3z) (63 MB) | The complete Fusion assembly: case, boards, display, battery and wheel. Open it in Autodesk Fusion to inspect or change the design |
| [`Handwheel Assembly.3mf`](Handwheel%20Assembly.3mf) (10 MB) | The whole assembly as one 3MF mesh, for viewing in any 3D viewer |
| [`bottom.3mf`](bottom.3mf) | The bottom lid of the case |
| [`frame.3mf`](frame.3mf) | The frame (the wall of the case) |
| [`cover.3mf`](cover.3mf) | The cover plate with the cut-outs for the display, keys, selectors and the e-stop. This is the **printable** cover; the machined aluminium cover is made from [`Cover CAM`](Cover%20CAM/) |
| [`Cover CAM`](Cover%20CAM/) | G-code to machine the cover from 1/16″ aluminium bar |
| [`Button Cap CAM`](Button%20Cap%20CAM/), [`Button Cap Engraving.f3z`](Button%20Cap%20Engraving.f3z) | G-code and the Fusion source for engraving the button caps from two-layer engraving sheet |
| [`pcb-carrier-and-compute-top.mp4`](pcb-carrier-and-compute-top.mp4), [`…-bottom.mp4`](pcb-carrier-and-compute-bottom.mp4) | Turntable videos of the two boards stacked, seen from the top and bottom |
| `*.png` | The renderings used on this page |

The single-part `3mf` files are ready to be sliced and printed. For the cover there is also a machined aluminium version, described in [Cover](#cover) below.

The boards themselves, their manufacturing files and the schematics are described in [`../pcb`](../pcb/README.md) and [`../schematics`](../schematics/README.md).

## Build sequence

The images are in the order in which the parts are put together.

<table align="center">
  <tr>
    <td align="center" width="50%"><a href="conponents.png"><img src="conponents.png" width="400" alt="Exploded view of the components"></a></td>
    <td align="center" width="50%"><a href="pcb-carrier-and-compute-top.png"><img src="pcb-carrier-and-compute-top.png" width="400" alt="Carrier board with compute module, side view"></a></td>
  </tr>
  <tr>
    <td valign="top"><b>1. The parts.</b> Carrier board with keys and selectors, the 3.5″ display, the LiPo battery with its charger, the e-stop connector and the wheel, above the bottom lid.</td>
    <td valign="top"><b>2. Board stack.</b> The compute module is mounted below the carrier board on the 14-pin and 6-pin headers, so the two boards form one block. <a href="pcb-carrier-and-compute-top.mp4">Video</a>.</td>
  </tr>
  <tr>
    <td align="center"><a href="pcb-carrier-and-compute-bottom.png"><img src="pcb-carrier-and-compute-bottom.png" width="400" alt="Carrier board and compute module from below"></a></td>
    <td align="center"><a href="pcb-in-case.png"><img src="pcb-in-case.png" width="400" alt="Board stack in the frame"></a></td>
  </tr>
  <tr>
    <td valign="top"><b>3. Underside.</b> The compute module with the ESP32 hangs below the carrier; the display connector and the JST sockets for wheel and e-stop face the same side. <a href="pcb-carrier-and-compute-bottom.mp4">Video</a>.</td>
    <td valign="top"><b>4. Boards in the frame.</b> The stack sits in the upper part of the frame so that the keys and selector shafts point to the cover plate.</td>
  </tr>
  <tr>
    <td align="center"><a href="pcb-display-in-case.png"><img src="pcb-display-in-case.png" width="400" alt="Display added"></a></td>
    <td align="center"><a href="battery-and-charging-placement.png"><img src="battery-and-charging-placement.png" width="400" alt="Battery and charger on the lid"></a></td>
  </tr>
  <tr>
    <td valign="top"><b>5. Display.</b> The 3.5″ SPI TFT module (480 × 320, with SD slot and touch) goes beside the board stack and connects to the display header of the compute module.</td>
    <td valign="top"><b>6. Battery and charger.</b> The LiPo cell and its charger sit on the bottom lid next to the wheel mount, so the cell is below the display.</td>
  </tr>
  <tr>
    <td align="center"><a href="components-on-bottom-lid.png"><img src="components-on-bottom-lid.png" width="400" alt="All components on the lid"></a></td>
    <td align="center"><a href="pcb-display-battery-charger-in-case.png"><img src="pcb-display-battery-charger-in-case.png" width="400" alt="Everything in the case"></a></td>
  </tr>
  <tr>
    <td valign="top"><b>7. Everything on the lid.</b> Boards, display, battery and the wheel mount seen together, before the frame goes on.</td>
    <td valign="top"><b>8. Everything in the case.</b> The frame around the stack: the finished interior with the wheel mount at the bottom and the e-stop hole at the top right.</td>
  </tr>
</table>

Then put the cover plate on and close the case with the screws around the edge. The final result is the [rendering at the top of this page](#assembly) and the photograph in the [project README](../../README.md).

## Cover

The cover can be made in two ways:

| | Machined aluminium (recommended) | 3D printed |
|:--|:--|:--|
| Source | [`Cover CAM`](Cover%20CAM/) | [`cover.3mf`](cover.3mf) |
| Material | 1/16″ (1.6 mm) aluminium bar | any filament you print the frame and bottom in |
| Result | Stiff, flat, and the engraved legends stay sharp. This is the cover in the photograph | Fine for people without a CNC |

The aluminium cover is cut in three programs, run in this order on work offset G54. The part measures about 251 × 128 mm. The depths in the files are measured from the top of the stock, so the plate is cut through with the cutouts going about 0.1 mm and the border about 0.35 mm into the sacrificial board:

| Order | File | Tool | Depth | Spindle |
|:--|:--|:--|:--|:--|
| 1 | [`Engrave - V-bit.nc`](Cover%20CAM/Engrave%20-%20V-bit.nc) | 30° chamfer mill, 3.125 mm | 0.15 mm | `S20000` |
| 2 | [`Cutouts - 1.5mm.nc`](Cover%20CAM/Cutouts%20-%201.5mm.nc) | 1/16″ (1.588 mm) flat end mill | -1.688 mm | `S11999` |
| 3 | [`Border - 1.5mm.nc`](Cover%20CAM/Border%20-%201.5mm.nc) | 1/16″ (1.588 mm) flat end mill | -1.938 mm | `S11999` |

Engrave first and cut the outline last, so the plate stays held while it is engraved. Keep clamps out of the cutting paths, and read the tool and depth comments at the top of each file before the first run.

## Button caps

The twelve key caps are engraved from a two-layer engraving sheet: ABS with a red body and a white top layer (sold as "engraving plastic" or "two-color engraving sheet"). The legend is cut through the white layer so the red shows through. The Fusion source is [`Button Cap Engraving.f3z`](Button%20Cap%20Engraving.f3z); the G-code is in [`Button Cap CAM`](Button%20Cap%20CAM/), in two sets that are each run in this order:

| Order | File (replace *N* by 1 or 2) | Tool | Depth |
|:--|:--|:--|:--|
| 1 | `Button Cap Set N - Engrave - 0.4mm.nc` | 0.4 mm | 0.3 mm |
| 2 | `Button Cap Set N - Edge - 0.4mm.nc` | 0.4 mm | 0.3 mm |
| 3 | `Button Cap Set N - Cutout - 1.5mm.nc` | 1.5 mm flat end mill | 1.3 mm |

The engraving files are large (up to 18,000 lines). Spindle speed is `S24000` in all of them. Check the depths against the thickness of your sheet before the first run.

## Notes

* The e-stop is a panel-mount mushroom button in the hole at the top right of the cover. It connects to the 2-pin JST XH socket (`J3`, "Em Shutdown") of the carrier board.
* The wheel is a manual pulse generator with A/B quadrature output (the firmware counts 100 detents per revolution). Its four wires go to the 4-pin JST XH socket (`J4`, "Wheel") of the carrier board.
* Check the polarity of the battery connector against the battery/charger header (`JP4`) on the carrier board before you connect a LiPo cell.
