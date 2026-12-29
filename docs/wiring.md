# Wiring

> Untested. The ESP32 pins are those of the LTS Driver Board V1.1 schematic, plus two for the touchscreen.
> All grounds connect together. Never plug or unplug the motor while it has power.

All sheets in one file for printing: [wiring-and-layout.pdf](wiring-and-layout.pdf). The perfboard is on its [own page](board.md).

![Power wiring](wiring-1-power.png)

![Signal wiring](wiring-2-signals.png)

![Where everything sits](wiring-3-layout.png)

## Power

Set the PD board to 12 V before connecting anything: **S1 on, S2 off, S3 on**. Check the voltage with a meter.

The round **power switch** goes in the 12 V plus wire. The PD board's GND goes straight to the perfboard.

1. PD board 12 V plus to one switch terminal
2. The other terminal to everything in this table

| 12 V goes to | Which powers |
|---|---|
| TMC2209 VM | Motor. 100 uF, 25 V from VM to GND, close to the driver |
| Buck 1 | ESP32 (VIN) and LED stick |
| Buck 2 | Servo and fan |
| Buck 3 | Touchscreen (VIN) |

Keep the three 5 V outputs apart. Check each one for about 5 V before connecting it.
Unplug the PD power before you connect USB to flash either ESP32.
The switch does not cut everything: the PD board stays live while its cable is plugged in, and a computer's USB cable can power either ESP32. Unplug all of them before working on the wiring.

## ESP32

| Pin | Goes to |
|---|---|
| VIN | 5 V from buck 1 |
| 3V3 | TMC2209 VIO |
| D13 / D14 / D27 | TMC2209 EN / STEP / DIR |
| D23 / D18 | TMC2209 MS1 / MS2 |
| D21 | TMC2209 UART, with 10 kohm from there to 3V3 |
| D22 | The same UART point, through 1 kohm |
| D26 | Servo signal, through 330 ohm |
| D19 | LED stick IN, through 330 ohm |
| D25 | Start/pause rocker (momentary), other side to GND |
| D33 | Runout sensor signal. Its power goes to 3V3, **not 5 V**, and its ground to GND |
| D32 | MOSFET gate through 1 kohm, with 10 kohm from gate to GND |

## TMC2209: Watterott SilentStepStick v2

Other makers order these pins differently, so go by the names on your board.

1. **Close the UART jumper before you mount it.** It is the row of three small pads on the chip side, open from the factory.
   Bridge the **middle pad and the one nearer the UART pin**, not all three. Without it, the firmware can't talk to the driver.
2. Solder the headers so that the **labels face up** and the chip faces the perfboard.
3. Leave **PDN** and **SPRD** unconnected. A voltage on SPRD changes how the motor is driven.
4. The heatsink goes on the labeled side, over the chip, with electrically insulating thermal tape. It must not touch any pin.

| Pins | Go to |
|---|---|
| M1A, M1B | One motor coil |
| M2A, M2B | The other motor coil |
| VM | 12 V, with the 100 uF capacitor from here to the GND beside it |
| VIO | 3V3 |
| GND (both pins) | Ground |

The small trimmer isn't used, because the firmware sets the motor current.

## Servo

| Wire | Goes to |
|---|---|
| Orange (signal) | D26, through 330 ohm |
| Red | 5 V from buck 2, with 100 uF and 100 nF to GND close to the servo |
| Brown | GND |

## Fan

| From | To |
|---|---|
| Fan red, and the striped end of the diode | 5 V from buck 2 |
| Fan black, and the other end of the diode | MOSFET drain |
| MOSFET source | GND |

On an IRLZ44N with the label facing you and the legs down, the legs are gate, drain, source from left to right.

## Touchscreen link

Both boards need the [firmware from this repository](../firmware/README.md).

| Touchscreen | ESP32 DevKit |
|---|---|
| GPIO 1 (TX, on P1) | GPIO 16 |
| GPIO 35 (on P3) | GPIO 17 |
| GND | GND |

The PN532 stays on GPIO 27 (SDA) and 22 (SCL).
