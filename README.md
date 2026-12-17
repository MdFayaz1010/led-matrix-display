# Programmable LED Matrix Display (MAX7219 32x8)

A programmable digital signage and notice-board display built using an **Arduino Uno**, a **4-in-1 MAX7219 8x8 LED Matrix (32x8 pixels)**, **hardware interrupt buttons**, a **potentiometer for scroll speed**, and a **Python serial message controller**.

## Features
- **Live Serial Messaging:** Update the scrolling text in real time from the Arduino Serial Monitor or the included Python controller (`software/matrix_controller.py`).
- **Multiple Animation Effects:** Built-in `MD_Parola` animations (`SCROLL_LEFT`, `SCROLL_RIGHT`, `SCROLL_UP`, `FADE`, `WIPE_CURSOR`).
- **Hardware Interrupt Controls:**
  - `D2` (`INT0`): Cycle animation effects instantaneously.
  - `D3` (`INT1`): Pause / resume scrolling text.
- **Variable Scroll Speed & Brightness:** 10kΩ potentiometer controls scroll speed live (`A0`), and serial commands `!B0`–`!B15` adjust LED brightness.

## Bill of Materials (Components)
- Arduino Uno R3 (ATmega328P)
- MAX7219 4-in-1 8x8 LED Matrix Module (FC-16, 32x8 total)
- External Regulated 5V 2A Power Supply (for stable LED brightness)
- 10kΩ Potentiometer (scroll speed control)
- 2x Tactile Push Buttons (Mode & Pause/Resume)
- Jumper Wires & Breadboard

## Circuit & Pin Connections
![Circuit Diagram](hardware/circuit_diagram.png)

| Component | Module Pin | Arduino Uno Pin | Notes |
| :--- | :--- | :--- | :--- |
| **MAX7219 Matrix** | VCC / GND | External `5V` / `GND` | Tie external GND to Arduino GND |
| **MAX7219 Matrix** | DIN | `D11` | Hardware SPI MOSI |
| **MAX7219 Matrix** | CS | `D10` | SPI Chip Select |
| **MAX7219 Matrix** | CLK | `D13` | Hardware SPI SCK |
| **Mode Button** | Signal | `D2` (`INT0`) | Configured with `INPUT_PULLUP` |
| **Pause Button** | Signal | `D3` (`INT1`) | Configured with `INPUT_PULLUP` |
| **Speed Potentiometer** | Wiper | `A0` | Maps 0–1023 to 20–120ms delay |

## Setup & Execution
1. **Firmware Setup:**
   - Open `firmware/led_matrix_display/led_matrix_display.ino` in **Arduino IDE 2**.
   - Install **MD_Parola** and **MD_MAX72XX** (by majicDesigns) via the Library Manager.
   - Upload to your **Arduino Uno**.
2. **Send Custom Messages:**
   - Option A: Open Serial Monitor at `9600` baud (Newline enabled), type a message, and press Enter.
   - Option B: Run the Python controller:
     ```bash
     pip install pyserial
     python software/matrix_controller.py
     ```
     *(Type `!B10` to set brightness to level 10 out of 15.)*

## Testing & Verification Results
| Test ID | Scenario | Input / Action | Expected Output | Result |
| :--- | :--- | :--- | :--- | :--- |
| **TC-01** | Default Boot | Power on Arduino & 5V supply | Scrolls default welcome banner cleanly | **PASS** |
| **TC-02** | Serial Message Update | Send `"HELLO CHENNAI"` via USB | Display clears and immediately scrolls new text | **PASS** |
| **TC-03** | Brightness Command | Send `!B2` then `!B12` | Matrix visibly dims and brightens | **PASS** |
| **TC-04** | Mode Interrupt | Press button on `D2` (`INT0`) | Switches animation effect smoothly | **PASS** |
| **TC-05** | Pause Interrupt | Press button on `D3` (`INT1`) | Freezes scroll; second press resumes | **PASS** |
| **TC-06** | Speed Control | Rotate 10kΩ potentiometer | Scroll speed varies continuously | **PASS** |
