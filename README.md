![Status](https://img.shields.io/badge/status-in%20progress-orange)
![License](https://img.shields.io/badge/license-MIT-blue)


<h1 align="center">Opensource-wireless-mp3-player-Zn1</h1>


<p align="center">
  <img src="Assets/render.png" width="600" alt="Render of the Zn1 MP3 player case">
</p>

<p align="center">
  A simple mp3 player powered by <b>esp32-wroom-32</b> that supports classic bluetooth. Meaning you can connect your wireless earbuds and headphones! But it can do much more than that!</p>

<p align="center">
  <a href="https://cad.onshape.com/documents/6519192618c5c115dc223153/w/5aded61e4832141a342ea1ea/e/3d287700c3d137a56fc1d809">View 3D Model (Onshape)</a> ·
  <a href="https://kicanvas.org/?github=https://github.com/bsastudio601/Opensource-wireless-mp3-player-Zn1/blob/main/PCB/Opensource-wireless-mp3-player.kicad_pcb">View PCB</a>
  <a href="https://kicanvas.org/?github=https://github.com/bsastudio601/Opensource-wireless-mp3-player-Zn1/blob/main/PCB/Opensource-wireless-mp3-player.kicad_sch">View Schematic</a>
</p>

> [!CAUTION]
> ** As of now do not attempt to built it. I still have to built and test it myself to make it polished. This message will be removed once im confident enough to encourage others to follow this repo. **

# Contents
- [PCB Design](#pcb-design)
- [Case Design](#case-design)
- [How to build](#how-to-built)
- [Materials](#materials)
- [Future Updates](#future-updates)

# PCB Design

The pcb is designed around **esp32-wroom-32** which supports **A2DP** making it significantly easier to directly send audio to your earbuds. 

- But There is also and option for wired earphones which uses pmc5102A a reliable chip.

- Next for the display im using a classis 1.3 inch oled panel (you can use any color but im using white)

- classis tp4056 and ap2112k 3.3v ldo is used it should work fine for our project.

> [!NOTE]
> You can skip the CH340 Programmer chip and its components and use the programming pads to programm with a separate programmer.

## images of pcb and schematic 


![Schematic](Assets/schematic.png) 
![PCB](Assets/pcb.png) 

# Case Design

The case is meant to be printed in **clear SLA resin** (for example from JLCPCB), so the OLED sits behind a thin protective window. In the model, the case is only 1 mm thick in front of the display.

- The buttons are printed joined together to make ordering easier. **Cut them apart before assembly.**

- There's a hole for a lanyard at the top left.


> [!WARNING]
> **Printing with FDM?** Edit the top part of the case to remove the obstruction in front of the display before you print.

> [!WARNING]
> I used the tolerence for sla resing priting from jlcpcb you might need to do some test print if you are priting on your own printer.


## images of the case


![Full model](Assets/full_model.png) 
![Top](Assets/top.png) 
![Bottom](Assets/bottom.png)

# How to built 

## Step 1: the pcb 


- First you have to order the pcb from your choice of pcb manufaturer. you can have it ordered assembled or you can assembly on your own you in which case you might need a hot plate or hot air gun but can be done with a soldering iron too.

- [Click here to Download Gerber Files (.zip) to uploading to the pcb manufacturer](PRODUCTION/pcb.step)

- you can leave out the ch 340 Programmer circuit on board but i suggest not too.


- lets talk about the battery, tp4056 can charge a varity of battery upto 1000mah but you need to change the value of caps if you are using anything lower than 1000mah in that case check the datasheet. 

- [Check here to download the schematic it has more details about other values to keep in mind too](PCB/Opensource-wireless-mp3-player.kicad_sch)

- With this our pcb is complete!

> [!TIP]
> you can just buy the generic modules like sd card reader, 1.3 inch oled display, esp 32 wroom, pmc5102 dac module and desolder components from them if it is cheaper. but make sure to read datasheets for them and check the values of each components if you are doing this.



## Step 2: Uploading the code

- [Click here to download the code](CODE)

- Probably the easiest part. plug in the usb C (you must use an cable that support data transfer)

- open vs code if you are using platform.io option and select the proper board and hit upload. Its same if you are using arduino IDE too.

- if you are using external programmer just connect the RX TX BOOT EN GND and V+ wires corretly and upload the code as usual.

> [!CAUTION]
> CODE IS NOT FINISHED RIGHT NOW. IT IS A PROOF OF CONEPECT TEST CODE. I CANT CODE ANY FURTHER WITHOUT TESTING WITH THE MODULES BUT EXPECT TO GET FULL RELEASE IN MID 2027.

## Step 3: Assembly

- [Print all the parts here](PRODUCTION/case)

- now we need to prepare the case and assemble everything. 

- first insert the heatinserts on the top half of the case its in the BOM section [Materials](#materials)

- then prepare the buttons meaning seperating each button with a cutter after that place then in each hole on the top half of the case.

- now place the pcb facing down on the top half of the case,

- use double sided tape to stick the battery to the bottom half and place that on the top half of the case too.

- now screw in the screws. [Materials](#materials)

## thats the basic assembly of our mp3 player!

# Materials

| Part | Qty |
|-----|-----|
| Heatinsert M2x3| 4 |
| screw M2x8| 4 |
| assebled pcb| 1 |
| case top | 1 |
| case bottom | 1 |
| print button panel | 1 |
| Usb C | 1 |
| usb programmer | 1 |

# Future Updates 

- for now i just plan to make it work then later i plan to slowly add more features.
i plan to make it automatically update over wifi!

# Ai usage in making of this
 
 Ai cant replace pcb designing and cad for now. But it can help you along the way. I mostly used claude to find the datasheets i need and navigate though onshape and kicad as its my second hardware project and is much more complex than my first one.

# Conclusion
The idea of it was born from me needing a small wireless mp3 player and console to play game or tinker with. So i think its a great way to do that its quite small too and relatively easy to make. and hope you have a nice time building this once it comes out.





