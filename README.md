# Music Player

A little Bluetooth speaker with a pixel-art record player on its screen.

![Music Player render](docs/images/render-front.png)

## What it does

Your phone connects to it like any Bluetooth speaker, so it works with Spotify or any other music app. The screen shows the song, the artist and a spinning record. The tonearm moves across the record as the song plays, and every song gets its own colours.

- Turn the knob for volume, press it to play or pause
- Two buttons for previous and next song

| Playing | Another song | Volume |
|---|---|---|
| ![playing](docs/images/screen-playing.png) | ![another song](docs/images/screen-song2.png) | ![volume](docs/images/screen-volume.png) |
| **Long titles scroll** | **Paused** | **Waiting for a phone** |
| ![long title](docs/images/screen-long-title.png) | ![paused](docs/images/screen-paused.png) | ![pairing](docs/images/screen-pairing.png) |

*The screens are from the simulator and the songs in them are made up. Real photos will go here once it's built. It hasn't been tested on real hardware yet.*

## Try it

Open `simulator/index.html` in a browser.

## Bill of materials

Also in [BOM.csv](BOM.csv).

| # | Part | Qty | Unit price | Total | Link |
|---|------|-----|-----------|-------|------|
| 1 | ESP32 dev board, WROOM-32, 30 pins, USB-C | 1 | $9.58 | $9.58 | [AliExpress](https://ar.aliexpress.com/item/1005006863895185.html) |
| 2 | 2.8in ILI9341 SPI screen 320x240 | 1 | $4.90 | $4.90 | [AliExpress](https://ar.aliexpress.com/item/1005006623369442.html) |
| 3 | MAX98357A I2S amplifier | 1 | $1.08 | $1.08 | [AliExpress](https://ar.aliexpress.com/item/1005007629020891.html) |
| 4 | Speaker 40 mm 4 ohm 3 W | 1 | $3.02 | $3.02 | [AliExpress](https://ar.aliexpress.com/item/1005009979197194.html) |
| 5 | Rotary encoder KY-040 with knob | 1 | $2.33 | $2.33 | [AliExpress](https://ar.aliexpress.com/item/1005012374134834.html) |
| 6 | 12 mm push button with wires | 2 | $1.67 | $3.34 | [AliExpress](https://ar.aliexpress.com/item/1005009203401227.html) |
| 7 | Female-to-female jumper wires 20 cm (40 pcs) | 1 | $2.68 | $2.68 | [AliExpress](https://ar.aliexpress.com/item/1005009533903770.html) |
| 8 | M3 x 6 mm self-tapping screws (50 pcs) | 1 | $1.13 | $1.13 | [AliExpress](https://ar.aliexpress.com/item/1005006918769111.html) |
| 9 | 3D-printed case | 1 | $3.00 | $3.00 | printed from `hardware/stl/` |
| 10 | Shipping | 1 | $0.00 | $0.00 | free on these listings |
| | **Total including shipping** | | | **$31.06** | |

You also need a USB-C cable, and a soldering iron for the amplifier pins and speaker wires.

## Wiring

![Wiring diagram](docs/images/wiring.svg)

## Case

![Exploded view](docs/images/render-exploded.png)

![Inside](docs/images/render-inside.png)

Two printed parts, a front and a back. The files to print are in `hardware/stl/`. The full model with all the electronics is `hardware/step/music_player_assembly.step`, and the source is `hardware/case.py`. Check the size of your screen and speaker before printing, since sellers vary a bit.

## Setup

1. Open this folder in VS Code with the PlatformIO extension and upload it to the ESP32.
2. On your phone, connect to the Bluetooth device called "Music Player".
3. Play something.

## Credits

- [ESP32-A2DP](https://github.com/pschatzmann/ESP32-A2DP) for Bluetooth audio
- [LovyanGFX](https://github.com/lovyan03/LovyanGFX) for the screen
