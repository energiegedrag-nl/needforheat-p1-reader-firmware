# Smart meter module

Every 10 minutes the smart meter module reads your gas and electricity meters via the P1 port of your smart electricity meter. It also notes the version and type of your smart meter.

# What is in the box?

<!-- box_contents -->

Depends on your measurement campaign; the sheet in the box says what you received:

<!-- box_options -->

Is anything missing? Contact the organisation that runs your measurement campaign; the contact details are under **Info** in the NeedForHeat app.

# Installation

## 1. Put the module together

If the parts are already attached to each other, go to step 2.

Hold the module with the screen facing you. Click the connector block onto its back, with the arrow pointing up. It fits only one way; press it on straight and firmly.

Did you also receive a battery holder (BatteryBASE)? Click it onto the back of the connector block in the same way.

The connector block has two sockets: the top one is for the smart meter, the bottom one for another P1 reader.

## 2. Connect the smart meter

Find the P1 port on your smart electricity meter.

![P1 port](../assets/P1MeterEnexis.png)

_The P1 port is on the front or bottom of many smart meters, sometimes behind a small cover._

1. Is there already a cable in the P1 port, for example of an energy display or a car charger? Unplug it.
2. Plug the supplied P1 cable into the **top** socket of the module and into the P1 port. You feel a click. Do not use an ordinary telephone cable: it does not work.
3. Did you unplug a cable in step 1? Plug it into the **bottom** socket of the module. The other device then keeps working.

## 3. Switch the module on

Briefly press the **power button on the side** (not the dial). The screen shows a QR code with **Scan met app**.

Pair within 15 minutes (step 4). Otherwise the module switches itself off again; then press the power button again.

Did you receive a USB adapter? Plug the cable into the module and the adapter into a power outlet; the module then switches on by itself. Leave the adapter plugged in.

## 4. Pair the module with the app

In the NeedForHeat app, scan the QR code on the screen and follow the app.

- Choose a **2.4 GHz** Wi-Fi network. Most routers offer it next to 5 GHz. WPA3-only networks do not work; mixed WPA2/WPA3 does.
- Keep the app open until it reports that the first measurement has arrived.

## 5. Check the screen

The screen tells you when something is wrong:

- **geen meter** (no meter): the cable is loose, is in the wrong socket or is not the supplied cable.
- **geen data** (no data): the meter sends nothing. Check that the cable is in the top socket.
- **DSMR 2/3: USB nodig** (USB needed): your smart meter is of an older type and does not supply power.
  - Did you receive a USB adapter? Connect it (see step 3).
  - Did you receive a battery holder? Then the module runs on that and you do not need to do anything.
  - Neither? Use a USB-C cable with adapter of your own, or contact the organisation that runs your measurement campaign.

Does it not work? See the [frequently asked questions](../../../faq/).
