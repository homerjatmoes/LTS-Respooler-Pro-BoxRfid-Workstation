# Print guide

PETG. No supports. Every file here slices in OrcaSlicer 2.3.1 with its QIDI Q2 profile, but most have not been test-printed. The breakaway version of the console front has been printed in PETG: the edges came out clean, and the wedges and switch plug worked. The first USB plug came loose, so this one is held more firmly and hasn't been printed yet.

Lettering and logos are a second color, level with the surface and 0.6 mm deep. That face goes on the build plate, with 0.2 mm layers including the first and a 0.4 mm nozzle.
Load **1 orange, 2 black, 3 white**. Orange parts have black lettering, black parts have white. Print the clear diffuser on its own.

| File | Replaces | Notes |
|---|---|---|
| `motor-pulley-20t.3mf` | Motor Pulley | Print this first and test the belt fit |
| `spool-pulley-58t.3mf` | Pulley Spool | One color. Outer face down |
| `fan-lid.3mf` | Electronics Case Lid, Control Panel | One flat piece, outside face down. Takes six of the lid screws, one more than stock. The fan blows down into the case. Fan screws no longer than M3x16 |
| `usb-c-case.3mf` | Electronics Case ESP32 | Electronics case with USB-C power. One color, upright. Flat top, without the slope for the old control panel |
| `usb-c-case-breakaway.3mf` | Electronics Case ESP32 | The same case with snap-out supports in the openings and a tie across its open end. [How to use it](#electronics-case-with-breakaway-supports) |
| `flash-nameplate.3mf`, `port-power-nameplate.3mf` | - | They read Flash and Power. Black with white lettering. Glue into the recesses beside the USB-C ports. Their cut corners differ, so each fits only its own recess |
| `port-spacer.3mf` | - | Under the port end of the USB-C power board, with double-sided tape |
| `plain-base.3mf` | Base | No lettering, and a flat underside with no foot recesses, so it needs no supports. 249 x 132 mm |
| `base-mat-tpu.3mf` | TPU Foot 1, TPU Foot 2 | One 2 mm TPU mat under the whole base, in place of the three feet. About 44 g. [How to fit it](#tpu-base-mat-and-console-mat) |
| `console-mat-tpu.3mf` | - | A 1.4 mm TPU mat for under the console, about 8 g. With the base mat on, both stand at the same height |
| `tpu-mats-plate.3mf` | - | Both TPU mats on one plate |
| `console-tray.3mf` | - | Screws to the front of the base |
| `case-lid-tray-plate.3mf` | - | The electronics case and console tray with their breakaway supports, plus the fan lid, reader clip and power board spacer, on one plate. Orange, about 122 g and 4 h 32 min in PETG on a Q2 |
| `console-tray-breakaway.3mf` | - | The same tray with a snap-out plug in the wire opening. [Picture](console-tray-breakaway.png) |
| `console-front.3mf` | - | Two colors: console in filament 1, RFID artwork in filament 2. Sloping face down, no supports, 0.2 mm layers including the first. Measure your parts first, see below |
| `console-front-breakaway.3mf` | - | The same console front with snap-out supports, for PETG that curls at the edge beside the USB opening. Red and black artwork: 1 orange, 2 black, 4 red. [How to use it](#console-front-with-breakaway-supports) |
| `perfboard-template.3mf` | - | Tool, not part of the machine: a drilling and cutting template for the perfboard, with a backing plate. PLA. [How to use it](../docs/board.md#with-the-printed-template) |
| `reader-clip.3mf` | - | Holds the PN532 |
| `front-panel.3mf` | - | Black (filament 2) with white lettering (filament 3). Face down, no supports, 0.2 mm layers including the first |
| `power-nameplate.3mf` | - | Reads **On\\Off**, for the main switch. Same colors. Glues into the recess on the left side and ends up level with it; the cut corner shows which way it goes |
| [`one-color/`](one-color/) | - | Spares with **engraved** lettering, for printing without a color change |
| `clear-diffuser.3mf` | - | Clear PETG. Goes behind the LED windows. The file sets one wall and 100% monotonic infill, for an even glow with no wall lines in the windows |
| `filament-guide.3mf` | Filament Guide, Filament Switch Stopper | Carries the clear runout sensor. Measure the sensor first, see below |
| `holder-side.3mf` | - | Small-spool holder. **Print 2** |
| `holder-crossbar.3mf` | - | **Print 2** |
| `holder-axle.3mf` | - | The axle with its red dot and a snap-off brace, and the white plug. 2 black, 3 white, 4 red. About 36 g, 2 h 30 min. [How it goes together](#spool-axle-and-cones) |
| `holder-cones-plate.3mf` | - | Both cones on one plate. Same filaments. About 44 g, 1 h 40 min |
| `holder-cone-right.3mf` | - | Right cone, red arrows, left-hand thread |
| `holder-cone-left.3mf` | - | Left cone, white arrows, right-hand thread |
| `all-parts-plate-1.3mf` to `-6` | - | The other parts in the right quantity; the axle and cones have their own plate. 1: console front, orange and black. 2: front panel and nameplates, black and white. 3: case, lid, console tray, filament guide, small parts. 4: holder sides and crossbars, large pulley, reader clip. 5: base. 6: diffuser, clear |

The stock parts you still need are in [`LTS-Respooler-Pro-needed-files/`](LTS-Respooler-Pro-needed-files/), with four ready-made plates.

**The perfboard mounts on the stock Motor Base**, which is in that folder: [3MF](LTS-Respooler-Pro-needed-files/motor-base.3mf), [STEP](LTS-Respooler-Pro-needed-files/motor-base.step), [STL](LTS-Respooler-Pro-needed-files/Motor%20Base.stl).

[`stl/`](stl/) has an STL of each new part to preview on GitHub.

[`step/`](step/) has an editable STEP file of each part, with the same name. Parts with lettering or artwork have a second one for their artwork or lettering. If you change one, export it again for printing.

## Console front with breakaway supports

![The four snap-out pieces](console-front-breakaway.png)

The short piece of wall beside the USB opening gets all its passes in about a second, so it stays soft and can curl. This version adds:

- A wedge under the leaning edge on each side, held by eight small tabs, a plug in the switch hole, held by five, and a plug in the USB opening, held by five feet and six side tabs
- A slow zone (`Slow corner`) that gives that wall about four times as long to cool

Turn automatic supports **off**. In the filament's cooling settings, set the overhang fan threshold to 25% or lower and the overhang fan to 100%.
Cut each wedge's tabs from the top down, push the plugs out, and file the nubs flush. Don't file the groove the front panel slides in.

## Electronics case with breakaway supports

![The six snap-out pieces](usb-c-case-breakaway.png)

Not printed yet. Turn automatic supports **off**. The pieces touch the case only at small tabs:

- **End tie**, a solid panel across the open end, 14 tabs. It keeps the two walls parallel while the case prints and cools
- **Back window plug**, 13 tabs, and **wire plug** in the front, 9 tabs. Push them out
- **USB-C plugs**, one piece for both ports, 5 tabs. It comes out **inward**: push from the outside
- **Two recess fillers**, one for each nameplate, 6 tabs each. Snip the feet and pry them out from the outside

Let the case cool fully before you cut the end tie. File the nubs in the nameplate recesses flat, so the plates sit level.
The case on `all-parts-plate-3.3mf` is the plain one.

## Console tray with a breakaway plug

![The snap-out plug](console-tray-breakaway.png)

Not printed yet. Turn automatic supports **off**. The plug fills the 18 x 12 mm wire opening in the back wall, held by three feet and six side tabs. Snip the feet, then push it out.
The screw holes, cable-tie holes and cable-tie gaps are 4 mm wide or less, so they need no support.

## TPU base mat and console mat

![Both mats, from below](base-mat-tpu.png)

Not printed yet. The base mat follows the base's outline, 0.5 mm in from the edge, with the same center opening. Print it flat in TPU, without supports.

- **Screws stay within reach.** Every opening is 9 mm wide over a 5.7 mm screw recess. The paired frame screws share one slot, and the two near the front edge have U-shaped notches, so there are no thin strips.
- **To fit it,** look through the openings and center the screw recesses in them, then glue it. Use an adhesive that suits both TPU and PETG, and keep it out of the screw recesses. Either face can go up.
- It also fits a base printed with the old foot recesses. Glue only the flat areas around them.
- **The console mat** is 1.4 mm thick, not 2 mm, because the console's underside is 0.6 mm lower than the base's. It sits 7 mm in from the console's edges. Glue it on centered, with the machine upside down.

## Spool axle and cones

![Axle and cones](holder-axle-and-cones.png)

Not printed yet. Try `fit-test/axle-thread.3mf` first. The thread is 16 mm across with a 5 mm pitch and 45 degree sides, so it prints upright without supports.

| Side, seen from the front | Color | Thread | Spins and tightens, seen from that side |
|---|---|---|---|
| Right | Red | Left-hand | Counterclockwise |
| Left | White | Right-hand | Clockwise |

### Take the brace off the axle

![The brace around the axle](holder-axle-brace.png)

The axle prints upright, so two half shells with fins (blue) steady its lower half. They touch it only at 16 small tabs, all on smooth areas and none in the thread. Turn automatic supports **off**.

1. Let it cool, then peel off the one-layer foot.
2. Cut the tabs through the two slits with a thin blade. They sit just inside the slits, near the bottom and at the middle of the axle.
3. Pull the halves apart, one to each side, and file the nubs flush.

### Put it together

1. Press the white plug into the pocket in the axle's end with a drop of glue, white face out.
2. Put the red cone on the end with the red dot, and the white cone on the end with the white dot, with the spool between them. Turn each cone the way its arrows point to tighten it.
3. Set the axle in the holder with **red on the right**. Load the spool so the filament comes off the top toward the front, and the spool turns the way the arrows point.

The axle drags a little in its slots, which should tighten both cones as the spool turns. Turned the other way, it would loosen both.

## Console: measure your parts first

Print the [fit test pieces](fit-test/README.md) before the large console parts.

| Measure | Assumed |
|---|---|
| Touchscreen: board to the front of the glass | 4 mm |
| Touchscreen: how far the picture sits off the board's center | 2.8 mm |
| PN532: board size | 42.7 x 40.4 x 1.6 mm |
| PN532: solder sticking out on the tag side | 1.2 mm at most |
| Momentary rocker: panel hole | 28 x 11 mm |
| Round power switch: panel hole | 19 mm, with a 2 mm notch |
| Light bar | 54 x 10 x 1.6 mm board |

The front panel slides up into the console front from below, with 0.3 mm of room at the sides and top. The tray keeps it in, without glue or screws.

1. Put the diffuser and the light bar into the panel's back, then clip in the rocker.
2. Fit the touchscreen and the PN532 to the console front.
3. Slide the panel up.
4. Lower the front onto the tray and fit the four side screws.

Test tag reading before closing the console, and plug in the touchscreen's cables before screwing it down.
Don't lift the machine by the console: three screws hold it to the edge of the base.

## Filament guide: measure your sensor first

Print the [sensor fit test](fit-test/README.md#sensor) before the whole guide.

The screw spacing (20.0 mm) comes from a mount made for this sensor. The rest was scaled from pictures.

| Measure | Assumed |
|---|---|
| Center of the filament hole to the nearest long edge | 4.3 mm |
| Screw hole centers to their nearest long edge | 5.0 mm |
| First screw hole center to the end with the round nipple, without the nipple | 5.4 mm |
| Nipple diameter and length | 7 mm, 4 mm |
| Depth of the step beside the filament hole | 7.1 mm |

The guide touches the frame a little past 29.5 mm from the center. The [firmware here](../firmware/README.md) stops it at 29.3 mm, as long as you fit its gear with the guide centered.
