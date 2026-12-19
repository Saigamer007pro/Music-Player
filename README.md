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

## How it works

1. The phone sends the music to the ESP32 over Bluetooth.
2. The ESP32 passes the sound to a small amplifier, which drives the speaker.
3. The phone also sends the song name, the artist, the length and how far in the song is. That's what the screen shows.
4. The knob and buttons send commands back to the phone, like pause and next song.

The screen is drawn at 160 × 120 and then doubled to 320 × 240, which gives it the chunky pixel look. The record turns at 33 rpm, like a real one. The song's name picks one of 6 colour sets and 4 label patterns, so a song always looks the same when it comes back on.

It uses a classic ESP32 because the newer S3 and C3 boards can't receive music over Bluetooth.

## Controls

| Control | What it does |
|---|---|
| Turn the knob | Volume |
| Press the knob | Play or pause |
| Left button | Previous song |
| Right button | Next song |

The screen dims if nothing plays for 5 minutes. Use any control or play a song to wake it up.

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

| Part | Pin | ESP32 |
|---|---|---|
| Screen | VCC / GND | 3V3 / GND |
| | CS | GPIO 5 |
| | RESET | GPIO 33 |
| | DC | GPIO 27 |
| | SDI (MOSI) | GPIO 23 |
| | SCK | GPIO 18 |
| | LED | GPIO 32 |
| Amplifier | VIN / GND | 5V (VIN) / GND |
| | BCLK | GPIO 26 |
| | LRC | GPIO 25 |
| | DIN | GPIO 22 |
| Knob | + / GND | 3V3 / GND |
| | CLK | GPIO 16 |
| | DT | GPIO 17 |
| | SW | GPIO 21 |
| Previous button | one wire each | GPIO 19 and GND |
| Next button | one wire each | GPIO 4 and GND |

The speaker connects to the + and - on the amplifier. The ESP32 doesn't have enough GND and 3V3 pins for every part, so they share them through the mini breadboard. To use different pins, change them in `src/config.h`.

## Case

![Inside the case](docs/images/render-inside.png)

The case looks like a small radio and is 150 × 92 × 42 mm. It prints in two parts:

| File | What it has |
|---|---|
| `hardware/stl/case_front.stl` | Screen window, speaker grille, holes for the knob and buttons, USB opening on the side |
| `hardware/stl/case_back.stl` | Clips for the ESP32, air slots, four screw holes |

Check the size of your screen and speaker first, since sellers vary a bit. The sizes are at the top of `hardware/case.py`. I haven't test-printed it yet.

### Putting it together

1. Solder the pins onto the amplifier and the wires onto the speaker.
2. Screw the screen to its four pegs with M3 × 6 mm screws. Longer ones can poke through the front.
3. Glue the speaker into its ring, and fix the knob and buttons with their nuts.
4. Clip the ESP32 into the back with the USB port facing the opening, and stick the amplifier next to it.
5. Wire it up and test it before closing the case with the last four screws.

## 3D model

The full model with all the electronics is `hardware/step/music_player_assembly.step`. The design itself is [`hardware/case.py`](hardware/case.py), made with CadQuery, and the electronics are simplified models at typical sizes.

## How to set it up

1. Install VS Code with the PlatformIO extension, open this folder and upload it to the ESP32.
2. On your phone, connect to the Bluetooth device called "Music Player".
3. Play something.

## If something goes wrong

| Problem | Try this |
|---|---|
| The phone can't find it | Make sure the board is a classic ESP32, not an S3 or C3 |
| The screen is blank | Check the CS, DC, RESET and LED wires |
| The picture is upside down | Set `TFT_ROTATION` to 3 in `src/config.h` |
| No sound | Check the BCLK, LRC and DIN wires, and the volume on your phone |
| One click of the knob jumps two steps | Set `ENC_STEPS_PER_CLICK` to 2 in `src/config.h` |
| The song name shows "?" | The font only has English letters, so other alphabets don't work yet |

## What's in this repo

| Folder | What's inside |
|---|---|
| `src/` | The code for the ESP32 |
| `simulator/` | The browser version |
| `hardware/` | The case design, the files to print and the full 3D model |
| `docs/images/` | Pictures and the wiring diagram |
| `tools/` | Small scripts that make the pixel font and the wiring diagram |

## What's next

It compiles, but it hasn't been tested on real hardware yet.

- Build it and test it with a phone
- Add a stand
- Turn the knob to switch songs, like in my first sketch
- Show a picture of the artist

## Credits

- Bluetooth audio: [ESP32-A2DP](https://github.com/pschatzmann/ESP32-A2DP)
- Graphics: [LovyanGFX](https://github.com/lovyan03/LovyanGFX)
