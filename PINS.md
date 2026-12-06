# ESP32 Ignition Multiplexer - Pinout Specification

This document defines the hardware pin assignments, signal directions, and pull-resistor requirements for the 6-cylinder ignition multiplexer board.

## Pinout Matrix Table

| Signal Name | ESP32 GPIO | Direction | Function / Description | Pull Configuration & Notes |
| :--- | :--- | :--- | :--- | :--- |
| **`TACH_PULSE`** | `GPIO 33` | Input | External crank/tach pulse signal | External voltage divider / Safe standard input[cite: 1] |
| **`HALL_1`** | `GPIO 36` | Input | Distributor Hall Phase 1 | Input-only. Requires external 10k pull-up[cite: 1] |
| **`HALL_2`** | `GPIO 39` | Input | Distributor Hall Phase 2 | Input-only. Requires external 10k pull-up[cite: 1] |
| **`HALL_3`** | `GPIO 34` | Input | Distributor Hall Phase 3 | Input-only. Requires external 10k pull-up[cite: 1] |
| **`HALL_4`** | `GPIO 35` | Input | Distributor Hall Phase 4 | Input-only. Requires external 10k pull-up[cite: 1] |
| **`HALL_5`** | `GPIO 25` | Input | Distributor Hall Phase 5 | Standard input pin[cite: 1] |
| **`HALL_6`** | `GPIO 26` | Input | Distributor Hall Phase 6 | Standard input pin[cite: 1] |
| **`HALL_7`** | `GPIO 27` | Input | Distributor Hall Phase 7 (Spare/8-cyl) | Standard input pin[cite: 1] |
| **`HALL_8`** | `GPIO 32` | Input | Distributor Hall Phase 8 (Spare/8-cyl) | Standard input pin[cite: 1] |
| **`OUT_COIL_1`** | `GPIO 4` | Output | Cylinder 1 Ignition Driver | External 10k pull-down (Resting LOW)[cite: 1] |
| **`OUT_COIL_2`** | `GPIO 13` | Output | Cylinder 2 Ignition Driver | External 10k pull-down (Resting LOW)[cite: 1] |
| **`OUT_COIL_3`** | `GPIO 14` | Output | Cylinder 3 Ignition Driver | External 10k pull-down (Resting LOW)[cite: 1] |
| **`OUT_COIL_4`** | `GPIO 16` | Output | Cylinder 4 Ignition Driver | External 10k pull-down (Resting LOW)[cite: 1] |
| **`OUT_COIL_5`** | `GPIO 17` | Output | Cylinder 5 Ignition Driver | External 10k pull-down (Resting LOW)[cite: 1] |
| **`OUT_COIL_6`** | `GPIO 21` | Output | Cylinder 6 Ignition Driver | External 10k pull-down (Resting LOW)[cite: 1] |
| **`OUT_COIL_7`** | `GPIO 22` | Output | Cylinder 7 Output (Spare/8-cyl) | External 10k pull-down (Resting LOW)[cite: 1] |
| **`OUT_COIL_8`** | `GPIO 23` | Output | Cylinder 8 Output (Spare/8-cyl) | External 10k pull-down (Resting LOW)[cite: 1] |

[cite: 1]

<!-->PINS.md was generated using Gemini, all information was created and checked over by myself, Christian Brandtner<-->