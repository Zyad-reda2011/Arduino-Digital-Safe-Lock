# Digital Safe Lock

An Arduino Uno project that secures a lock with a 4-digit PIN entered on a 4x4 keypad. An I2C LCD guides the user, a servo moves the bolt, and LEDs and a buzzer give feedback.

## Features

- Masked 4-digit PIN entry with length validation
- Lockout for 30 seconds after 3 wrong attempts
- PIN change protected by the current PIN
- Automatic relock after 5 seconds
- Visual and audible feedback

## Hardware

| Component | Qty |
| --- | --- |
| Arduino Uno | 1 |
| 4x4 matrix keypad | 1 |
| 16x2 I2C LCD | 1 |
| Servo motor | 1 |
| Piezo buzzer | 1 |
| Red LED | 1 |
| Green LED | 1 |
| 220 Ω resistor | 2 |

## Wiring

| Part | Arduino pin |
| --- | --- |
| Keypad rows R1–R4 | D9, D8, D7, D6 |
| Keypad columns C1–C4 | D5, D4, D3, D2 |
| LCD | SDA, SCL |
| Servo signal | D10 |
| Buzzer | D11 |
| Red LED | D12 |
| Green LED | D13 |

## Usage

The default PIN is `1234`.

| Key | Action |
| --- | --- |
| `0`–`9` | Enter PIN digits |
| `#` | Confirm |
| `*` | Clear the entry, or lock the open safe |
| `A` | Change the PIN |

## Getting Started

1. Build the circuit using the wiring table or the files in `Schematic`.
2. Open the sketch in `Code/Digital_Safe_Lock_v4` with the Arduino IDE.
3. Install the `Keypad`, `LiquidCrystal_I2C` and `Servo` libraries.
4. Select **Arduino Uno** and compile.
5. Upload to the board, or load the `.hex` file into the simulator.

## Repository Structure

| Folder | Contents |
| --- | --- |
| [`assets`](assets) | Supporting assets |
| [`Bill Of Materials`](Bill%20Of%20Materials) | Component list |
| [`Board`](Board) | Board files |
| [`Circuit`](Circuit) | Circuit files |
| [`Circuit Video`](Circuit%20Video) | Video of the circuit |
| [`Code`](Code) | Main sketch |
| [`Documentation`](Documentation) | Project documentation |
| [`Drafts for Code`](Drafts%20for%20Code) | Earlier code drafts |
| [`Reference Code`](Reference%20Code) | Reference sketches |
| [`Schematic`](Schematic) | Schematic files |
| [`Simulation Video`](Simulation%20Video) | Video of the simulation |
| [`Still Images of Circuit`](Still%20Images%20of%20Circuit) | Circuit images |

## Tools

Arduino IDE, Tinkercad and SimulIDE.

## Note

This is a learning prototype and is not intended to protect real valuables.
