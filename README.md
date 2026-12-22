# P.E.T. Mini

Embedded firmware and hardware development for **P.E.T. Mini (Pet Electronic Tech)**, a programmable virtual pet built around the **Seeed Studio XIAO MG24 Sense** (`EFR32MG24B220F1536IM48`).

Development currently focuses on validating individual hardware components and building the firmware foundations for timing, user input, display control, and power management.

## Development Status

| Component | Progress |
| --- | --- |
| GPIO input validation | Arduino GPIO tester for D0–D10 implemented and tested on hardware |
| Display validation | ST7789 SPI display tested using Arduino and Adafruit graphics libraries |
| SDK GPIO output | External LED controlled through direct GPIO register access |
| SDK timer configuration | TIMER0 configured using Silicon Labs EMLIB and tested on hardware |
| Overflow handling | Timer overflow flags polled, checked with bit masking, and cleared after handling |
| Timing calculations | Prescaler, counter tick duration, TOP, and LED cycle calculations documented |
| Integrated virtual pet firmware | Planned |

Further development will explore button handling, display communication through the Silicon Labs SDK, application state machines, interrupt-driven I/O, power management, and SWD debugging. VS Code remains a planned environment for continued SDK development.

## Engineering Workflow

Hardware validation starts with small Arduino test programs. These provide a working reference before reproducing behavior using the Silicon Labs SDK.

The timer and GPIO exercises combine vendor peripheral APIs with direct register access. Development includes reading SDK headers and implementation files to understand peripheral pointers, configuration structures, register layouts, and event flags.

Display development also includes studying library source code and the controller datasheet to understand SPI communication, initialization commands, pixel addressing, and color formats.

Individual tests establish working components before they are integrated into P.E.T. Mini.

## Repository Organization

| Path | Purpose | Status |
| --- | --- | --- |
| `Testbench/` | Arduino programs for hardware validation | Current |
| `Math/` | Timer calculations and supporting engineering notes | Current |
| `firmware/` | Planned location for integrated Silicon Labs SDK application firmware | Planned |
| `hardware/` | Pin mappings, wiring diagrams, and schematics | Planned |
| `README.md` | Project overview, test instructions, and wiring | Current |

## TIMER0 LED Blink

The SDK timer demo toggles an external LED connected to **PC0**, exposed as **D0** on the XIAO MG24 Sense.

Silicon Labs EMLIB handles timer configuration. The LED output is toggled through a `volatile uint32_t *` pointing to the Port C DOUT register.

### Configuration

| Parameter | Value |
| --- | --- |
| Timer | TIMER0 |
| Counting mode | Up-counting |
| Timer input clock used in calculations | 80 MHz |
| Prescaler | Divide by 16 |
| TOP | 2,499,999 |
| Event | Overflow (`TIMER_IF_OF`) |
| Event handling | Software polling |
| LED output | PC0 / D0 |
| Initial output state | LOW |

### Initialization

The application:

1. Enables the GPIO and TIMER0 clocks.
2. Sets the timer configuration with counting disabled.
3. Applies the configuration using `TIMER_Init()`.
4. Sets TOP using `TIMER_TopSet()`.
5. Configures PC0 as a push-pull output and prepares the pin mask.
6. Starts TIMER0 after setup is complete.

Configuration fields are assigned before initialization so the intended values are applied to the hardware.

### Overflow Handling

```c
if (TIMER_IntGet(TIMER0) & TIMER_IF_OF) {
    *PORTC_DOUT ^= mask;
    TIMER_IntClear(TIMER0, TIMER_IF_OF);
}
```

The overflow flag records that the counter wrapped around. Bitwise AND checks that specific flag even if other event flags are also set.

After toggling the LED, the application clears the overflow flag. Clearing the flag does not reset the counter or change TOP.

This implementation polls the event flags; it does not use a timer interrupt handler.

### Timing

For an up-counter, the number of ticks per overflow is `TOP + 1` because counting includes zero.

```text
Counter tick frequency = timer input clock / prescaler
                       = 80,000,000 / 16
                       = 5,000,000 Hz

Time per tick = 1 / 5,000,000
              = 0.2 microseconds

Overflow interval = prescaler × (TOP + 1) / timer input clock
                  = 16 × (2,499,999 + 1) / 80,000,000
                  = 0.5 seconds
```

One overflow causes one LED toggle:

- **On:** 0.5 seconds
- **Off:** 0.5 seconds
- **Complete on/off cycle:** 1 second
- **Blink frequency:** 1 Hz

With the same TOP and a divide-by-1024 prescaler, the calculated interval becomes **32 seconds per toggle**, or **64 seconds per complete cycle**.

The application reads the configured timer clock using:

```c
viewer_freq = CMU_ClockFreqGet(cmuClock_TIMER0);
```

The calculations assume this reports `80000000` Hz. The application enables the peripheral clocks but relies on the surrounding project's clock configuration.

### LED Wiring

For an external LED that turns on when the output is HIGH:

| Connection | Destination |
| --- | --- |
| D0 / PC0 | Series current-limiting resistor |
| Other end of resistor | LED anode (+) |
| LED cathode (-) | Board GND |

Use a resistor appropriate for the LED and the GPIO's current limits. This demo uses an external LED rather than the onboard user LED.

### Validation

The timer demo was tested on hardware, with the expected half-second toggles observed. Exact timing has not been verified using an oscilloscope or logic analyzer.

The hardware timer runs independently, while the software toggle occurs when the application loop handles overflow. Polling introduces loop-dependent latency, and a single pending flag does not count multiple overflows.

The GPIO register offset is specific to the target device. The DOUT XOR operation assumes no other code modifies that register concurrently.

## GPIO Input Tester

The Arduino tester configures **D0–D10 as digital inputs with internal pull-ups**. It reports changes over serial rather than continuously printing every reading.

### Usage

1. Open the GPIO tester sketch in `Testbench/` using Arduino IDE.
2. Select the appropriate XIAO MG24 Sense board and COM port.
3. Upload the sketch and open Serial Monitor at **9600 baud**.
4. Connect a jumper between **GND and one D pin at a time** on the same board.
5. Disconnect the jumper to observe the input return HIGH.

A pin connected to GND should read **LOW (0)**. With the jumper disconnected, its internal pull-up should return the reading to **HIGH (1)**.

Run this test separately from the timer demo. Disconnect the external LED and display when testing the inputs. D0 is used by the LED demo, while D2, D3, D8, and D10 are used by the display wiring below.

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
- Follow the labels printed on the display board.
- Disconnect USB and any battery before changing connections.

### Libraries Used for Initial Validation

Install these through Arduino Library Manager, including their required dependencies:

- **Adafruit GFX Library**
- **Adafruit ST7735 and ST7789 Library**

## SDK Project Setup

The timer application uses:

- `em_cmu.h` for peripheral clocks and clock frequency queries
- `em_gpio.h` for GPIO mode configuration
- `em_timer.h` for timer configuration and event flags

The surrounding application framework calls `app_init()` during startup and `app_process_action()` repeatedly.

A reproducible SDK build requires the source files, the working project's `.slcp` file, its configuration directory, and any required startup, linker, and generated files. Exact IDE, SDK, compiler, and programming method details still need to be recorded.

## Datasheets and References

- [ST7789V Controller Datasheet — PDF](https://dl.espressif.com/dl/schematics/ST7789V_SPEC_V1.0.pdf)
- [Seeed Studio XIAO MG24 / MG24 Sense Documentation](https://wiki.seeedstudio.com/xiao_mg24_getting_started/)
- [Adafruit ST7735 and ST7789 Library Source](https://github.com/adafruit/Adafruit-ST7735-Library)
- [Silicon Labs EFR32xG24 EMLIB API Documentation](https://docs.silabs.com/gecko-platform/latest/platform-emlib-efr32xg24/)
- [Silicon Labs TIMER API Documentation](https://docs.silabs.com/gecko-platform/latest/platform-emlib-efr32xg24/timer)
- [EFR32xG24 Wireless SoC Reference Manual](https://www.silabs.com/documents/public/reference-manuals/efr32xg24-rm.pdf)
- [Adafruit GFX Graphics Library](https://cdn-learn.adafruit.com/downloads/pdf/adafruit-gfx-graphics-library.pdf)
- [Adafruit-ST7735-Library](https://github.com/adafruit/Adafruit-ST7735-Library/blob/master/Adafruit_ST7789.h)

The display module is marked **ST7789**; its exact controller suffix has not been confirmed. The ST7789V datasheet is used as a reference for commands, timing, and pixel formats.

### Useful Display Datasheet Sections

Page numbers refer to the printed pages in Version 1.0.

| Topic | Section | Page |
| --- | --- | --- |
| Serial interface and pin descriptions | 8.4 | 53 |
| Four-line serial protocol | 8.4.5 | 58 |
| RGB565 pixel data over the four-line serial interface | 8.8.42 | 103 |
| Display data RAM | 8.11 | 119 |
| Address control | 8.12 | 121 |

## Credits

Peripheral configuration uses Silicon Labs EMLIB. Initial display validation uses Adafruit graphics and display libraries.

Retain the original Silicon Labs and third-party license notices in the corresponding source files.
