# Smart meter module - frequently asked questions

## 1. What does the smart meter module measure?

Every 5 minutes (on its battery every 15 minutes) the module reads through the P1 port of your smart meter:

- the readings of your electricity meter: use and return, at the off-peak and the normal rate;
- the reading of your gas meter;
- the DSMR version and the type of your smart meter.

Besides that the battery voltage of the module, to see whether it gets enough power.

## 2. What is on the screen?

![Screen with the measurements](../assets/measurements.jpg)

- **Top**: Wi-Fi, the day and time of the measurement on the screen, and the module's battery:
  - bars: the module runs on its battery; the more bars, the fuller;
  - a lightning bolt: the module gets power from the smart meter or the USB adapter, and the battery is being charged or is full;
  - a plus: the battery holder (BatteryBASE) charges the battery from its AAA batteries.
- **Middle**: **stroom** (electricity) in kW: what you take from the grid at that moment. A number with a minus means you return electricity, for example with solar panels.
- **Boxes below it**:
  - **DSMR**: the version of your smart meter;
  - **2e lezer** (second reader): **ja** (yes) when another device in the lower socket asks for data at that moment, otherwise **nee** (no). Without another device it always says **nee**;
- **Bottom**: a cloud with a check mark and **verstuurd** (sent): all measurements have been sent. If it shows a time, that is when measurements were last sent; the newer ones go along the next time. A crossed-out cloud with *N metingen* means those measurements have not been sent yet; the module keeps them and sends them later.

The screen refreshes with every measurement, so the numbers are at most 15 minutes old.

## 3. The screen shows a message instead of the measurements

Then the module reads no data from the meter. The screen shows **slimme meter** (smart meter), with what is wrong in large letters below it and what you can do at the bottom:

![Screen with the message that the smart meter is not found](../assets/meter-not-found.jpg)

- **niet gevonden** (not found): the module sees no meter. Is the short cable in the **upper** socket of the module and in the P1 port of the meter, both with a click? Use the cable from the box: another cable may be wired the other way round.
- **stuurt niets** (sends nothing): the meter is connected but sends nothing. Unplug the cable at both ends for a moment and plug it in firmly again. Is the cable in the lower socket of the module? Then swap the cables: the cable to the meter belongs in the upper one.
- **slecht contact** (bad contact): the meter supplies too little power, usually because a plug does not make good contact. Plug the cable in again at both ends.
- **overbelast** (overloaded): the meter powers the module and your other device, and together that is too much. The module then charges more slowly or not at all; it still measures. If the message stays, use the USB adapter.
- **DSMR 2/3: USB nodig** (USB needed): your meter is older and gives no power. Use the USB adapter (question 6).

If you plug the cable into a smart meter that gives power (DSMR 4 or 5) within 10 minutes after **niet gevonden** appeared, the module measures within seconds. Otherwise check after the next measurement, at most 15 minutes later, whether the message is gone. If you do not want to wait: open the menu and choose **Nu meten**. If it does not help, please contact us.

## 4. I already had another device on the P1 port

For example an energy monitor, a smart thermostat or a box from your energy supplier. Plug the cable of that device into the **lower** socket of the module. It then gets the same data as straight from the meter, also when the module is off or asleep.

When your device asks for data, the screen shows **ja** at **2e lezer**, and the green light next to the lower socket blinks.

## 5. What do the green lights mean?

Next to each socket there is a green light. It blinks when data goes over that cable:

- **upper light**: the meter sends data, because your other device or the module asks for it. Most other devices ask all the time: then the light blinks every second (DSMR 5) or every 10 seconds (older meters). The module itself only asks briefly every 5 or 15 minutes.
- **lower light**: your other device gets data. This does not go through the module with the screen, so it also works while that is off (with DSMR 2 and 3 the light then stays dark).

If the upper light stays on while the module is on, there is probably no cable in the upper socket, or the meter sends nothing (question 3).

## 6. Does the module get enough power?

The module has a rechargeable battery of its own. How it is charged depends on your smart meter (see **DSMR** on the screen):

- **DSMR 5** (most meters from about 2016): the meter charges the module through the P1 port. The battery icon at the top right then shows a lightning bolt. To charge, the module stays on for a few minutes after a measurement.
- **DSMR 4**: the meter gives too little power to charge. The module needs a battery holder (BatteryBASE) or the USB adapter.
- **DSMR 2 or 3**: the meter gives no power. The module needs a battery holder (BatteryBASE) or the USB adapter. The module has not been tested with these meters yet.

How long does a fully charged module last when the meter does not charge it? These are estimates; the test is still running:

- without a battery holder: about 10 days;
- with a battery holder and 3 full rechargeable AAA batteries: about 3 weeks;
- with a battery holder and 3 new ordinary (alkaline) AAA batteries: about 4 weeks.

Older or not completely full batteries and poor Wi-Fi reception can make it shorter.

With the USB adapter in a socket the module always has enough power. In the menu under **Batterij** you see how full the battery is and how long it will last.

When the battery runs low, the screen asks in time to connect the USB adapter. If **AAA leeg** shows at the bottom right, replace the 3 AAA batteries in the battery holder.

## 7. How do I connect the module to Wi-Fi again?

For example after a new router or a new Wi-Fi password:

1. Open the menu (question 8), choose **Wifi opnieuw** and then **Ja, wifi vergeten**.
2. The module restarts and shows the QR code with **Scan met app**.
3. Scan that QR code in the NeedForHeat app and follow the app.

Earlier measurements are kept.

## 8. What is in the menu?

Turn the dial on the side up or down: the menu opens. If nothing happens, the module is off: first briefly press the power button on the side (not the dial); it switches on and opens the menu. Turn up and down to choose, press to open:

- **Status**: name and version of the module, the Wi-Fi network, when data was last sent and how many measurements are waiting.
- **Batterij**: voltage, charge, whether there is power and how long the battery will last. With a battery holder also the voltage of the AAA batteries.
- **Batterijpiep**: switches a beep on or off for when the battery is nearly empty. The module then beeps three short times at every measurement, only between 8:00 and 21:00. You have to confirm this.
- **Nu meten**: the module measures and sends at once, and then looks for new firmware. If there is any, it fetches it and restarts by itself. Useful, for example after moving a cable.
- **Scherm verversen**: redraws the screen completely, against marks from bright light.
- **Info**: a QR code to this manual.
- **Wifi opnieuw**: the module forgets the Wi-Fi network and shows the QR code (question 7). You have to confirm this.
- **Uitzetten**: the module switches itself off until you briefly press the power button (question 10). You have to confirm this.
- **Herstarten**: the module restarts. You have to confirm this.
- **terug**: back to the measurements. This also happens by itself, half a minute after you last used the dial.

## 9. The dial or the screen does not respond

Between two measurements the module is mostly off, to save power. The e-ink screen keeps its last image, also without power: the module looks awake, also when it is not.

- **The screen shows the measurements**: briefly press the **power button on the side**. The module switches on and opens the menu.
- **The screen shows a QR code with *Info? Scan!*, without *Uit* and *Zet aan***: the module has been switched off (question 10). Briefly press the power button.
- **The screen shows *Info? Scan!* with *Uit* and *Zet aan* at the bottom**: the module has not been paired yet and is off. Briefly press the power button and pair it with the app (see the installation manual).
- **The screen no longer changes**: hold the dial pressed for 10 seconds. After two beeps the module restarts and the screen is redrawn completely.

If the module still does not respond, the battery is probably empty: connect the USB adapter (question 6). If that does not help, please contact us.

## 10. How do I switch the module off, and on again?

Normally you do not need to: the module switches itself off between two measurements. If the researcher asks you to switch it off, for example at the end of the measurement period:

1. Open the menu (question 8).
2. Choose **Uitzetten** and then **Ja, uitzetten**.
3. You hear a long beep and the screen shows a QR code with **Info? Scan!**. The module now measures and sends nothing, not even on the USB adapter.

Your other device in the lower socket keeps getting data.

To switch it on again: briefly press the power button. The module switches on and measures again as before. In a smart meter that gives power (DSMR 4 or 5) it measures at once. There are no measurements for the time it was off.

## 11. I have the older smart meter module: a black box with a K button

It runs on a USB adapter and has no screen. Each time it reads the meter, a light blinks green twice; if that fails, red twice.

Connecting it to Wi-Fi again:

![Wi-Fi reset of the older smart meter module](../assets/p1-gateway-wi-fi-reset.jpg)

1. Press and hold the K button (you feel a distinct click).
2. Release the button after a little over 10 seconds, after you have seen a green light blink 5 times (in bright light you may not see it).
3. In the NeedForHeat app, scan the QR code of the smart meter module again and follow the app.

## 12. Where can I find technical information?

The source code is on GitHub: [needforheat-p1-reader-firmware](https://github.com/energiegedrag-nl/needforheat-p1-reader-firmware). The design of the connector block: [needforheat-p1-base-hardware](https://github.com/energiegedrag-nl/needforheat-p1-base-hardware).

## Other questions?

Please contact the organisation that runs your measurement campaign; the contact details are under **Info** in the NeedForHeat app.
