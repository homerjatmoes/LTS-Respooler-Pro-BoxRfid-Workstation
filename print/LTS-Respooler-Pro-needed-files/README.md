# Stock LTS Respooler Pro parts this build still needs

The STL files are unmodified copies from [LTS-Respooler](https://github.com/LukasT03/LTS-Respooler), `3D Files/STLs Pro`, commit `bff4044`.
Designed by LTS Design, Lukas Tuchscherer. [MIT license](LICENSE).

| File | Print |
|---|---|
| Frame L, Frame R | 1 each |
| Brace Double | 1 |
| Brace Single | 2 |
| Top Roller | 2 |
| Bottom Roller | 2 |
| Linear Rod | 2 |
| Spool Shaft, Spool Center, Spool Nut, Washer Spool Shaft | 1 each |
| Motor Base | 1 |
| Tension Holder, Tension Pulley 1, Tension Pulley 2, Tension Washer | 1 each |
| Gear Filament Guide, Gear Rack | 1 each |
| Cable Clip | 1 |
| TPU Foot 1 | 2, in TPU |
| TPU Foot 2 | 1, in TPU |

Quantities come from the designer's own print profile. The feet aren't in it, so theirs come from the recesses under the base.

## Ready-made plates

Together these hold every part above in the right quantity, for a 270 x 270 mm bed (QIDI Q2). Each plate prints in one filament. Plates 1 to 3 are set to filament 3, white; for another color, change the filament of the parts in the slicer.

| File | Parts | About |
|---|---|---|
| `stock-parts-plate-1.3mf` | Frame L, braces, tension pulleys | 103 g, 3 h |
| `stock-parts-plate-2.3mf` | Frame R, gear rack | 126 g, 3.5 h |
| `stock-parts-plate-3.3mf` | Rollers, rods, spool hub, tensioner, gear, small parts | 150 g, 5.5 h |
| `motor-base.3mf` | Motor Base, set to filament 1, orange | 20 g, 1 h |
| `stock-parts-plate-4.3mf` | Three feet, in TPU | 15 g, 0.5 h |

![Plate layouts](stock-parts-plates.png)

**Motor Base:** it has its own file, to go with the orange parts around it. `motor-base.step` is the same part from the designer's full model. The perfboard mounts on its four standoffs.

- The shapes, orientations, 2 walls, 15% infill and the one painted support (Frame R) are the designer's. The plates add a 5 mm brim to the two rods and the spool shaft, which are tall and thin.
- Automatic supports are off in the files, apart from the painted spots on Frame R.
- Keep the layout as it opens: Arrange can move the small parts out of the frames. OrcaSlicer may say they are too close. That only matters when printing by object, so print by layer.
- Pick your printer and filament in the slicer. Plate 4 needs a TPU profile. Weights and times are OrcaSlicer 2.3.1 estimates with PETG on a Q2.
- The two long feet are the same part. Flip one over for the other side.

The STL files sit where they go in the machine, so lay each one flat if you print it by itself. The designer's
[print profile](https://github.com/LukasT03/LTS-Respooler/tree/main/Print%20Profiles) is for a 256 x 256 mm bed and PLA.

## Stock parts you don't need

| Stock part | Use this from [`print/`](../) |
|---|---|
| Base | `plain-base` |
| Electronics Case (all versions) | `usb-c-case` |
| Electronics Case Lid | `fan-lid` |
| Control Panel (all versions), its Plate and Button | `fan-lid`, and the console |
| Filament Guide, Filament Switch Stopper | `filament-guide` |
| Motor Pulley | `motor-pulley-20t` |
| Pulley Spool | `spool-pulley-58t` |
