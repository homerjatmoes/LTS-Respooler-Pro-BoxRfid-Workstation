# Perfboard

> Untested. Positions were scaled from the sellers' pictures. Dry-fit every module before you solder, starting with the USB-C power board between the ESP32 sockets.

![Perfboard layout seen from above](board-layout.png)

## Cutting a 5 x 7 cm board to 55.4 x 48.1 mm

Lay it with the 7 cm side running left to right.

1. Take 1.9 mm off the **back** edge only.
2. Cut the left edge **10.7 mm left of the holes for VIN and 3V3** (column 4). Column 1 is then 3.05 mm in.
3. Cut the right edge to a length of 55.4 mm.
4. Drill four 3.2 mm holes, each 3.3 mm in from both edges.

The ESP32 board sits 1 mm in from the left edge, so only its port sticks out.

### With the printed template

![Template and backing plate](../print/perfboard-template.png)

[`perfboard-template.3mf`](../print/perfboard-template.3mf) prints a template and a backing plate, in PLA. Not tried yet. Their outline is the finished size of the board.

1. Lay the template on the board, lettering up. Count the board's first column of holes on the left as column 1, and its first row at the front as row 1.
2. Push 2.54 mm header pins through the template into the board: **row 2, holes 9 to 12** at the front, and **column 2, holes 8 to 11** on the USB side. The other two groups then line up by themselves: row 17, and column 20 on the right.
3. Clamp it with the backing plate underneath, flat side to the board. Drill one 3.2 mm hole, put an M3x16 screw and nut through all three layers, then drill the opposite corner and bolt it. Drill and bolt the last two.
4. Mark around the template. Saw 1 mm outside it, then file flush to both plates.
5. Check the board on the Motor Base's standoffs before you solder.

Drill slowly, since heat softens PLA. Sawing and filing fiberglass makes harmful dust: wear a mask, and keep the work damp.

## Positions

| Part | Position |
|---|---|
| ESP32 sockets, 8.5 mm tall | Columns 4-18, rows 8 and 18 |
| USB-C power board | Between the sockets. Pins in columns 10-11: VCC in row 9, GND in row 16. `port-spacer` goes under its port |
| TMC2209, labels up, on its own pin headers and soldered straight in | Columns 8-15, rows 1 and 6 |
| 100 uF, 25 V | Between columns 17 and 18, row 3 |
| Fan MOSFET, IRLZ44N | Column 20, metal tab to the right: source in row 4, drain in row 5, gate in row 6. The tab is live (drain), so cover it with tape |
| Buck 1, for the ESP32 and LED stick | Under the ESP32, right of the power board. Input to the left, plus at the front |
| Buck 2, for the servo and fan | Front left. Input to the left, plus at the front |
| Buck 3, for the touchscreen | Not on this board: put it next to the touchscreen |

## Assembly

1. Set the power board to 12 V and test it first. The ESP32 covers its switches later.
2. Put insulating tape under the modules, because the perfboard has pads on top.
3. Trim everything underneath to 3 mm or less.
4. Set the board on the four standoffs of the stock **Motor Base** ([print file](../print/LTS-Respooler-Pro-needed-files/motor-base.3mf), also on `stock-parts-plate-3`). The big base has none. Fit three M3x6 screws. **Leave out the back-left one**: its head would touch the power board.
5. Put the back-right screw in before you plug in the ESP32.
6. Lower the case straight down over both ports.
7. Connect only one port at a time.
