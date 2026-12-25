# P.E.T. Mini

Embedded firmware and hardware development for **P.E.T. Mini (Pet Electronic Tech)**, a programmable virtual pet built around the **Seeed Studio XIAO MG24 Sense** (`EFR32MG24B220F1536IM48`).

Development currently focuses on validating individual hardware components and building the firmware foundations for timing, user input, display control, and power management.

## Development Status

| Component | Progress |

| --- | --- |

| GPIO input validation | Arduino GPIO tester for D0–D10 implemented and tested on hardware |

| Display validation | 240 × 240 ST7789 tested on hardware; cyan “Hello, World!” displayed using Adafruit libraries and hardware SPI |

| SDK GPIO output | External LED controlled through direct GPIO register access |

| SDK timer configuration | TIMER0 configured using Silicon Labs EMLIB and tested on hardware |

| Overflow handling | Timer overflow flags polled, checked with bit masking, and cleared after handling |

| Timing calculations | Prescaler, counter tick duration, TOP, and LED cycle calculations documented |

| ST7789 SDK driver | Hardware reset routine exercised on hardware; reset and recovery behavior captured with a logic analyzer; SPI transfers pending |

| Application FSM | Planned |

| FreeRTOS integration | Planned after the SPI/display driver and initial FSM are working |

| Integrated virtual pet firmware | Planned |

Further development will explore button handling, display communication through the Silicon Labs SDK, application state machines, interrupt-driven I/O, power management, and SWD debugging. SDK development is now carried out in VS Code with the Silicon Labs extension. Git is used locally to track changes and push updates to GitHub.

## Engineering Workflow

Hardware validation starts with small Arduino test programs. These provide a working reference before reproducing behavior using the Silicon Labs SDK.

The timer and GPIO exercises combine vendor peripheral APIs with direct register access. Development includes reading SDK headers and implementation files to understand peripheral pointers, configuration structures, register layouts, and event flags.

Display development also includes studying library source code and the controller datasheet to understand SPI communication, initialization commands, pixel addressing, and color formats.

Individual tests establish working components before they are integrated into P.E.T. Mini.

## Repository Organization

| Path | Purpose | Status |

| --- | --- | --- |

| [`Testbench/`](Testbench/) | Arduino and SDK programs for hardware validation | Current |

| [`Testbench/Display/`](Testbench/Display/) | Working Arduino ST7789 screen test | Current |

| [`PET_Mini/`](PET_Mini/) | Silicon Labs SDK project, source, and configuration | Current |

| [`Math/`](Math/) | Timer calculations and supporting engineering notes | Current |

| [`docs/images/`](docs/images/) | Logic analyzer screenshots supporting hardware validation | Current |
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

2. Sets TOP using `TIMER_TopSet()`.

3. Sets the prescaler to divide by 16 in the timer configuration.

4. Applies the configuration using `TIMER_Init()`. The default configuration starts the counter.

5. Calls `TIMER_Enable()` to enable TIMER0.

6. Configures PC0 as a push-pull output, initially LOW, and prepares the pin mask.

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

1. Open the GPIO tester sketch in [`Testbench/gpiotest/`](Testbench/gpiotest/) using Arduino IDE.

2. Select the appropriate XIAO MG24 Sense board and COM port.

3. Upload the sketch and open Serial Monitor at **115200 baud**.

4. Connect a jumper between **GND and one D pin at a time** on the same board.

5. Disconnect the jumper to observe the input return HIGH.

A pin connected to GND should read **LOW (0)**. With the jumper disconnected, its internal pull-up should return the reading to **HIGH (1)**.

Run this test separately from the timer demo. Disconnect the external LED and display when testing the inputs. D0 is used by the LED demo, while D0, D1, D8, and D10 are used by the display wiring below.

### Example Output

```text

=========XIAO's GPIO Tester is Ready to Run==========

D0: 0

D0: 1

```

## ST7789 Display

The display is a **1.3-inch, 240 × 240 IPS TFT module** with an **ST7789 controller** and a **7-pin SPI interface**. The board is marked `JMD-PS130-V2.0`.

Initial Arduino tests displayed solid colors, text, and graphics. The current Hello sketch fills the display black and prints cyan “Hello, World!” at the top-left corner using text size 4. Drawing is performed once in `setup()`; the display retains the image while `loop()` is empty.

These tests provide a working hardware reference before implementing the ST7789 command and pixel-transfer layer in the Silicon Labs SDK.

### SDK Driver Progress: Hardware Reset

A custom C driver is being developed in `PET_Mini/st7789.c`, with its public function declaration in `PET_Mini/st7789.h`. The current `st7789_reset(void)` routine implements a blocking hardware-reset sequence using Silicon Labs EMLIB.

1. Enable the TIMER1 peripheral clock.

2. Configure TIMER1 for one-shot operation, initially stopped.

3. Drive display RES LOW through PC1 / D1.

4. Clear the overflow flag, set the short-wait TOP, and start TIMER1.

5. Poll `TIMER_IF_OF`, then release RES HIGH.

6. Clear the previous overflow, set the counter to zero, apply the recovery TOP, and restart TIMER1.

7. Poll overflow again before returning.

| Setting | Current value | Intended timing at 80 MHz / divide-by-1 |

| --- | --- | --- |

| Reset pulse TOP | 1,000 | Approximately 12.5 microseconds |

| Recovery TOP | 9,600,000 | Approximately 120 milliseconds |

These are calculated timer intervals assuming an 80 MHz input clock and divide-by-1 prescaler. Hardware captures below show the observed GPIO behavior. The actual TIMER1 input frequency has not yet been independently confirmed. The polling loops block the caller and currently have no fault timeout. TIMER1 must be available exclusively during this routine.

The ST7789V reference specifies a minimum 10-microsecond reset LOW pulse. This implementation targets a longer pulse for margin and uses a conservative 120-millisecond wait after releasing reset, covering the documented restriction before a Sleep Out command. Sleep In and Sleep Out describe the display controller's state independently of the MCU's power mode.

The reset routine has been exercised on hardware and its GPIO sequence captured using PulseView. SPI command/data transfers, display initialization, address windows, and pixel writes remain to be implemented. The Arduino display test remains the working display reference.

### Logic Analyzer Validation

Captured the reset sequence using a HiLetgo 8-channel USB logic analyzer and PulseView, configured for **24 MHz sampling and 10 million samples** (approximately 417 ms of recording).

A separate test GPIO is driven LOW before the recovery wait and HIGH after it completes. This makes completion visible without changing the display reset signal.

| Observation | Capture result |
| --- | --- |
| Reset release | RST rises approximately 17 microseconds after capture start |
| Recovery completion | TEST_PIN rises near 120 milliseconds |
| Reset state during recovery | RST remains HIGH |

#### Reset pulse capture

![ST7789 reset signal at a microsecond time scale](docs/images/st7789-reset-pulse.png)

The intended short timer interval is approximately 12.5 microseconds at 80 MHz. The physical LOW pulse also includes software execution before the timer starts and after overflow is detected. The falling reset edge is not visible in this screenshot, so the approximately 17-microsecond offset from capture start is not an exact edge-to-edge pulse-width measurement. The contribution from software overhead has not been isolated.

#### Recovery capture

![ST7789 reset and recovery marker at a millisecond time scale](docs/images/st7789-reset-recovery.png)

TEST_PIN rises near 120 milliseconds while RST stays HIGH, consistent with the intended recovery sequence. For an exact recovery measurement, measure from the RST rising edge to the TEST_PIN rising edge using cursors. Screenshot readings are approximate and include marker-code overhead.

The short reset pulse and long recovery interval require different zoom levels. A 1-million-sample capture at 24 MHz covers only about 41.7 milliseconds; increasing to 10 million samples allows both events to be recorded in one acquisition.

### Wiring

| Display pin | Function | XIAO MG24 Sense | Wire color |

| --- | --- | --- | --- |

| GND | Common ground | GND | Black |

| VCC | Display power | 3V3 | Red |

| SCL | SPI clock (SCK) | D8 | Yellow |

| SDA | SPI data to the display (MOSI) | D10 | Green |

| RES | Display reset | D1 | Orange |

| DC | Command/data selection | D0 | Blue |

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

### Run the Arduino display test

1. Install the Silicon Labs board package in Arduino IDE and select the XIAO MG24 board option matching the hardware.

2. Install the Adafruit libraries listed above and their dependencies.

3. Open the `.ino` sketch under [`Testbench/Display/`](Testbench/Display/). Its containing folder should have the same name as the sketch.

4. Connect the display using the wiring table and select the board's serial port.

5. Compile and upload. The expected output is cyan “Hello, World!” on a black background.

Exact tested board-package and Adafruit library versions still need to be recorded.

### Working SPI configuration

The working sketch uses the three-argument hardware SPI constructor:

```cpp

Adafruit_ST7789 display(TFT_CS, TFT_DC, TFT_RST);

```

`TFT_CS` is `-1` because this module has no exposed chip-select pin. DC is D0 and reset is D1. Clock and MOSI use the board's default hardware SPI pins, wired to D8 and D10 respectively.

The screen is initialized with:

```cpp

display.init(240, 240, SPI_MODE3);

```

The display library configures communication internally. The sketch does not need a separate `SPI.begin()` call for this default hardware SPI setup.

### Software SPI observation

Changing only the constructor to the five-argument software SPI form compiled successfully but left the screen black in the tested setup:

```cpp

Adafruit_ST7789 display(TFT_CS, TFT_DC, TFT_SDA, TFT_SCL, TFT_RST);

```

The wiring and initialization call were unchanged. The cause has not been established. This observation does not establish that software SPI is generally unsupported on the MG24. Hardware SPI remains the working reference for this test.

## SDK Project Setup

The SDK project is in [`PET_Mini/`](PET_Mini/), including `app.c`, `app.h`, `main.c`, the ST7789 driver (`st7789.c` and `st7789.h`), `PET_Mini.slcp`, `PET_Mini.pintool`, and `config/`. Open the project through the Silicon Labs tools in VS Code and use an SDK/toolchain compatible with the project configuration.

The application framework calls `app_init()` during startup and `app_process_action()` repeatedly.

The TIMER0 LED demo is kept separately in [`Testbench/TIMER0_LED/test.c`](Testbench/TIMER0_LED/test.c). To run it, temporarily replace the contents of `PET_Mini/app.c` with `test.c`, then build and flash. Restore `app.c` afterward.

The demo and display driver use:

- `em_cmu.h` for peripheral clocks and clock frequency queries

- `em_gpio.h` for GPIO mode configuration

- `em_timer.h` for timer configuration and event flags

A reproducible SDK build requires the source, project configuration, matching SDK/toolchain, and the required generated startup and linker support. Some generated files, such as `cmake_gcc/PET_Mini.cmake`, contain absolute paths from the development computer, so cloning alone is not yet a verified build procedure for another computer. Regeneration or path adjustment may be needed.

Exact tested tool versions, project-generation steps, and programming instructions still need to be documented and verified using a fresh clone.

## Next Development Steps

1. Refine the ST7789 timing measurements: confirm the TIMER1 clock and record cursor measurements between the reset edges and recovery marker.

2. Configure hardware SPI using Silicon Labs APIs, verify byte transmission, and extend the driver with command/data transfers, initialization, address windows, and RGB565 pixel writes.

3. Use an application FSM to organize pet behavior and input handling.

4. Introduce FreeRTOS once the initial driver and application behavior are working. The FSM can remain inside the task-based application.

5. Add sensors, filtering measurements, and power-management validation as the hardware is integrated.

Arduino remains a hardware-validation reference. The Silicon Labs SDK is the main firmware development environment. SPI peripheral support will use vendor APIs; a full graphics library is outside the initial driver scope.

## Git Workflow

Clone the repository once:

```bash

git clone https://github.com/DarkCyril/P.E.T-MIni-.git

cd P.E.T-MIni-

```

From a clean working tree on the local branch tracking `origin/main`, download updates with:

```bash

git pull --ff-only

```

For local development, save your changes and stage only the intended files. For example, when updating the display test:

```bash

git status

git add -A -- Testbench/Display

git diff --cached

git commit -m "Update ST7789 display test"

git push

```

Run these commands from the repository root. In the current development workspace, that root is `v6_workspace`. A fresh clone uses the folder created by `git clone`. Use `pwd` to check the terminal's current directory and `git status` to check the active branch and pending changes. Git transfers files and history; it does not install the board package, SDK, toolchain, or Arduino libraries.

## Datasheets and References

- [ST7789V Controller Datasheet — PDF](https://dl.espressif.com/dl/schematics/ST7789V_SPEC_V1.0.pdf)

- [Seeed Studio XIAO MG24 / MG24 Sense Documentation](https://wiki.seeedstudio.com/xiao_mg24_getting_started/)

- [Silicon Labs EFR32xG24 EMLIB API Documentation](https://docs.silabs.com/gecko-platform/latest/platform-emlib-efr32xg24/)

- [Silicon Labs TIMER API Documentation](https://docs.silabs.com/gecko-platform/latest/platform-emlib-efr32xg24/timer)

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