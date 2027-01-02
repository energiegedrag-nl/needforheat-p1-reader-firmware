# Smart meter module

Every 5 minutes the smart meter module reads your electricity and gas meter readings through the P1 port of your smart meter and sends them to the research server. The screen always shows how much electricity you use at that moment.

Do you already have another device in the P1 port, such as an energy monitor or a box from your energy supplier? It keeps working: it gets the same data through the module (step 3).

# What is in the box?

<!-- box_contents -->

Depending on your measurement campaign, the box may also contain:

<!-- box_options -->

Something missing? Please contact the organisation of your measurement campaign; the contact details are under **Info** in the NeedForHeat app.

# Installation

## 1. Assemble the module

If the parts are already together, go to step 2. Otherwise:

1. Click the connector block (P1-BASE) onto the back of the module with the screen. It fits only one way: the arrow on the connector block points to the top of the screen. Press it on straight and firmly.
2. Did you get a battery holder (BatteryBASE)? Click it onto the back of the connector block in the same way. The batteries are already in it.

![Connector block with the arrow pointing up](../assets/assembled-back.jpg)

_The back of the connector block: the arrow points up._

![Connector block just before clicking it on](../assets/assemble.jpg)

_Just before clicking it on: the posts and pins of the connector block fit into the back of the module with the screen._

![Module and connector block together](../assets/assembled.jpg)

_Properly clicked on: the connector block fits closely all round._

The connector block has two sockets: the **upper** one is for the cable to the smart meter, the **lower** one for another device you may already have had on the meter.

![The lower socket, for another device](../assets/lower-socket.jpg)

_The bottom: below, the socket for another device; above it, the USB-C port of the module._

## 2. Find the P1 port of your smart meter

![P1 port on a smart meter](../assets/P1MeterEnexis.png)

_Where the P1 port is differs per smart electricity meter: at the top, in the middle or at the bottom, sometimes behind a flap. It is a small square opening, like one for a telephone plug._

![P1 port with the flap open](../assets/p1-port-kaifa.jpg)

_Another example (Kaifa MA304), with the flap open._

## 3. Connect the module

1. Is there already a cable of another device in the P1 port? Unplug it (press the latch) and plug it into the **lower** socket of the module.
2. Plug the short cable from the box into the **upper** socket of the module and into the P1 port of the meter. You feel a click.
3. Let the module hang from the cable, or put it down nearby.

![Short cable in the upper socket](../assets/cable-top-socket.jpg)

_The short cable in the upper socket: on the side of the top of the screen._

![Module on the smart meter](../assets/module-in-meter.jpg)

_This is how the module hangs from the meter: the short cable in the upper socket, and in the lower one the cable of another device, if you have one._

![Green light next to the upper socket](../assets/cable-in-meter.jpg)

_The cable in the P1 port of the meter; the green light blinks when the meter sends data._

Next to each socket there is a green light. It blinks when data goes over that cable: the upper one when the meter sends data, the lower one when your other device gets data. If you connected another device, they usually blink all the time: every second, or every 10 seconds with older meters. Without another device only the upper light blinks, and only when the module measures: every 5 or 15 minutes.

## 4. Switch the module on

The module is delivered switched off. The screen shows **Info? Scan!**, with **Uit** (off) and **Zet aan** (switch on) at the bottom: an e-ink screen keeps its image without power. Scan that QR code with your phone's camera; it leads to this manual and the app.

![Module switched off, not paired yet](../assets/device-off.jpg)

_The module is switched off and has not been paired yet._

Briefly press the **power button on the side** (not the dial). The screen refreshes and shows another QR code, the pairing code, with **Scan met app** and **Aan** (on) at the bottom.

![Module switched on, waiting for the app](../assets/device-on.jpg)

_The module is on and waits for the app. Your screen shows the pairing code in the middle; it is made unreadable here._

This is how the screen shows whether the module is off or on:

- **Uit** (off) and **Zet aan** (switch on): the module is off and does nothing. The QR code (**Info? Scan!**) is for your phone's camera.
- **Scan met app** (scan with the app) and **Aan** (on): the module is on and waits for the app. The QR code is now the pairing code; it only works in the NeedForHeat app.

Pair within 15 minutes (step 5). Otherwise the module switches itself off again and shows **Uit**; then press the power button again.

## 5. Pair the module with the app

Scan the pairing code on the screen **in the NeedForHeat app** (not with your phone's camera) and follow the app.

- As soon as the app is connected, you hear a beep. The screen then shows **Koppelen** with the same steps as the app: Bluetooth, Server, Wifi and Eerste meting.
- Choose a Wi-Fi network on **2.4 GHz**. Most routers offer it next to 5 GHz. WPA2, WPA3 and mixed WPA2/WPA3 all work.
- Keep the app open until it reports that the first measurement has arrived. After that the screen shows the measurements:

![Module that measures: the screen shows the electricity use](../assets/measurements.jpg)

The [frequently asked questions](../../../faq/), question 2, explain everything on the screen.

## 6. Check that the module gets enough power

The module has a rechargeable battery of its own. Most smart meters from about 2016 charge it by themselves. After the first measurement, look at the battery icon at the top right of the screen:

- **a lightning bolt**: your meter gives the module power. Nothing to do.
- **bars**: your meter gives no power or too little, and the module runs on its battery. With a battery holder (BatteryBASE) that works for a few weeks; the screen asks for new batteries in time. Without a battery holder: use the USB adapter.

**USB adapter.** Plug the USB-C cable into the module and the adapter into a socket near the meter. With the adapter the module always has enough power, whichever smart meter you have. One is in the box if your measurement campaign chose so; otherwise you can use a USB-C cable and USB adapter of your own.

Does the screen show a message instead of the measurements, such as **niet gevonden** or **stuurt niets**? See the [frequently asked questions](../../../faq/), question 3.

## 7. After that

- The module is mostly off between measurements: the screen keeps showing the last one. When your meter or the USB adapter gives power, it measures every 5 minutes and sends the measurements every 15 minutes. On its battery it measures every 15 minutes and sends the measurements every 3 hours, all at once. The app shows which of the two applies to your module.
- **The menu** opens when you turn the dial. If the module is off, first briefly press the power button: it switches on and opens the menu.
- Your other device in the lower socket keeps getting data, also when the module is off.

Having trouble? See the [frequently asked questions](../../../faq/).
