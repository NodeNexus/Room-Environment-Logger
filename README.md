# Room logger

Temperature, humidity, light and air in one CSV row every ten seconds.

**[Try it in your browser](https://nodenexus.github.io/Room-Environment-Logger/)**

[![Room logger, shown in its browser demo](https://nodenexus.github.io/Room-Environment-Logger/preview.png)](https://nodenexus.github.io/Room-Environment-Logger/)

## What it does

- Averages five readings into one row, which evens out noise.
- Prints plain CSV that any spreadsheet opens.
- Leaves a column empty when its sensor is not answering, never a made-up zero.
- Comes with a script that saves the rows with date and time.

## Parts

- Raspberry Pi Pico
- DHT22
- Light-dependent resistor and a 10 kΩ resistor
- MQ-135 gas sensor module
- 10 kΩ and 20 kΩ resistor

## Wiring

| Part | Pin | Board | Note |
|---|---|---|---|
| DHT22 | DATA | GP2 |  |
| Light sensor | divider | GP26 | LDR to 3.3 V, 10 kΩ to GND |
| MQ-135 | AOUT | GP27 | through a 10 kΩ / 20 kΩ divider, the Pico takes 3.3 V at most |

MQ-135 to VBUS (5 V), everything else to 3.3 V, all grounds together.

## Build it

1. Add the Pico boards to the Arduino IDE: paste `https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json` under *Additional boards manager URLs*, then install **Raspberry Pi Pico/RP2040**.
2. Open `RoomEnvironmentLogger.ino`, choose the board **Raspberry Pi Pico** and upload.
3. Close the Serial Monitor and run `python tools/serial_to_csv.py COM5 room.csv` with your own port. It needs `pip install pyserial`.

Libraries, from the Arduino Library Manager: DHT sensor library 1.4.7, Adafruit Unified Sensor 1.2.0.

## Using it

The columns are `time`, `uptime_s`, `temperature_c`, `humidity_pct`, `light_pct` and `gas_pct`. Light and gas are percentages of the sensor's range, useful for comparing one hour with another, not as lux or ppm.

## Settings

At the top of `RoomEnvironmentLogger.ino`:

| Setting | Default | What it does |
|---|---|---|
| `SAMPLES_PER_ROW` | 5 | Readings in one row, two seconds apart. |

## Tested

The sketch compiles for the **Raspberry Pi Pico** (rp2040:rp2040 6.5.0), and GitHub compiles it again on every push. The code was rewritten in December 2026 and has not run on a real board since. Check the wiring and try it without a load first.

## Good to know

- Give the MQ-135 a few minutes to warm up before you trust its column.
- The computer has to stay on. For a logger that stores its own data see [WeatherLogger](https://github.com/NodeNexus/WeatherLogger).

## Licence

[MIT](LICENSE)
