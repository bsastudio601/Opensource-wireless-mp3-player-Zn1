
## Links and Sources 

* onshape model link: https://cad.onshape.com/documents/6519192618c5c115dc223153/w/5aded61e4832141a342ea1ea/e/3d287700c3d137a56fc1d809

* pcb: 

<h1 align="center">Opensource-wireless-mp3-player-Zn1</h1>

<p align="center">
  <img src="Assets/render.png" width="600" alt="Render of the Zn1 MP3 player case">
</p>

<p align="center">
  A simple mp3 player powered by esp32 wroom 32 that supports classic bluetooth. Meaning you can connect your wireless earbuds and headphones! But it can do much more than that!</p>

<p align="center">
  <a href="https://cad.onshape.com/documents/6519192618c5c115dc223153/w/5aded61e4832141a342ea1ea/e/3d287700c3d137a56fc1d809">3D model (Onshape)</a> ·
  <a href="https://kicanvas.org/?github=https://github.com/bsastudio601/Opensource-wireless-mp3-player-Zn1/blob/main/TODO-path/your-board.kicad_pcb">PCB viewer</a>
</p>

# PCB Design

The pcb is designed around esp32 wroom 32 which supports a2dp making it significantly easier to directly send audio to your earbuds. 

But There is also and option for wired earphones which uses pmc5102A a reliable chip.

Next for the display im using a classis 1.3 inch oled panel (you can use any color but im using white)

classis tp4056 and ap2112k 3.3v ldo is used it should work fine for our project.

## images of pcb and schematic 
![pcb](Assets/pcb.png)
![sch](Assets/schematic.png)

# Case Design

The case is meant to be printed in **clear SLA resin** (for example from JLCPCB), so the OLED sits behind a thin protective window. In the model, the case is only 1 mm thick in front of the display. FDM printing works too.

> [!WARNING]
> **Printing with FDM?** Edit the top part of the case to remove the obstruction in front of the display before you print.

- The buttons are printed joined together to make ordering easier. **Cut them apart before assembly.**
- There's a hole for a lanyard at the top left.


## images of the case

| Render | Full model |
|--------|-----------|
| ![Render](Assets/render.png) | ![Full model](Assets/full_model.png) |

| Top | Bottom |
|-----|--------|
| ![Top](Assets/top.png) | ![Bottom](Assets/bottom.png) |
