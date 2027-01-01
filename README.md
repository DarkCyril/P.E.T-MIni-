# P.E.T. Mini

Embedded firmware and hardware development for **P.E.T. Mini (Pet Electronic Tech)**, a programmable virtual pet built around the **Seeed Studio XIAO MG24 Sense** (`EFR32MG24B220F1536IM48`).

Development currently focuses on validating individual hardware components and building the firmware foundations for timing, user input, display control, and power management.

## Development Status

| Component | Progress |
| --- | --- |
| GPIO input validation | Arduino GPIO tester for D0–D10 implemented and tested on hardware |
| Arduino display validation | 240 × 240 ST7789 tested with Adafruit libraries and hardware SPI |
| SDK GPIO output | External LED controlled through direct GPIO register access |
| SDK timer configuration | TIMER0 configured using Silicon Labs EMLIB and tested on hardware |
| Overflow handling | Timer overflow flags polled, checked with bit masking, and cleared after handling |
| Timing calculations | Prescaler, counter tick duration, TOP, and LED cycle calculations documented |
| ST7789 hardware reset | Blocking TIMER1 reset routine implemented; reset and recovery behavior captured with a logic analyzer |
| SDK hardware SPI | EUSART1 configured for MSB-first transfers and routed to PA3/SCLK and PA5/MOSI |
| SPI data validation | MSB-first transfers captured at approximately 1 MHz (Mode 0 tests) |
| Command/data writes | `st7789_write_byte()` implemented; D/C timing bug fixed and checked on the logic analyzer |
| ST7789 initialization | `st7789_init()` implemented; display works on hardware in SPI Mode 3 |
| Pixel drawing | `draw_rect()` draws filled RGB565 rectangles on hardware |
| Application FSM | Planned |
| FreeRTOS integration | Planned after the display driver and initial FSM are working |
| Integrated virtual pet firmware | Planned |

The custom SDK driver now resets and initializes the display and draws filled rectangles. The Arduino test remains a reference for comparison.

SDK development is carried out in VS Code with the Silicon Labs extension. Git tracks local changes and updates pushed to GitHub.

## Engineering Workflow

Hardware validation starts with small Arduino test programs. These provide a working reference before reproducing behavior using the Silicon Labs SDK.

The timer and GPIO exercises combine vendor peripheral APIs with direct register access. Development includes reading SDK headers and implementation files to understand:

- Peripheral pointers and memory-mapped registers
- Configuration structures and structure pointers
- Individual control bits and encoded register fields
- Bit masks, shifts, and peripheral routing
- Event flags and software polling
- Clock configuration and timing calculations

Display development also includes studying library source code and the controller datasheet to understand initialization commands, pixel addressing, and color formats.

Logic analyzer captures are used to compare intended behavior with physical signals before integrating components into the application.

## Repository Organization

| Path | Purpose | Status |
| --- | --- | --- |
| [`Testbench/`](Testbench/) | Arduino and SDK programs for hardware validation | Current |
| [`Testbench/Display/`](Testbench/Display/) | Working Arduino ST7789 screen test | Current |
| [`PET_Mini/`](PET_Mini/) | Silicon Labs SDK project, source, and configuration | Current |
| [`Math/`](Math/) | Timer calculations and supporting engineering notes | Current |
| [`docs/images/`](docs/images/) | Logic analyzer screenshots supporting hardware validation | Current |
| `hardware/` | Pin mappings, wiring diagrams, and schematics | Planned |
| `README.md` | Project overview, validation results, and wiring | Current |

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
2. Sets TOP using `TIMER_TopSet()`.
3. Configures the divide-by-16 prescaler.
4. Applies the configuration using `TIMER_Init()`.
5. Enables TIMER0.
6. Configures PC0 as a push-pull output and prepares its bit mask.

### Direct GPIO Access

The register address selects Port C's DOUT register. A bit mask selects which pin to toggle:

```c
mask = 1u << ID_GPIO.pin;
```

For pin 0, the mask is `0b00000001`. For pin 5, it is `0b00100000`.

Each DOUT bit controls a separate pin. The mask does not change the selected port; this demo writes through the fixed `PORTC_DOUT` pointer.

### Overflow Handling

```c
if (TIMER_IntGet(TIMER0) & TIMER_IF_OF) {
    *PORTC_DOUT ^= mask;
    TIMER_IntClear(TIMER0, TIMER_IF_OF);
}
```

Bitwise AND checks the overflow flag even if other event flags are also set. XOR toggles the selected GPIO output bit.

Clearing the overflow flag does not reset the counter or change TOP.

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

The application queries the timer clock using:

```c
viewer_freq = CMU_ClockFreqGet(cmuClock_TIMER0);
```

These calculations assume a reported frequency of `80000000` Hz. The application enables the peripheral clocks but relies on the surrounding project's clock configuration.

### LED Wiring

| Connection | Destination |
| --- | --- |
| D0 / PC0 | Series current-limiting resistor |
| Other end of resistor | LED anode (+) |
| LED cathode (-) | Board GND |

Use a resistor appropriate for the LED and GPIO current limits. This demo uses an external LED rather than the onboard user LED.

### Validation

The timer demo was tested on hardware, with the expected half-second toggles observed. Exact TIMER0 toggle timing has not yet been verified with a logic analyzer or oscilloscope.

The hardware timer runs independently, while the software toggle occurs when the application loop handles overflow. Polling introduces loop-dependent latency, and a single pending flag does not count multiple overflows.

The GPIO register offset is specific to the target device. The DOUT XOR operation assumes no other code modifies that register concurrently.

## GPIO Input Tester

The Arduino tester configures **D0–D10 as digital inputs with internal pull-ups**. It reports changes over serial rather than continuously printing every reading.

### Usage

1. Open the GPIO tester sketch in [`Testbench/gpiotest/`](Testbench/gpiotest/) using Arduino IDE.
2. Select the appropriate XIAO MG24 Sense board and COM port.
3. Upload the sketch and open Serial Monitor at **115200 baud**.
4. Connect a jumper between **GND and one D pin at a time**.
5. Disconnect the jumper to observe the input return HIGH.

A grounded input should read **LOW (0)**. With the jumper disconnected, its internal pull-up should return the reading to **HIGH (1)**.

Run this test separately from the timer and display demos. Disconnect their wiring before testing shared GPIO pins.

### Example Output

```text
=========XIAO's GPIO Tester is Ready to Run==========
D0: 0
D0: 1
```

## ST7789 Display

The display is a **1.3-inch, 240 × 240 IPS TFT module** with an **ST7789 controller** and a **7-pin SPI interface**. The board is marked `JMD-PS130-V2.0`.

Initial Arduino tests displayed solid colors, text, and graphics. The Hello sketch fills the display black and prints cyan “Hello, World!” at the top-left corner using text size 4.

Drawing occurs once in `setup()`; the display retains the image while `loop()` is empty.

These tests provide a working hardware reference for the custom Silicon Labs SDK driver.

![Rectangles drawn by the SDK driver](docs/images/st7789-first-rectangles.jpg)

### SDK Driver: Initialization

`st7789_init()` runs these steps:

1. `GPIO_SetUp()` and `SPI_Setup()` configure the pins and EUSART1.
2. `st7789_reset()` performs the hardware reset.
3. Sends Sleep Out (`0x11`) and waits 120 ms.
4. Sets 16-bit color (`0x3A`, data `0x55`).
5. Turns the display on (`0x29`).

### SDK Driver: Drawing Rectangles

`draw_rect(x, y, x1, y1, color)` sets the column range (`0x2A`) and row range (`0x2B`), starts a memory write (`0x2C`), then sends each RGB565 pixel high byte first. Both corners are included, so `(0, 0)` to `(100, 100)` is 101 x 101 pixels.

Current limitations:

- `x1` must be at least `x`, and `y1` at least `y`.
- Coordinates are not checked against the screen size.
- The pixel count is 16-bit, so areas above 65,535 pixels overflow.
- The screen is not cleared during initialization.

### Error Found: SPI Mode

**Problem:** the SDK driver used SPI Mode 0, the Silicon Labs default. This module has no CS pin.

**Fix:** set Mode 3 (clock idles HIGH, data sampled on the rising edge) in `SPI_Setup()`. This matches the working Arduino sketch, which uses `SPI_MODE3`.

```c
mySPIconfig.clockMode = eusartClockMode3;
```

**Open question:** why this module fails in Mode 0 has not been confirmed. Mode 0 and Mode 3 have not been compared on the logic analyzer.

### SDK Driver: Hardware Reset

The custom driver is being developed in `PET_Mini/st7789.c`, with public declarations in `PET_Mini/st7789.h`.

The blocking `st7789_reset(void)` routine:

1. Enables the TIMER1 peripheral clock.
2. Configures TIMER1 for one-shot operation, initially stopped.
3. Drives display RES LOW through PC1 / D1.
4. Clears the overflow flag, applies the reset-pulse TOP, and starts TIMER1.
5. Polls overflow, then releases RES HIGH.
6. Clears the previous overflow, resets the counter, and starts the recovery interval.
7. Polls overflow before returning.

| Interval | Development target |
| --- | --- |
| Reset LOW pulse | Approximately 12.5 microseconds at 80 MHz / divide-by-1 |
| Initial recovery wait | Approximately 120 milliseconds |
| Recovery wait with added margin | Approximately 125 milliseconds |

The reset pulse uses a TOP of `1,000`. A TOP of `9,600,000` targets approximately 120 ms; `10,000,000` targets approximately 125 ms, assuming an 80 MHz timer clock with divide-by-1.

The actual TIMER1 input frequency has not yet been independently confirmed. The polling loops block the caller and currently have no fault timeout. TIMER1 must be available exclusively during this routine.

The ST7789V reference specifies a minimum 10-microsecond reset LOW pulse and documents recovery restrictions before Sleep Out. Sleep In and Sleep Out describe the display controller's state independently of the MCU's power mode.

### SDK Driver: Hardware SPI

EUSART1 is configured as an SPI master using Silicon Labs EMLIB.

| Parameter | Current test configuration |
| --- | --- |
| Peripheral | EUSART1 |
| Requested bit rate | 1,000,000 bits/s |
| Frame length | 8 bits |
| Clock mode | Mode 3: idle HIGH, sample on rising edge |
| Bit order | MSB first (`msbFirst = true`) |
| Clock output | PA3 / D8 |
| Data output | PA5 / D10 |
| Chip select | No exposed CS pin on the display module |
| MISO | Not wired |

The setup uses:

- `GPIO_PinModeSet()` to configure SCLK and MOSI as outputs.
- `EUSART_SpiInit()` to configure EUSART1.
- `SCLKROUTE` to select the clock pin.
- `TXROUTE` to select the data pin.
- `ROUTEEN` to enable both output connections.

```c
GPIO->EUSARTROUTE[EUSART_NUM(EUSART1)].SCLKROUTE =
    (gpioPortA << _GPIO_EUSART_SCLKROUTE_PORT_SHIFT)
    | (ST7789_SCL_PIN << _GPIO_EUSART_SCLKROUTE_PIN_SHIFT);

GPIO->EUSARTROUTE[EUSART_NUM(EUSART1)].TXROUTE =
    (gpioPortA << _GPIO_EUSART_TXROUTE_PORT_SHIFT)
    | (ST7789_SDA_PIN << _GPIO_EUSART_TXROUTE_PIN_SHIFT);

GPIO->EUSARTROUTE[EUSART_NUM(EUSART1)].ROUTEEN =
    GPIO_EUSART_ROUTEEN_TXPEN
    | GPIO_EUSART_ROUTEEN_SCLKPEN;
```

The routing assignments choose the physical destinations. `ROUTEEN` enables the selected signal connections.

### Register Interpretation

This implementation uses two different register patterns:

| Register | Interpretation |
| --- | --- |
| GPIO DOUT | Each bit independently controls a GPIO output |
| EUSART routing | Groups of bits encode a port number and pin number |
| EUSART ROUTEEN | Individual bits enable separate peripheral signal routes |

For example:

```c
1u << 5
```

selects GPIO output bit 5 in a DOUT mask.

By comparison:

```c
5u << _GPIO_EUSART_TXROUTE_PIN_SHIFT
```

places the number 5 into the routing register's pin-selection field.

The reference manual defines each register's interpretation, field width, and bit positions. SDK constants provide the corresponding shifts and masks.

### Error Found: D/C Timing

**Problem:** the D/C pin was not correctly timed with the byte being sent. The display reads D/C to decide whether a byte is a command or data, so a change during a transfer can cause a byte to be misread.

**Cause:** `EUSART_TxExt()` can return while the byte is still being shifted out. Code that continues immediately can change D/C for the next byte too early.

**Fix:** `st7789_transmit()` now clears the transmit-complete flag (`TXC`), sends the byte, and waits for `TXC` before returning:

```c
EUSART_IntClear(EUSART1, EUSART_IF_TXC);
EUSART_TxExt(EUSART1, val);

while (!(EUSART_IntGet(EUSART1) & EUSART_IF_TXC)) {
}
```

`st7789_write_byte(isData, val)` sets D/C first (LOW for command, HIGH for data) and then calls `st7789_transmit()`.

**Result:** logic analyzer captures (24 MHz sampling) of the same four bytes, sent MSB first at about 1 MHz:

| Byte | Intended | Before fix | After fix |
| --- | --- | --- | --- |
| `0xAB` | Data | Data | Data |
| `0x91` | Command | Command | Command |
| `0x33` | Data | **Command (wrong)** | Data |
| `0x11` | Command | Command | Command |

Before the fix, the D/C changes for the later bytes happened while earlier bytes were still waiting to be sent.

![D/C timing before the fix](docs/images/st7789-dc-timing-problem.png)

![D/C timing after the fix](docs/images/st7789-dc-timing-fixed.png)

The images are plotted from the raw captures: [before](docs/images/captures/st7789-dc-timing-problem.sr) and [after](docs/images/captures/st7789-dc-timing-fixed.sr). Open them in PulseView.

The wait loop blocks the caller and has no timeout.

### Initial SPI Logic Analyzer Results

These captures were taken in Mode 0, before MSB-first transmission was configured.

SPI output was captured using PulseView at **24 MHz sampling**.

| Observation | Result |
| --- | --- |
| Clock pulses per test frame | 8 |
| Approximate clock period | 1 microsecond |
| Approximate clock frequency | 1 MHz |
| Clock idle state | LOW |
| Test byte | `0x2A` |
| MOSI sampled at rising edges | `01010100` |
| Interpretation | `0x2A` transmitted LSB first |

The observed sequence matches the test byte with its least-significant bit transmitted first:

```text
0x2A in conventional binary:  00101010
Observed transmission order: 01010100
```

An earlier `0xAF` test produced `11110101`, also consistent with LSB-first transmission.

A later capture shows the first SPI activity near **124.55 ms from capture start**, consistent with the increased recovery-delay target. An exact reset-recovery measurement still requires cursors placed on the RST rising edge and first SPI clock edge.

These captures verify basic data and clock output only. The D/C timing captures above were also taken in Mode 0.

### Reset Logic Analyzer Validation

Reset behavior was captured using a HiLetgo 8-channel USB logic analyzer and PulseView, configured for **24 MHz sampling and 10 million samples**, providing approximately 417 ms of recording.

The initial reset test used a separate GPIO marker driven LOW before the recovery wait and HIGH after completion.

| Observation | Initial capture result |
| --- | --- |
| Reset release | RST rises approximately 17 microseconds after capture start |
| Recovery completion | TEST_PIN rises near 120 milliseconds |
| Reset state during recovery | RST remains HIGH |

#### Reset pulse capture

![ST7789 reset signal at a microsecond time scale](docs/images/st7789-reset-pulse.png)

The intended timer interval is approximately 12.5 microseconds at 80 MHz. The physical LOW pulse also includes software execution before the timer starts and after overflow is detected.

The falling reset edge is not visible in this screenshot, so the approximately 17-microsecond offset from capture start is not an exact pulse-width measurement.

#### Recovery capture

![ST7789 reset and recovery marker at a millisecond time scale](docs/images/st7789-reset-recovery.png)

TEST_PIN rises near 120 milliseconds while RST stays HIGH, consistent with the initial recovery sequence.

For an exact measurement, place cursors on the RST rising edge and TEST_PIN rising edge. Screenshot readings are approximate and include marker-code overhead.

The reset pulse and recovery interval require different zoom levels. At 24 MHz:

- **1 million samples:** approximately 41.7 ms
- **10 million samples:** approximately 417 ms

### Display Wiring

| Display pin | Function | XIAO MG24 Sense | Wire color |
| --- | --- | --- | --- |
| GND | Common ground | GND | Black |
| VCC | Display power | 3V3 | Red |
| SCL | SPI clock / SCK | D8 / PA3 | Yellow |
| SDA | SPI data / MOSI | D10 / PA5 | Green |
| RES | Display reset | D1 / PC1 | Orange |
| DC | Command/data selection | D0 / PC0 | Blue |
| BLK | Backlight | 3V3 | White |

### Wiring Notes

- Use **3.3 V power and logic** for this setup.
- The documented wiring connects both VCC and BLK to **3V3**, keeping the backlight on while powered.
- The SDK code also configures PC2 as a potential backlight-control output; GPIO backlight control and PWM remain to be integrated with the wiring.
- **BLK means backlight**, not ground.
- SCL and SDA are the display board's labels for **SPI clock and MOSI**.
- This module has no exposed CS or MISO pin; neither is wired.
- Wire colors are project conventions.
- Follow the labels printed on the display board.
- Disconnect power before changing connections.

### Libraries Used for Arduino Validation

Install through Arduino Library Manager, including dependencies:

- **Adafruit GFX Library**
- **Adafruit ST7735 and ST7789 Library**

### Run the Arduino Display Test

1. Install the Silicon Labs board package in Arduino IDE and select the matching XIAO MG24 board.
2. Install the Adafruit libraries.
3. Open the `.ino` sketch under [`Testbench/Display/`](Testbench/Display/).
4. Connect the display using the wiring table.
5. Select the serial port, compile, and upload.

Expected output: cyan “Hello, World!” on a black background.

Exact tested board-package and Adafruit library versions still need to be recorded.

### Working Arduino SPI Configuration

The working sketch uses the three-argument hardware SPI constructor:

```cpp
Adafruit_ST7789 display(TFT_CS, TFT_DC, TFT_RST);
```

`TFT_CS` is `-1` because this module has no exposed chip-select pin. DC is D0 and reset is D1. Clock and MOSI use the board's default hardware SPI pins, D8 and D10.

The display is initialized with:

```cpp
display.init(240, 240, SPI_MODE3);
```

The library configures communication internally. The sketch does not need a separate `SPI.begin()` call for this default hardware SPI setup.

### Software SPI Observation

Changing only the constructor to the five-argument software SPI form compiled successfully but left the screen black:

```cpp
Adafruit_ST7789 display(
    TFT_CS,
    TFT_DC,
    TFT_SDA,
    TFT_SCL,
    TFT_RST
);
```

The wiring and initialization call were unchanged. The cause has not been established, and this observation does not establish that software SPI is generally unsupported on the MG24.

Hardware SPI remains the working Arduino reference.

## SDK Project Setup

The SDK project is in [`PET_Mini/`](PET_Mini/), including:

- `app.c` and `app.h`
- `main.c`
- `st7789.c` and `st7789.h`
- `PET_Mini.slcp`
- `PET_Mini.pintool`
- `config/`

Open the project using the Silicon Labs tools in VS Code and an SDK/toolchain compatible with its configuration.

The application framework calls `app_init()` during startup and `app_process_action()` repeatedly.

The TIMER0 LED demo is kept separately in [`Testbench/TIMER0_LED/test.c`](Testbench/TIMER0_LED/test.c). To run it, temporarily replace `PET_Mini/app.c` with the demo, then build and flash. Restore the application afterward.

The demo and display driver use:

| Header | Purpose |
| --- | --- |
| `em_cmu.h` | Peripheral clocks and clock-frequency queries |
| `em_gpio.h` | GPIO configuration and output control |
| `em_timer.h` | Timer configuration and event flags |
| `em_eusart.h` | EUSART SPI configuration and transmission |

A reproducible build requires the source, project configuration, matching SDK/toolchain, and generated startup and linker support.

Some generated files contain absolute paths from the development computer. A fresh-clone build on another computer has not yet been verified; project regeneration or path adjustment may be necessary.

Exact tested tool versions, generation steps, and programming instructions remain to be documented.

## Next Development Steps

1. Handle reversed coordinates and large areas in `draw_rect()`.
2. Add bounds checks and a screen clear.
3. Design the pet sprites and animations.
4. Add button handling and an application FSM for pet behavior.
5. Introduce FreeRTOS after the initial driver and FSM are working.
6. Integrate sensors and validate power-management behavior.

Arduino remains a hardware-validation reference. The Silicon Labs SDK is the main firmware development environment.

SPI peripheral support uses vendor APIs. A full graphics library is outside the initial driver scope.

## Git Workflow

Clone the repository once:

```bash
git clone https://github.com/DarkCyril/P.E.T-MIni-.git
cd P.E.T-MIni-
```

For local development, save changes and stage only the intended files. For example:

```bash
git status
git add PET_Mini/st7789.c PET_Mini/st7789.h README.md
git diff --cached
git commit -m "Verify EUSART1 SPI output with logic analyzer"
git push
```

Stage any new screenshots explicitly when adding validation images:

```bash
git add docs/images/
git diff --cached
```

Run Git commands from the repository root. Review the staged diff before committing.

Git transfers files and history; it does not install the SDK, toolchain, board package, or Arduino libraries.

## Datasheets and References

- [ST7789V Controller Datasheet — PDF](https://dl.espressif.com/dl/schematics/ST7789V_SPEC_V1.0.pdf)
- [Seeed Studio XIAO MG24 / MG24 Sense Documentation](https://wiki.seeedstudio.com/xiao_mg24_getting_started/)
- [Silicon Labs EFR32xG24 EMLIB API Documentation](https://docs.silabs.com/gecko-platform/latest/platform-emlib-efr32xg24/)
- [EFR32xG24 Wireless SoC Reference Manual](https://www.silabs.com/documents/public/reference-manuals/efr32xg24-rm.pdf)
- [Adafruit GFX Graphics Library](https://cdn-learn.adafruit.com/downloads/pdf/adafruit-gfx-graphics-library.pdf)

The display module is marked **ST7789**; its exact controller suffix has not been confirmed. The ST7789V datasheet is used as a reference for commands, timing, and pixel formats.

### Useful Display Datasheet Sections

Page numbers refer to the printed pages in Version 1.0.

| Topic | Section | Page |
| --- | --- | --- |
| Reset timing and recovery notes | 7.4.5 | 46–47 |
| Serial interface and pin descriptions | 8.4 | 53 |
| Four-line serial protocol | 8.4.5 | 58 |
| RGB565 pixel data over the four-line serial interface | 8.8.42 | 103 |
| Display data RAM | 8.11 | 119 |
| Address control | 8.12 | 121 |

## Credits

Peripheral configuration uses Silicon Labs EMLIB. Initial display validation uses Adafruit graphics and display libraries.

Retain the original Silicon Labs and third-party license notices in the corresponding source files.