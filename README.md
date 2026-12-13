# MazeRobot — Arduino PID & LSRB Maze-Solving Robot

<p align="center">   
  <img src="https://img.shields.io/badge/RAI-2027-blue?style=for-the-badge" />   
  <img src="https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white"/>   
  <img src="https://img.shields.io/badge/C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" />   
  <img src="https://img.shields.io/badge/Robotics-Engineering-orange?style=for-the-badge" /> 
</p>

An Arduino-based line-following and maze-solving robot using a 5-channel analog IR sensor array, PD line-following control, and the **LSRB (Left-Straight-Right-Back)** shortest-path algorithm.

## Features

- **5-Sensor Weighted Line Tracking:** Oversampled analog readings (`4` samples/sensor) mapped to `0–1000` for smooth line position calculation (`0–4000`).
- **PD Motor Control:** Proportional-Derivative controller for stable line following (`pid`, `pidTime`).
- **Maze Exploration (`scanMaze`):** Explores the maze using Left-hand priority and logs each intersection decision (`L`, `R`, `F`, `B`).
- **Path Optimization (`Cal_LSRB_ALGORITHM`):** Eliminates dead ends from the recorded path to compute the shortest route.
- **Fast Run (`runMazePATH`):** Replays the optimized path from start to finish.
- **Serial Debug Tools:** Built-in helpers (`viewSerial`, `viewReadLineSerial`) for sensor calibration and testing.

---

## Project Structure

Place all `.ino` files inside a single folder named `MazeRobot/` so the Arduino IDE compiles them together automatically:

```text
MazeRobot/
├── MazeRobot.ino   # Pin definitions, global configuration, setup(), and loop()
├── Sensor.ino      # Analog sensor reading, normalization, line position, and serial debug
├── Motor_PID.ino   # Motor driver control, turning routines (FF, LL, RR, Uturn), and PD control
└── Maze.ino        # Maze scanning, LSRB path simplification, and shortest-path execution
```

---

## Hardware & Pinout

### Motor Driver (Dual H-Bridge)
| Signal | Pin | Description |
| :--- | :---: | :--- |
| `PWM1` | `5` | Left motor speed (PWM) |
| `INA1` | `2` | Left motor direction A |
| `INB1` | `3` | Left motor direction B |
| `PWM2` | `6` | Right motor speed (PWM) |
| `INA2` | `4` | Right motor direction A |
| `INB2` | `7` | Right motor direction B |

### Line Sensor Array (5-Channel Analog)
| Sensor Index | Pin | Position |
| :---: | :---: | :--- |
| `0` | `A4` | Far Left |
| `1` | `A3` | Left |
| `2` | `A2` | Center |
| `3` | `A1` | Right |
| `4` | `A0` | Far Right |

---

## How It Works

1. **Initialization:** `setup()` configures motor pins, starts Serial at `9600` baud, sets default PID parameters, and waits **3 seconds**.
2. **Maze Scan (`scanMaze`):**
   - Follows the line using `pid()`.
   - Detects intersections and dead ends, prioritizing **Left → Forward → Right → U-Turn**, and records each move via `AddPATH()`.
   - Stops when the finish marker (all-black crossing check on sensors `0` and `4`) is detected.
3. **Path Optimization (`Cal_LSRB_ALGORITHM`):**
   - Reduces dead-end turns (`B`) using standard LSRB rules:
     - `LBL → F`, `LBF → R`, `LBR → B`
     - `FBL → R`, `FBF → B`, `FBR → L`
     - `RBL → B`, `RBF → L`, `RBR → F`
4. **Shortest-Path Run (`runMazePATH`):**
   - After a **5-second** delay (allowing you to reposition the robot at the start), it replays `shortPATH[]` to reach the finish directly.

---

## Calibration & Tuning

### 1. Sensor Calibration
In `MazeRobot.ino`, uncomment one of the debug functions inside `setup()` and open the **Serial Monitor (`9600` baud)**:
- `viewSerial()` — prints raw averaged sensor values to determine `Min[]` (black line) and `Max[]` (white surface).
- `viewReadLineSerial()` — prints normalized values (`0–1000`) and computed line position (`0–4000`).

Update these values in `MazeRobot.ino`:
```cpp
int Max[numSensors] = { 700, 700, 700, 700, 700 };
int Min[numSensors] = { 300, 300, 300, 300, 300 };
int Background = 0; // 0 = black line on white background, 1 = white line on black background
```
*(Note: `w()` and `b()` currently use a fixed threshold of `500`.)*

### 2. PD Controller Tuning
Adjust speed and gains in `setup()` (`MazeRobot.ino`):
```cpp
BaseSpeed = 35;
Kp = 0.015;
Kd = 0.25;
```

---

## Getting Started

1. Clone or download this repository.
2. Open `MazeRobot/MazeRobot.ino` in the **Arduino IDE** (the other `.ino` files will open as tabs automatically).
3. Select your Arduino board and COM/serial port under **Tools**.
4. Click **Upload**.
