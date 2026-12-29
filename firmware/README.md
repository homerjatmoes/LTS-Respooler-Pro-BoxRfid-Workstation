# Firmware

Two programs, one for each ESP32. They talk over the cable between the console and the case.

| Folder | Runs on | Started from | License |
|---|---|---|---|
| [`respooler/`](respooler/) | ESP32 DevKit in the case | `Code_Driver-Board.ino` from LTS-Respooler, commit `bff4044` | [MIT](respooler/LICENSE) |
| [`touchscreen/`](touchscreen/) | ESP32-2432S028R in the console | `BoxRFID_V4.2.1-X2.ino` from BoxRFID-Touch-Qidi-HEX-Picker, commit `71904d4` | [CC BY-NC-SA 4.0](touchscreen/LICENSE.md) |

> **Not yet run on real hardware.** Both compile. The respooler's logic was tested in a simulation and the screens were drawn and tapped through on a PC.
> Both programs were also started in an ESP32 emulator, connected to each other. Motor, servo, light bar, touch and tag reading still need a real test.

## Flash it

The files are in [`release/`](release/). Unplug the PD power first, and connect only one USB cable at a time.

| Board | File | Address |
|---|---|---|
| ESP32 DevKit | `respooler-full.bin` | `0x0` |
| Touchscreen that already runs BoxRFID | `touchscreen-app.bin` | `0x10000`. Keeps your settings and lists |
| New touchscreen | `touchscreen-full.bin` | `0x0` |

```
pip install esptool
esptool --chip esp32 write-flash 0x0 respooler-full.bin
esptool --chip esp32 write-flash 0x10000 touchscreen-app.bin
```

If it can't connect, hold the board's BOOT button while it tries. Unplug the cable from the touchscreen's P1 connector while you flash the touchscreen, so that USB doesn't feed its 5 V back into buck 3.

To build them yourself in the Arduino IDE, use the esp32 core 3.3.8 with the board "ESP32 Dev Module" for the respooler and "ESP32-2432S028R CYD" for the touchscreen, the default partition scheme, and the libraries listed in [`build-linux.py`](build-linux.py). The ready-made files contain those libraries, under their own licenses.
For the touchscreen, replace TFT_eSPI's `User_Setup.h` with the one in `touchscreen/`.

## First start

Do this with the belt off, so that the motor can't pull anything.

1. Turn on the power. The main menu's Respooler button should say **Load filament**, not **Not connected**.
2. Push a piece of filament into the runout sensor. It should change to **Ready**. If it works the wrong way round, set **Settings, page 3, Sensor signal** to Inverted.
3. **Settings, page 5, Center the guide.** Fit the servo's gear with the guide in the exact middle of its travel. It stays there until you change an end or start winding.
4. **Settings, page 2:** step each end by a few degrees and watch the guide. It should stop short of the frame on both sides.
5. Press Start. If the spool would turn the wrong way, change **Direction**.
6. Try the rocker: it should pause at once, resume on a second press, and end the job when held for a second while paused.
7. Fit the belt and wind a short length at 50% speed first.

The time left is an estimate for a full 1 kg spool at 85% speed, scaled to the size you pick with **From**. After a real run, correct it with **Time for 1 kg**.

With the runout sensor off and **Stop after** on "Runs out", nothing stops the motor by itself. The screen says so in yellow.

## What changed in the respooler

- Takes commands from the touchscreen on GPIO 16 and 17, and sends it the status and settings. Commands over USB still work.
- 58:20 pulleys instead of 52:18, for the guide's spacing.
- The guide's ends are limited to 10-170 degrees, which is 29.3 mm to each side. Its sensor mount touches the frame a little past 29.5 mm.
- 8-LED progress bar with limited brightness, instead of one LED: green while winding, yellow when paused, red blinking for a jam, dim blue without filament.
- Progress sized for a 250 g, 500 g or 1 kg source spool. Without a stop weight it holds at 99% until the filament runs out.
- The runout sensor's signal can be inverted.
- A start button that is held or shorted at power-up doesn't start the motor.
- Wi-Fi and the online update are gone. The update would have replaced this program with the stock one.
- Bluetooth for the phone app is off until you turn it on in the settings, because anyone in range can use it.

## What changed in the touchscreen

- A Respooler button on the main menu, with a status and control screen and five pages of settings. All of it is in `respooler_ui.h`.
- When a job ends, the screen wakes up and offers to write the new spool's tag. It doesn't interrupt typing or tag writing.
- The USB port no longer listens to the computer while the program runs, since the respooler uses that input. Flashing isn't affected.

## The cable's language

One JSON object per line at 115200 baud. Anything that isn't one is ignored.

| Direction | Example |
|---|---|
| To the respooler | `{"CMD":"START"}`, `PAUSE`, `STOP`; `{"SET":{"SPD":85}}`; `{"GET":1}` |
| From the respooler, twice a second | `{"T":"S","ST":"R","P":42,"R":170,"F":1,"C":44}`: state, percent, seconds left, filament, chip temperature |
| From the respooler, after a change | `{"T":"C","SPD":85,...}`: all settings |

States: `I` idle, `R` winding, `P` paused, `A` stopped by a jam, `D` done.
