# LTS Respooler Pro + BoxRFID workstation

A filament respooler and an RFID tag station in one unit, run from a single USB-C cable. It builds on the
[LTS Respooler Pro](https://github.com/LukasT03/LTS-Respooler) and [BoxRFID-Touch](https://github.com/TinkerBarn/BoxRFID-Touch).

> **Status: in progress and untested.** The parts were checked against the Pro's CAD only. Nothing here has been printed or powered up yet.
> Have someone qualified check the design and wiring before you use it.

## What is different from the stock Pro

- No custom PCB: off-the-shelf modules on a cut 5 x 7 cm perfboard
- USB-C PD power (12 V) in place of the barrel jack
- A lift-off holder for small spools (118 mm, up to 140 mm) that feeds standard spools below
- 20/58-tooth pulleys for a common HTD 3M, 420 mm, 6 mm wide belt
- A lid for a standard 30 x 30 x 10 mm fan
- A front console with the touchscreen, the tag reader, an 8-LED progress bar, a start/pause rocker and a power switch

| Part | State |
|---|---|
| Printed parts in [`print/`](print/) | Designed, not test-printed |
| [Firmware](firmware/README.md) for both ESP32 boards | Written and compiled, tested on a PC only |

- [Parts list](docs/parts.md)
- [Wiring diagrams](docs/wiring.md), or [all sheets as a PDF](docs/wiring-and-layout.pdf)
- [Perfboard layout](docs/board.md)
- [Firmware, flashing and first start](firmware/README.md)
- [Print guide](print/README.md)
- [Stock LTS parts you still need](print/LTS-Respooler-Pro-needed-files/README.md)

## Credits and licenses

| Part | From | License |
|---|---|---|
| Respooler design, the parts in `print/` made for it, `print/LTS-Respooler-Pro-needed-files` (unmodified), and `firmware/respooler` (changed) | [LTS Design, Lukas Tuchscherer](https://github.com/LukasT03/LTS-Respooler), commit `bff4044` | [MIT](licenses/LTS-Respooler-MIT.txt) |
| `firmware/touchscreen` (changed) and `firmware/build-linux.py` | [BoxRFID-Touch by TinkerBarn](https://github.com/TinkerBarn/BoxRFID-Touch), through the [hex picker version](https://github.com/homerjatmoes/BoxRFID-Touch-Qidi-HEX-Picker), commit `71904d4` | [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/) |

Each part keeps the license of the project it comes from, and changes to it are shared under that same license.
The touchscreen firmware is non-commercial and share-alike. This project is not made or supported by LTS Design or TinkerBarn.
