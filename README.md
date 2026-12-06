# rp2350-fastled-adalight

Lightweight USB-CDC Adalight WS2812B / NeoPixel receiver for **Raspberry Pi Pico 2 / Pico 2 W (RP2350)**, built for **LEDSpicer** and arcade button lighting.

## Convenient Pre-Built Images (`GPIO 2`, `115200` baud)
The firmware itself is minimal—anyone can edit the two `#define` lines and compile it themselves—so these **convenient pre-built `.uf2` images** are provided purely to save you from installing an Arduino/FastLED toolchain.
Each `.uf2` runs a power-on R/G/B/W sweep across its configured LED count and settles on a distinct idle color until serial Adalight frames arrive:

| Binary (`releases/`) | LEDs | Idle Color | Typical Control Panel |
| :--- | :---: | :---: | :--- |
| `rp2350-adalight-gpio2-8led-green.uf2` | `8` | Green | 1-Player single-LED (`6` buttons + Start + Coin) |
| `rp2350-adalight-gpio2-16led-purple.uf2` | `16` | Purple | 1-Player dual-LED (`8x2`) or 2-Player single-LED (`16x1`) |
| `rp2350-adalight-gpio2-32led-blue.uf2` | `32` | Blue | 2-Player dual-LED (`16x2` — canonical **pieboxOS** layout) |
| `rp2350-adalight-gpio2-32led-red.uf2` | `32` | Red | 2-Player dual-LED (`16x2` — red idle alternate) |
| `rp2350-adalight-gpio2-64led-amber.uf2` | `64` | Amber | 4-Player deck or cabinet accent strip (up to `64` LEDs) |
| `universal_flash_nuke.uf2` | — | — | Optional Raspberry Pi flash-erase utility |

## Flashing & Wiring
1. Hold **BOOTSEL** (or short **TP6** to **GND**) while plugging the Pico 2 / 2 W into USB, then copy your chosen `.uf2` onto the `RP2350` drive.
2. Wire **GPIO 2** through a **3.3V-to-5V logic level shifter** (e.g., `74AHCT125` or `SN74HCT245N`) to the `DIN` pin of your `5V` WS2812B LED chain, with a common `GND`.
3. Send standard `115200`-baud Adalight frames (`'A' 'd' 'a' <hi> <lo> <hi ^ lo ^ 0x55>` followed by `RGB` bytes).

## Building From Source (`arduino-cli` or Arduino IDE)
- Open `fastled_adalight/fastled_adalight.ino` in the Arduino IDE (with the **Earle Philhower `rp2040` core** and **FastLED** installed) and adjust `PIEBOX_NUM_LEDS`, `PIEBOX_DATA_PIN`, or `PIEBOX_IDLE_COLOR`.
- Or rebuild all 5 pre-built `.uf2` images and `releases/SHA256SUMS.txt` at once via `./scripts/build-all.sh`.

## Credits & Related Projects
- **Author:** Created by **TAG71** for the **pieboxOS** arcade cabinet project.
- **FastLED ([FastLED/FastLED](https://github.com/FastLED/FastLED)):** Powers the WS2812B signal timing.
- **HyperSerialPico ([awawa-dev/HyperSerialPico](https://github.com/awawa-dev/HyperSerialPico)) & HyperHDR ([awawa-dev/HyperHDR](https://github.com/awawa-dev/HyperHDR)):** If you need multi-megabaud (`2Mb+`) speeds, multi-segment PIO parallel strips, or TV ambient lighting, check out `awawa-dev/HyperSerialPico` instead.
- **Flash Nuke ([raspberrypi/pico-examples](https://github.com/raspberrypi/pico-examples)):** `universal_flash_nuke.uf2` is Raspberry Pi's official BSD-3-Clause flash-erase utility.
