# Opensource-wireless-mp3-player-Zn1

A simple mp3 player powered by esp32 wroom 32 that supports classic bluetooth. Meaning you can connect your wireless earbuds and headphones! But it can do much more than that!

## Links and Sources 

* onshape model link: https://cad.onshape.com/documents/6519192618c5c115dc223153/w/5aded61e4832141a342ea1ea/e/3d287700c3d137a56fc1d809

* pcb: 

# PCB Design

The pcb is designed around esp32 wroom 32 which supports a2dp making it significantly easier to directly send audio to your earbuds. 

But There is also and option for wired earphones which uses pmc5102A a reliable chip.

Next for the display im using a classis 1.3 inch oled panel (you can use any color but im using white)

classis tp4056 and ap2112k 3.3v ldo is used it should work fine for our project.

## images of pcb and schematic 
![pcb](Assets/pcb.png)
![sch](Assets/schematic.png)

# Case Design

The case is planned to be printed in SLA clear resin from JLCPCB though you can use FDM too.

The reason is that i want the oled to be somewhat protected behind a glass or plastic (you can see in the model that in front of the display the case is only 1mm thick)

the buttons is joined to make the print easier to order from priting service cut them before assymblying.

* IF YOU ARE USING FDM , EDIT THE TOP PART OF THE CASE TO REMOVE THE OBSTRUCTION IN FRONT OF THE CASE 

other than that it is a quick print. 

* There is even a hold for lanyard on the left top side!

## images of the case

* first a render!

![render](Assets/render.png)

* the case

![render](Assets/full_model.png)
![render](Assets/top.png)
![render](Assets/bottom.png)

