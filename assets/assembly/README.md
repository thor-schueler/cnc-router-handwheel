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
| [`cover.3mf`](cover.3mf) | The cover plate with the cut-outs for the display, keys, selectors and the e-stop |
| [`pcb-carrier-and-compute-top.mp4`](pcb-carrier-and-compute-top.mp4), [`…-bottom.mp4`](pcb-carrier-and-compute-bottom.mp4) | Turntable videos of the two boards stacked, seen from the top and bottom |
| `*.png` | The renderings used on this page |

The three single-part `3mf` files are ready to be sliced or sent to a CNC toolpath generator. Which process you use for each part is up to you; see [Materials](#materials-in-the-prototype).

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

## Materials in the prototype

The photograph in the project README shows an aluminium cover plate on the case. The part files above are the geometry only; choose the material and process that suit your shop.

## Notes

* The e-stop is a panel-mount mushroom button in the hole at the top right of the cover. It connects to the 2-pin JST XH socket (`J3`, "Em Shutdown") of the carrier board.
* The wheel is a manual pulse generator with A/B quadrature output (the firmware counts 100 detents per revolution). Its four wires go to the 4-pin JST XH socket (`J4`, "Wheel") of the carrier board.
* Check the polarity of the battery connector against the battery/charger header (`JP4`) on the carrier board before you connect a LiPo cell.
