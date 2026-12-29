# Print guide

PETG. Only the case needs supports. None of these have been test-printed.

| File | Replaces | Notes |
|---|---|---|
| `spool-holder-plate-1.3mf` | - | Small-spool holder. Delete the "Module tray" in the slicer: the perfboard replaces it. Use a brim on the axle |
| `spool-holder-plate-2.3mf` | - | The second crossbar |
| `motor-pulley-20t.3mf` | Motor Pulley | Print this first and test the belt fit |
| `spool-pulley-58t.3mf` | Pulley Spool | |
| `fan-lid.3mf` | Electronics Case Lid | The fan blows down into the case. Screws no longer than M3x16 |
| `usb-c-case.3mf` | Electronics Case ESP32 | Supports on the build plate only, so none fill the port openings |
| `port-spacer.3mf` | - | Under the port end of the USB-C power board, with double-sided tape |
| `switch-plate.3mf` | - | Holds the 12 x 12 x 10 mm button switch. Print it first and test the legs |
| `panel-button.3mf` | Control Panel Button | For a 7 mm round plunger |
| `control-panel.3mf` | Control Panel | No LED window. The stock Control Panel Plate isn't needed |
| `filament-guide.3mf` | Filament Guide, Filament Switch Stopper | Carries the clear runout sensor. Measure the sensor first, see below |
| `light-base.3mf` | Base | 255 x 132 mm |
| `light-bar-diffuser.3mf` | - | Clear PETG, face down |
| `motor-base-wire-hole.3mf` | Motor Base | The stock part plus a 4.6 mm hole |

The other parts are the stock Respooler Pro prints.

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
