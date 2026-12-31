# Build your own wall-plug speaker

A small Wi-Fi speaker that hangs on its own wall charger. The case is 3D printed, the parts cost about $39 ($30 without the radar), and there is a spot inside for a radar that can tell where people are in the room.

I built three prototypes, and I'm giving away the print files, the parts list, the wiring and the music software.

![Exploded view of the speaker](images/exploded.png)

![The back, with only the prongs showing](images/back.png)

## What you get

| | Cost |
|---|---|
| Print files | Free |
| Parts list, wiring and this guide | Free |
| Music software, with its source code | Free |
| Radar software for the [Home.io](https://home-io.app) app | Not in this repository |

The speaker works without the radar, and it doesn't need the Home.io app. It shows up in the AirPlay list on an iPhone, iPad or Mac.

## Read this first

- **It hangs on a wall charger, and that charger is the only part that touches wall power.** The one I used has CE, FCC and PSE (Japan) marks printed on it. It has no UL or ETL mark, which is the one to look for in the US. If you find a UL or ETL listed charger the same size, use that. Don't open the charger or change it.
- **This is a hobby project.** The finished speaker has had no safety or radio testing. You build it and use it at your own risk.
- **Unplug it** before you open the case, and don't leave the first long test alone.
- **The software isn't made, approved or certified by Apple.** It is based on a community project that worked out how AirPlay behaves. An Apple update could break it.

## Parts

Prices are what I paid per speaker in December 2026, from multi-packs, before tax.

| Part | What to look for | Each |
|---|---|---|
| ESP32 board | ESP32-S3 **N16R8** (16 MB flash, 8 MB PSRAM), 44 pins, two USB-C sockets, pins already soldered. About 57 x 28 mm. I used the [Hosyond 3-pack](https://a.co/d/099MVOF8). | $6.66 |
| Amplifier and speaker | NS4168 I2S amplifier with a small boxed speaker (body about 29 x 32 mm). I used the [NULLLAB 2-pack](https://a.co/d/07Spc4kH), which comes with its own cables. | $9.50 |
| Radar (optional) | HLK-LD2450 with its black pins already on, 15 x 44 mm. I used this [4-pack](https://a.co/d/0hfzG4EN). | $8.25 |
| Charger | Flat USB-C charger, **3 x 1.75 x 0.6 inches**. The case is shaped for this one: [Costyle 50W slim flat charger, USB-A and USB-C, folding plug](https://a.co/d/0csHA1um). | $6.67 |
| Cord | [Short right-angle USB-C to USB-C cord, 4 inch, 2-pack](https://a.co/d/08G6t3dY). If you use a straight one, the plastic grip on each plug must be **21 mm (7/8 inch) or shorter**. | $5.00 |
| Wires | [Female-to-female jumper wires, 4 inch (10 cm), 40-pack](https://a.co/d/0iTE2toX) | $0.57 |
| Plastic | PLA or PETG. PETG stands up to heat better. | about $1 |
| Speaker cloth | [Speaker grill cloth, 67 x 20 inches](https://a.co/d/03cUPZbe). I used white. One speaker needs a piece about 5 x 4 inches, so this is enough for dozens. | about $1 |

You also need 1/4 inch double-sided tape, some thin foam tape (about 1/16 inch, only for the board-in-front version) and a soldering iron for one small joint (two with the radar).

## Print

The case comes in two versions. They look the same from the outside. I built mine with the board in the back. Pick one and print its three files. **Don't mix files from the two folders**, because the radar window is in a different place.

| | Board in the back | Board in the front |
|---|---|---|
| Files | [board-in-back](print-files/board-in-back) | [board-in-front](print-files/board-in-front) |
| Where the ESP32 sits | On the back cover, above the charger | In the shell, with everything else |

Each folder has:

1. `1-back-cover.stl`, which holds the charger. The back is closed, with one small opening for the prongs.
2. `2-shell.stl`, the case
3. `3-fabric-frame.stl`, which the cloth wraps around

I used PLA with 4 walls and 0.2 mm layers. The files are already turned the right way, and they fit a 150 mm bed. Let the back cover cool before you take it off, since the sheet behind the charger is only 0.6 mm thick.

**Print the back cover first.** Check that your charger drops into its frame and that the prongs line up with the opening. The frame was sized from pictures of the charger, so do this before you print the rest.

Two optional parts, a [tray](print-files/optional-fabric-jig/tray.stl) and a [press](print-files/optional-fabric-jig/press.stl), help you stretch the cloth evenly. They fit both versions. The press is also the pattern for cutting it.

![Fabric jig](images/fabric-jig.png)

## Wire it

Do this with the board unplugged.

**1. Solder the IN-OUT pads.** They are two small pads marked IN-OUT on the chip side of the board, next to pins 11 and 12. Join them with a small blob of solder. Without it the 5Vin pin gives no power and the amplifier stays silent.

**2. Connect the amplifier.**

| Amplifier | Wire | ESP32 |
|---|---|---|
| V | Red | 5Vin |
| G | Black | GND |
| BCL | Blue | 11 |
| DIN | Yellow | 12 |
| LRC | Green | 13 |

The speaker plugs into the white socket at the other end of the amplifier. Go by the letters printed on the amplifier, in case your wire colors differ.

**3. Connect the radar, if you have one.** The music software ignores it, so you can also leave it for later. Push jumper wires onto its black pins and go by the letters printed next to them.

| Radar | ESP32 |
|---|---|
| 5V | 5Vin (shared with the amplifier) |
| GND | GND |
| TX | 18 |
| RX | 17 |

The board has only one 5Vin pin, so the amplifier and the radar share it. Join the radar's 5V wire to the amplifier's red wire, solder the joint and cover it with heat-shrink or electrical tape.

Once the solder joint is made, power the board only through USB.

## Load the music software

You do this once, with a cable. Do it before you close the case.

1. Plug the board into a computer with the USB-C socket marked **COM**.
2. Open the [install page](https://skotch116.github.io/wall-plug-speaker/install/) in Chrome or Edge on that computer. Safari, Firefox and phones can't do this step.
3. Press **Install** and pick the board from the list.

If the board isn't in the list, hold **BOOT**, tap **RST**, then let go of **BOOT** and try again.

## Set it up

1. On your phone, join the Wi-Fi network **ESP32-AirPlay-Setup**.
2. A setup page opens. If it doesn't, go to `192.168.4.1`.
3. Name the speaker, pick your home Wi-Fi and type its password.
4. When it restarts, open a music app and pick the speaker from the AirPlay list.

The speaker also has its own web page, at its address on your network. Later updates go over Wi-Fi from there. Using the install page again resets the name and Wi-Fi.

**A little tuning:** I took 2 dB off at 2,500 Hz on the `/bq` page. It made the small speaker less harsh.

## Put it together

### Board in the back

![Inside the shell](images/inside-shell.png)

1. Lay the shell face down. Drop in the speaker and the amplifier.
2. If you have the radar, snap it in behind the tall window, black pins toward the logo.
3. Lay the back cover next to the shell, open like a book. Set the charger in it with its prongs through the opening.
4. Set the board in its place above the charger, pins facing you and USB sockets toward the wide empty side.

![Inside the back cover](images/inside-cover.png)

5. Plug the cord into the charger and into the board's socket marked **USB**, not COM.
6. Push the amplifier and radar wires onto the board while both halves are open.
7. Fold the case closed and press until it clicks. Two posts in the shell hold the board down. If it won't close, look for a trapped wire. Don't force it.

### Board in the front

![Inside the shell, board in the front](images/front-option-inside-shell.png)

1. Put in the speaker, the amplifier and the radar as above.
2. Put a piece of foam tape on each of the two flat pads by the logo. Press the board onto them with its pins facing you and its USB sockets toward the wide empty side.
3. Push the wires on, and plug the cord into the socket marked **USB**, not COM. It passes above the radar.
4. Plug the other end into the charger, set the charger in the back cover with its prongs through the opening, and press the case closed.

### Finish

1. Plug it in and play something before you put the cloth on.
2. Wrap the cloth around the frame, hold it with double-sided tape, and tape the frame to the front. Keep tape off the speaker hole and the radar window.

To open the case again, unplug it and lift the shell at the clips with a flat screwdriver.

The case is made for outlets that are mounted **sideways**, like the ones in my house. In an upright outlet the speaker hangs on its side. That's fine for music, but a radar would be pointing the wrong way.

## What doesn't work well

- It's a small speaker. It won't replace a real stereo.
- The charger sits inside the case with the electronics. Feel the case during the first hour, and unplug it if it gets hot.
- Weak Wi-Fi makes it stutter or drop out.
- When it plays together with a HomePod, how well they stay in time depends on the phone.

## The radar and Home.io

The radar tells the [Home.io](https://home-io.app) app where people are, and they show up as figures in a 3D model of your house. That needs different software on the speaker, which isn't part of this repository. There's no camera in it.

## Build the software yourself

```bash
git clone --recursive https://github.com/Skotch116/wall-plug-speaker
cd wall-plug-speaker/firmware
pio run -e esp32s3
pio run -e esp32s3 -t buildfs
```

## Licenses and credit

- **Music software** (`firmware/`): GPL-3.0-or-later, a changed version of [airplay-esp32](https://github.com/rbouteiller/airplay-esp32) by Rémi Bouteiller and contributors. They did the hard part. The changes are listed in [firmware/HIO-CHANGES.md](firmware/HIO-CHANGES.md).
- **airplay-esp32 itself credits** [Shairport Sync](https://github.com/mikebrady/shairport-sync) by Mike Brady and contributors, and [airplay2-receiver](https://github.com/openairplay/airplay2-receiver) by the openairplay project, whose work on AirPlay it learned from.
- **Other open-source parts inside**: ESP-IDF and the audio decoders by Espressif, libsodium, cJSON, Mbed TLS, FreeRTOS, lwIP, David Bryant's audio resampler and more. The [full list with every license](install/THIRD-PARTY-LICENSES.txt) covers the ready-to-install files, and [firmware/THIRD-PARTY-NOTICES.md](firmware/THIRD-PARTY-NOTICES.md) covers the source.
- **The install page** uses [ESP Web Tools](https://esphome.github.io/esp-web-tools/) by the ESPHome project.
- **Print files, pictures and this guide**: [CC BY-NC-SA 4.0](LICENSE-PRINT-FILES.md), so free for non-commercial use, with credit.
- AirPlay, HomePod, iPhone, iPad and Mac are trademarks of Apple Inc. This project has no connection to Apple.
