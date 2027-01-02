# TODO – needforheat-p1-reader-firmware

Open work for this repository. Done items are removed; what the firmware can do is in the [README](README.md#features).

Items that touch several repositories are written out in full in one *lead* repository; the others list them with a link (→). Keep the details up to date in the lead repository only.

## Now: needed to run at home this winter

- [ ] <a id="p1base3"></a>**Test the P1-BASE v3 on a DSMR 2 and a DSMR 3 meter.** It reads two DSMR 5 meters and one that reports DSMR 4.2. No DSMR 2 or 3 meter was available yet. Also affects: needforheat-p1-base-hardware.

## Soon: robustness and correctness

- [ ] <a id="lg"></a>**Landis+Gyr meters.** Several Landis+Gyr meters (E360 series) do not work; one source mentions a non-standard 115200 7E1 serial setting. The firmware now also understands 7E1 at 115200 b/s and uploads `p1_diagnosis__str` when a meter cannot be read; try it on such a meter. Pointers: experiences with the E360 and the Stegen Sensorbox on Tweakers; smart-stuff.nl sells P1 bridges and splitters and documents them openly. Also affects: needforheat-p1-base-hardware.
- [ ] → Batched uploads: finish the field test on battery — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#batch)
- [ ] → Make OTA updates trustworthy and staged — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#ota)
- [ ] → Let generic and device-specific code share buttons — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#buttons)
- [ ] → Stable Bluetooth presence detection — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#btstab)

## Later: features and ideas

- [ ] <a id="p1charge"></a>**P1-BASE charging logic in the generic power manager.** Move it there, with USB detection and the BatteryBASE. Also affects: needforheat-generic-firmware.
- [ ] <a id="p1led"></a>**LED feedback on status and errors.** → [led](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#led)

- [ ] <a id="gateway"></a>**Review features of the old P1 gateway.** Check which features of the earlier gateway are still worth adding.
- [ ] → All device-type settings in platformio.ini — see [needforheat-generic-firmware](https://github.com/energiegedrag-nl/needforheat-generic-firmware/blob/main/TODO.md#config)
- [ ] → Fix links and errors in device manuals — see [needforheat-manuals](https://github.com/energiegedrag-nl/needforheat-manuals/blob/prd/TODO.md#manlinks)
