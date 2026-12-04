# P.E.T-MIni-

# P.E.T Mini

Embedded firmware and hardware validation suite for **P.E.T Mini**, built around the **Seeed Studio XIAO MG24 Sense** (`EFR32MG24B220F1536IM48`).

---

## Engineering Workflow & Architecture

This repository separates **hardware bring-up** from **production firmware** to isolate electrical/sensor validation from low-level driver development:

* **`testbench/` (Hardware Bring-Up & Sanity Checks):** Lightweight Arduino sketches used exclusively to verify pin continuity, logic levels, and sensor health before writing low-level drivers.
* **`firmware/` (Production Firmware):** Bare-metal / RTOS C/C++ implementation developed in **VS Code** using the **Silicon Labs Simplicity SDK**, featuring direct peripheral register control, interrupt-driven I/O, and OpenOCD/SWD hardware debugging.
* **`hardware/` (Schematics & Pinouts):** Wiring diagrams, pin mappings, and electrical specifications.

---

## Repository Structure

```text
PET-mini/
├── firmware/           # VS Code + Silicon Labs Simplicity SDK C/C++ source
├── hardware/           # Pinout tables, wiring diagrams, and schematics
├── testbench/          # Rapid hardware validation & continuity scripts
│   └── gpio_tester/    # Real-time digital input diagnostic (D0–D10)
└── README.md
