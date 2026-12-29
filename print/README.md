# Print guide

PETG. Only the case needs supports. None of these have been test-printed.

| File | Replaces | Notes |
|---|---|---|
| `motor-pulley-20t.3mf` | Motor Pulley | Print this first and test the belt fit |
| `spool-pulley-58t.3mf` | Pulley Spool | |
| `fan-lid.3mf` | Electronics Case Lid | The fan blows down into the case. Screws no longer than M3x16 |
| `usb-c-case.3mf` | Electronics Case ESP32 | Supports on the build plate only, so none fill the port openings |
| `port-spacer.3mf` | - | Under the port end of the USB-C power board, with double-sided tape |
| `blank-panel.3mf` | Control Panel | Closes the old button opening |
| `plain-base.3mf` | Base | No lettering. 249 x 132 mm |
| `console-tray.3mf` | - | Screws to the front of the base |
| `console-front.3mf` | - | Two colors: console in filament 1, RFID artwork in filament 2. Sloping face down, no supports, 0.2 mm layers including the first. Measure your parts first, see below |
| `console-front-one-color.3mf` | - | The same part with the artwork engraved 0.6 mm. Print one or the other |
| `reader-clip.3mf` | - | Holds the PN532 |
| `light-bar-cover.3mf` | - | Clear PETG |
| `filament-guide.3mf` | Filament Guide, Filament Switch Stopper | Carries the clear runout sensor. Measure the sensor first, see below |
| `holder-side.3mf` | - | Small-spool holder. **Print 2** |
| `holder-crossbar.3mf` | - | **Print 2** |
| `holder-axle.3mf` | - | Print 1, with a brim |
| `holder-cone-nut.3mf` | - | **Print 2** |
| `all-parts-plate-1.3mf` to `-6` | - | Every part above in the right quantity. Plate 2 has the two-color console front, and supports for the case only. Plate 6 is the clear light bar cover |

The stock parts you still need are in [`LTS-Respooler-Pro-needed-files/`](../LTS-Respooler-Pro-needed-files/).

[`step/`](step/) has an editable STEP file of each part, with the same name. The console front has a second one for the RFID artwork. If you change one, export it again for printing.

## Console: measure your parts first

| Measure | Assumed |
|---|---|
| Touchscreen: board to the front of the glass | 4 mm |
| Touchscreen: how far the picture sits off the board's center | 2.8 mm |
| PN532: board size | 42.7 x 40.4 x 1.6 mm |
| PN532: solder sticking out on the tag side | 1.2 mm at most |
| Momentary rocker: panel hole | 28 x 11 mm |
| Round power switch: panel hole | 19 mm, with a 2 mm notch |

Test tag reading before closing the console, and plug in the touchscreen's cables before screwing it down.
Don't lift the machine by the console: three screws hold it to the edge of the base.

## Filament guide: measure your sensor first

The screw spacing (20.0 mm) comes from a mount made for this sensor. The rest was scaled from pictures.

| Measure | Assumed |
|---|---|
| Center of the filament hole to the nearest long edge | 4.3 mm |
| Screw hole centers to their nearest long edge | 5.0 mm |
| First screw hole center to the end with the round nipple, without the nipple | 5.4 mm |
| Nipple diameter and length | 7 mm, 4 mm |
| Depth of the step beside the filament hole | 7.1 mm |

When you set the end stops in the app, keep the guide within 29.5 mm of the center on each side, so it doesn't touch the frame.
