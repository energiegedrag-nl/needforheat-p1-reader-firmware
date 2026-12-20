# TODO – needforheat-p1-reader-firmware

Open work for this repository. Done items are removed; what the firmware can do is in the [README](README.md#features).

Items that touch several repositories are written out in full in one *lead* repository; the others list them with a link (→). Keep the details up to date in the lead repository only.

## Now: needed to run at home this winter

- [ ] <a id="p1base3"></a>**Test the P1-BASE v3 support on hardware.** Charge window, LED dimmer and diagnosis; check the e-ink screens 8 and 9 on the panel. With a BatteryBASE on a DSMR 2/3 meter: check that the module runs on it, how long, and change the text *DSMR 2/3: USB nodig*, which is then wrong. Also affects: needforheat-p1-base-hardware.


## Soon: robustness and correctness

- [ ] <a id="photos"></a>**Photos for the manual,** when the P1-BASE has arrived: (1) the parts as they lie in the box: CoreInk, P1-BASE, P1 cable. (2) How the P1-BASE clicks onto the back, arrow up. (3) The module connected to a smart meter, with another reader in the bottom socket. (4) The measurement screen. (5) The options: with a BatteryBASE behind it, and with the USB adapter.
- [ ] <a id="lg"></a>**Landis+Gyr meters.** Several Landis+Gyr meters (E360 series) do not work; one source mentions a non-standard 115200 7E1 serial setting. Find out what is needed in firmware or hardware. Pointers: experiences with the E360 and the Stegen Sensorbox on Tweakers; smart-stuff.nl sells P1 bridges and splitters and documents them openly. Also affects: needforheat-p1-base-hardware.
- [ ] → Upload every few hours instead of every round (on a DSMR 2/3 meter about twice the battery life; with a BatteryBASE 1–2 months), wear levelling of the persistent memory; the P1 reader still needs its `nfhbuf` partition — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#batch)
- [ ] → Make OTA updates trustworthy and staged — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#ota)
- [ ] → Move to the v3 line (ESP-IDF 6) — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#idf6)
- [ ] → Let generic and device-specific code share buttons — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#buttons)
- [ ] → More on the e-ink overview — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#einkstatus)
- [ ] → Stable Bluetooth presence detection — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#btstab)

## Later: features and ideas

- [ ] <a id="p1charge"></a>**P1-BASE charging logic in the generic power manager.** Move it there, with USB detection and the BatteryBASE. Also affects: needforheat-generic-firmware.
- [ ] <a id="p1led"></a>**LED feedback on status and errors.** → [led](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#led)

- [ ] <a id="gateway"></a>**Review features of the old P1 gateway.** Check which features of the earlier gateway are still worth adding.
- [ ] → All device-type settings in platformio.ini — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#config)
- [ ] → Finish the rename from Twomes to NeedForHeat (NFH) — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#rename)
- [ ] → CONTRIBUTING.md with the branching workflow — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#contrib)
- [ ] → Fix links and errors in device manuals — see [needforheat-manuals](https://github.com/energiegedrag-nl/needforheat-manuals/blob/prd/TODO.md#manlinks)
