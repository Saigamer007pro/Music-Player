# Music Player

A little Bluetooth speaker with a pixel-art record player on its screen.

![Music Player render](docs/images/render-front.png)

![Exploded view](docs/images/render-exploded.png)

| Playing | Another song | Volume |
|---|---|---|
| ![playing](docs/images/screen-playing.png) | ![another song](docs/images/screen-song2.png) | ![volume](docs/images/screen-volume.png) |
| **Long titles scroll** | **Paused** | **Waiting for a phone** |
| ![long title](docs/images/screen-long-title.png) | ![paused](docs/images/screen-paused.png) | ![pairing](docs/images/screen-pairing.png) |

*These screens are from the simulator and the songs are made up. Real photos coming once the parts arrive.*

## What it does

Your phone connects to it like any Bluetooth speaker, so it works with Spotify or any other music app. You don't need Spotify Premium.

- The record spins while music plays and slows down when you pause.
- The tonearm moves across the record as the song goes on.
- Every song gets its own colours and record label.
- The bars move with the music, from bass on the left to treble on the right.
- It shows the song name, the artist and the time.
- It remembers the volume and reconnects to your phone by itself.

## Controls

| Control | What it does |
|---|---|
| Turn the knob | Volume |
| Press the knob | Play or pause |
| Left button | Previous song |
| Right button | Next song |

## Try it without hardware

Open `simulator/index.html` in a browser. Click the knob to play, and scroll on it to change the volume.

## Bill of materials

Also in [BOM.csv](BOM.csv). Prices are from the AliExpress cart, except the screws, filament and shipping, which are estimates.

| # | Part | Qty | Unit price | Total | Link |
|---|------|-----|-----------|-------|------|
| 1 | ESP32 dev board, WROOM-32, 30 pins, USB-C | 1 | $4.79 | $4.79 | [AliExpress](https://ar.aliexpress.com/item/1005006863895185.html) |
| 2 | 2.8" ILI9341 screen, 320x240, SPI | 1 | $9.56 | $9.56 | [AliExpress](https://ar.aliexpress.com/item/1005004557916570.html) |
| 3 | MAX98357A amplifier | 1 | $1.47 | $1.47 | [AliExpress](https://ar.aliexpress.com/item/1005007003802663.html) |
| 4 | Speaker, 40 mm, 4 ohm, 3 W | 1 | $3.54 | $3.54 | [AliExpress](https://ar.aliexpress.com/item/1005009979197194.html) |
| 5 | Rotary encoder KY-040 with knob | 1 | $2.37 | $2.37 | [AliExpress](https://ar.aliexpress.com/item/1005012374134834.html) |
| 6 | 12 mm push button with wires, white | 1 | $1.72 | $1.72 | [AliExpress](https://ar.aliexpress.com/item/1005009203401227.html) |
| 7 | 12 mm push button with wires, black | 1 | $1.74 | $1.74 | [AliExpress](https://ar.aliexpress.com/item/1005009203401227.html) |
| 8 | Female-to-female jumper wires, 20 cm (40 pcs) | 1 | $2.67 | $2.67 | [AliExpress](https://ar.aliexpress.com/item/1005009533903770.html) |
| 9 | Male-to-female jumper wires, 20 cm (40 pcs) | 1 | $1.99 | $1.99 | [AliExpress](https://ar.aliexpress.com/item/1005008997513936.html) |
| 10 | Mini breadboard, 170 points | 1 | $1.72 | $1.72 | [AliExpress](https://ar.aliexpress.com/item/1005008325506901.html) |
| 11 | M3 x 6 mm self-tapping screws | 1 | $1.13 | $1.13 | [AliExpress](https://ar.aliexpress.com/item/1005006918769111.html) |
| 12 | 3D-printed case | 1 | $3.00 | $3.00 | printed from `hardware/stl/` |
| 13 | Shipping (estimate) | 1 | $15.00 | $15.00 | |
| | **Total including shipping** | | | **$50.70** | |

You also need a USB-C cable, and a soldering iron for the amplifier pins, the speaker and the button wires.

## Wiring

![Wiring diagram](docs/images/wiring.svg)

The ESP32 doesn't have enough GND and 3V3 pins for every part, so they share them through the mini breadboard. The pins are set in `src/config.h`.

## Case

![Inside the case](docs/images/render-inside.png)

The case prints in two parts, a front and a back, from the files in `hardware/stl/`. Check the size of your screen and speaker first, since sellers vary a bit. I haven't test-printed it yet.

## 3D model

The full model with all the electronics is `hardware/step/music_player_assembly.step`. The design itself is [`hardware/case.py`](hardware/case.py), made with CadQuery, and the electronics are simplified models at typical sizes.

## How to set it up

1. Install VS Code with the PlatformIO extension, open this folder and upload it to the ESP32.
2. On your phone, connect to the Bluetooth device called "Music Player".
3. Play something.

It compiles, but it hasn't been tested on real hardware yet. Song names that aren't in English letters show up as "?".

## Credits

- Bluetooth audio: [ESP32-A2DP](https://github.com/pschatzmann/ESP32-A2DP)
- Graphics: [LovyanGFX](https://github.com/lovyan03/LovyanGFX)
