# P.E.T. Mini

Embedded firmware and hardware validation for **P.E.T. Mini (Pet Electronic Tech)**, a programmable virtual pet built around the **Seeed Studio XIAO MG24 Sense** (`EFR32MG24B220F1536IM48`).

## Development Status

- **Implemented:** Arduino GPIO tester for D0–D10, tested on hardware.
- **Planned:** Application firmware using the Silicon Labs SDK, developed in VS Code.

## Engineering Workflow

Hardware validation starts with small Arduino test programs. These provide a working reference before reproducing the behavior using the Silicon Labs SDK.

- **`testbench/` — Hardware Validation:** Arduino sketches for checking hardware behavior. The current GPIO tester checks digital input response through the soldered headers.
- **`firmware/` — Application Firmware (Planned):** C/C++ firmware using the Silicon Labs SDK. Development will explore peripheral configuration, interrupt-driven I/O, power management, and SWD debugging.
- **`hardware/` — Hardware Documentation:** Pin mappings, wiring diagrams, and schematics as development progresses.

## Repository Structure

```text
PET-mini/
├── firmware/           # Planned Silicon Labs SDK application firmware
├── hardware/           # Hardware documentation
├── testbench/          # Hardware validation programs
│   └── gpio_tester/
│       └── gpio_tester.ino
└── README.md
```

## GPIO Input Tester

The tester configures **D0–D10 as digital inputs with internal pull-ups**. It reports changes over serial rather than continuously printing every reading.

### Usage

1. Open `testbench/gpio_tester/gpio_tester.ino` in Arduino IDE.
2. Select the appropriate XIAO MG24 Sense board and COM port.
3. Upload the sketch and open Serial Monitor at **9600 baud**.
4. Connect a jumper between **GND and one D pin at a time** on the same board.
5. Disconnect the jumper to observe the input return HIGH.

### Example Output

```text
=========XIAO's GPIO Tester is Ready to Run==========
D0: 0
D0: 1
```

- **0 / LOW:** Pin connected to GND.
- **1 / HIGH:** Jumper disconnected; internal pull-up holds the input HIGH.

**Use only 3.3 V logic on the GPIOs. Do not connect a GPIO to 5 V or short a supply pin to GND.**

### Test Scope

This test checks digital input response on D0–D10. It does not verify output drive, analog performance, peripheral functions, or every possible soldering fault.
