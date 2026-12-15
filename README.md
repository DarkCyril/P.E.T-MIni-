# P.E.T. Mini

Embedded firmware and hardware validation for **P.E.T. Mini (Pet Electronic Tech)**, a programmable virtual pet built around the **Seeed Studio XIAO MG24 Sense** (`EFR32MG24B220F1536IM48`).

## Development Status

- **Implemented:** Arduino GPIO tester for D0–D10, tested on hardware.
- **Display validated:** A 1.3-inch, 240 × 240 ST7789 SPI display tested using Arduino and Adafruit graphics libraries.
- **Planned:** Application firmware using the Silicon Labs SDK, developed in VS Code.

## Engineering Workflow

Hardware validation starts with small Arduino test programs. These provide a working reference before reproducing the behavior using the Silicon Labs SDK.

Development also includes studying library source code and the display controller datasheet to understand SPI communication, initialization commands, pixel addressing, and color formats.

## Repository Organization

| Path | Purpose | Status |
| --- | --- | --- |
| `Testbench/` | Arduino programs for hardware validation | Current |
| `firmware/` | C/C++ application firmware using the Silicon Labs SDK | Planned |
| `hardware/` | Pin mappings, wiring diagrams, and schematics | Planned |
| `README.md` | Project overview, test instructions, and wiring | Current |

Planned firmware development will explore peripheral configuration, interrupt-driven I/O, power management, and SWD debugging.

## GPIO Input Tester

The tester configures **D0–D10 as digital inputs with internal pull-ups**. It reports changes over serial rather than continuously printing every reading.

### Usage

1. Open the GPIO tester sketch in `Testbench/` using Arduino IDE.
2. Select the appropriate XIAO MG24 Sense board and COM port.
3. Upload the sketch and open Serial Monitor at **9600 baud**.
4. Connect a jumper between **GND and one D pin at a time** on the same board.
5. Disconnect the jumper to observe the input return HIGH.

A pin connected to GND should read **LOW (0)**. With the jumper disconnected, its internal pull-up should return the reading to **HIGH (1)**.

**Run the GPIO tester with the display disconnected.** D2, D3, D8, and D10 are shared with the display wiring below.

### Example Output

```text
=========XIAO's GPIO Tester is Ready to Run==========
D0: 0
D0: 1
```

## ST7789 Display

The display is a **1.3-inch, 240 × 240 IPS TFT module** with an **ST7789 controller** and a **7-pin SPI interface**. The board is marked `JMD-PS130-V2.0`.

Initial Arduino tests displayed solid colors, text, and graphics. These tests provide a reference for learning how the controller receives commands and pixel data.

### Wiring

| Display pin | Function | XIAO MG24 Sense | Wire color |
| --- | --- | --- | --- |
| GND | Common ground | GND | Black |
| VCC | Display power | 3V3 | Red |
| SCL | SPI clock (SCK) | D8 | Yellow |
| SDA | SPI data to the display (MOSI) | D10 | Green |
| RES | Display reset | D2 | Orange |
| DC | Command/data selection | D3 | Blue |
| BLK | Backlight | 3V3 | White |

### Wiring Notes

- Use **3.3 V power and logic** for this setup.
- Both VCC and BLK connect to the XIAO's **3V3** supply. This keeps the backlight on while powered.
- **BLK means backlight**, not ground.
- On this display, **SCL and SDA carry SPI signals**.
- This module has no exposed CS or MISO pin; neither is wired.
- Signal wire colors are project conventions, not a universal standard.
- Follow the labels printed on the display board. Disconnect USB and any battery before changing connections.

### Libraries Used for Initial Validation

Install these through Arduino Library Manager, including their required dependencies:

- **Adafruit GFX Library**
- **Adafruit ST7735 and ST7789 Library**

## Datasheets and References

- [ST7789V Controller Datasheet — PDF](https://dl.espressif.com/dl/schematics/ST7789V_SPEC_V1.0.pdf)
- [Seeed Studio XIAO MG24 / MG24 Sense Documentation](https://wiki.seeedstudio.com/xiao_mg24_getting_started/)
- [Adafruit ST7735 and ST7789 Library Source](https://github.com/adafruit/Adafruit-ST7735-Library)
- [API Documentation](https://docs.silabs.com/gecko-platform/latest/platform-emlib-efr32xg24/)
- [EFR32xG24 Wireless SoC Reference Manual](https://www.silabs.com/documents/public/reference-manuals/efr32xg24-rm.pdf)

The module is marked **ST7789**; its exact controller suffix has not been confirmed. The ST7789V datasheet is used as a reference for commands, timing, and pixel formats.

### Useful Datasheet Sections

Page numbers refer to the printed pages in Version 1.0.

| Topic | Section | Page |
| --- | --- | --- |
| Serial interface and pin descriptions | 8.4 | 53 |
| Four-line serial protocol | 8.4.5 | 58 |
| RGB565 pixel data over the four-line serial interface | 8.8.42 | 103 |
| Display data RAM | 8.11 | 119 |
| Address control | 8.12 | 121 |
