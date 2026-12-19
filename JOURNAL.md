---
title: "Music Player"
author: "Saikrish"
description: "A small Bluetooth speaker with a pixel-art record player on its screen"
created_at: "2026-12-16"
---

# December 16: Brainstorming ideas

I wanted to build another desk gadget after Desk Buddy, so I sketched five ideas in an old 2025 planner:

- Music player: a record on the screen with a wheel on the side.
- Flight tracker: shows flights like EK1234, with a little antenna on top.
- Planner: a numbered list of things to do.
- Home control: a panel with one side for the living room and one for my room.
- Mini game: a tiny arcade machine.

I circled the music player. A song player was already one of the ideas in my notebook when I was planning Desk Buddy, so this time I went for it.

![Five ideas, with the music player circled](docs/images/journal/brainstorm.jpg)

**Total time spent: 2 hours**

# December 17: Planning the music player

I drew the music player a few times until I had a final version.

- First sketch: a record, the artist's name, a wheel to control the song and a speaker under the wheel.
- Second sketch: a much bigger vinyl, with a picture of the artist and the time next to it.
- The wheel: I drew it on its own and wrote "rotate wheel to switch songs".
- The stand: a leg at the back so it leans on the desk.
- Notes: connect to Spotify.

I wrote "touch?" and "timer?" with question marks because I wasn't sure about them. Neither one is in the final sketch.

The final sketch has the vinyl on the left, the artist picture and a sound wave in the middle, then the speaker, with the wheel and small buttons on the side and the stand at the back.

![Planning sketches, with the final one at the bottom](docs/images/journal/planning.jpg)

**Total time spent: 2 hours**

# December 19: Coding, 3D model and parts

## The code

I decided what it should do, and AI wrote the code and explained how it works.

### Making Spotify work

I wanted Spotify to play from the device's own speaker. Controlling Spotify directly needs Premium, so it works as a Bluetooth speaker instead. My phone plays Spotify to it, and the phone also sends the song name, the artist, the length and how far in the song is. This way it works with other music apps too.

### Hardware decisions

- Board: a classic ESP32 (WROOM-32). The newer S3 from Desk Buddy can't receive Bluetooth music.
- Sound: a MAX98357A amplifier and a 40 mm, 3 W speaker. The ESP32 sends it digital sound over three wires.
- Screen: 2.8 inch ILI9341, 320 x 240, without touch.
- Controls: a knob you can turn and press, and two push buttons.

| Part | ESP32 pins |
|---|---|
| Screen | 18, 23, 5, 27, 33, 32 |
| Amplifier | 26, 25, 22 |
| Knob | 16, 17, 21 |
| Buttons | 19, 4 |

### The record player screen

- Everything is drawn at 160 x 120 and then doubled, which makes the chunky pixels.
- The record spins at 33 rpm like a real one. When you pause, it slows down bit by bit instead of stopping dead.
- The tonearm starts at the edge and moves towards the middle as the song plays.
- The song's name picks one of 6 colour sets and 4 label patterns, so the same song always looks the same.
- The bars split the music into 8 parts, from bass to treble.
- Long song names scroll across the screen.

![The screen while a song plays](docs/images/screen-playing.png)

![Another song gets different colours](docs/images/screen-song2.png)

### The controls

- Turning the knob changes the volume, and pressing it plays or pauses.
- The two buttons go to the previous and next song.
- It remembers the volume, reconnects to the last phone by itself, and dims after 5 minutes without music.

![Changing the volume](docs/images/screen-volume.png)

### Problems

- Phones only send the song's position now and then, so the code counts the time in between. Otherwise the tonearm would jump.
- The Bluetooth library didn't compile at first. Version 1.8.9 needed something my ESP32 tools didn't have, and version 1.8.12 fixed it.
- The pixel font only has English letters, so song names in Arabic show as "?".

It compiles with no errors and uses 25% of the memory and 39% of the storage. There's also a simulator that runs in a browser and plays made-up tunes.

## The 3D model

AI made the 3D model in Python with a library called CadQuery. The case looks like a small radio. It's 150 x 92 x 42 mm with 2.4 mm walls, and it prints in two parts.

- Front: a window with sloped edges for the screen, a grille of small holes for the speaker, a 7.4 mm hole for the knob and two 12.2 mm holes for the buttons.
- Inside: four pegs to screw the screen onto and a ring that holds the speaker.
- Back: four clips for the ESP32, six air slots and four screws to close it.
- Side: an opening for the USB cable.

![The finished look](docs/images/render-front.png)

![All the parts pulled apart](docs/images/render-exploded.png)

### Problems

- The whole case came out mirrored. I could tell because the text on the screen was backwards in the render.
- The holder for the ESP32 hit its pins, so it became four small clips at the corners.
- 8 mm screws would have poked through the front, so they changed to 6 mm.

After that, a check found no parts overlapping.

![Inside the case](docs/images/render-inside.png)

## Choosing the parts

The parts are on AliExpress. A few things had to be exactly right:

- The ESP32 has to be the classic one, not the S3 or C3.
- The speaker has to be 40 mm, because the case is made for that size.
- The buttons have to be momentary, so they spring back.

What went wrong:

- The first screen and amplifier looked like free shipping, but the cart added AED 23.89 and AED 14.50. I switched the screen to one with free shipping, and there's an amplifier with free shipping to swap to as well.
- Most of the cheap prices were new-shopper deals, and the discount only works on one item.
- The ESP32 doesn't have enough GND pins for every part, so I added a mini breadboard to share them.
- The 6 mm screws were out of stock, so I still need to find those.

The cart was AED 125.69 (about $34) with shipping.

![The AliExpress cart](docs/images/journal/cart.jpg)

## What's left

- Order the parts, print the case and test it for real.
- It doesn't match my final sketch yet. The wheel changes the volume instead of the song, and there's no stand or artist picture.

**Total time spent: 1.5 hours**

AI helped me write this journal.
