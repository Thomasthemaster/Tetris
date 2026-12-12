# Tetris
A game of Tetris on 4 MAX7219 LED matrices for display, joystick for control, and button to rotate. It is all being controlled by an Arduino Nano (but microcontroller type is not limited to Arduino Nano).

---

## 🚀 How It Works

The snake starts off in the same position and direction. You use the joystick to control the direction of the snake. The move interval of the snake is fixed with a variable. You press the built-in switch in the joystick to play again if game over. Every time you eat "food", the snake's length gets longer, new food is spawned (with mechanisms that prevent food spawning on the snake), your score is increased by 1, and the buzzer makes a sound effect. If the snake's head collides with the ends of the board or its own body, the game will end, the LCD shows a "Game Over!" message, and a game over sound will sound from the buzzer. 

### Hardware
- **Development Board:** Arduino Nano
- **Main Components:** MAX7219 LED Matrix + Analog Joystick
- **Software:** Arduino IDE

### Cool Features
- Sound effects
- High Score (stored on EEPROM, so data saves through turning off power to the Nano)
- Next piece displayed on reserved top matrix
- Fall-faster feature-activated by pressing built-in pushbutton on the joystick
- Ability to mute the background music

---

## ⚙️ Setup Instructions

1. Install the Arduino IDE.
2. Install the **LedControl** library (version 1.0.6 used).
3. Install the **LiquidCrystal_I2C** library (version 2.0.0 used).
4. Connect the components according to the wiring diagram (or the simulation, which is easier to read) and pinout table.
5. Open `Tetris_Game_MAX7219_LED_Matrix.ino`.
6. Select Arduino Nano (or other, but you'd have to change the wiring for the pins) as the board and upload the sketch.

Make sure the required libraries are installed before compiling.

---

## 📊 Circuit Layouts

### Wiring Diagram

[![Tetris Game](Tetris_Game.png)](Tetris_Game.png)

Note: **The 4 daisy-chained MAX7219 LED Matrix in the Wiring Diagram does not include labels of the pins VCC, GND, CLK, CS, or DIN, so it is recommended you open the simulation of the Tetris Game in Wokwi and hover over the pins so you can see their labels.**

A Wire Pinout Table has been also been made for ease of creating this project yourself:
## 🔌 Wiring Pinout

| Component | Arduino Nano Pin | Notes |
| :--- | :--- | :--- |
| MAX7219 LED Matrix `VCC` | `5V` | Power |
| MAX7219 LED Matrix `GND` | `GND` | Ground |
| MAX7219 LED Matrix `DIN` | `D11` | Connection |
| MAX7219 LED Matrix `CS` | `D5` | Connection |
| MAX7219 LED Matrix `CLK` | `D13` | Connection |
| I2C LCD `GND` | `GND` | Ground |
| I2C LCD `VCC` | `5V` | Power |
| I2C LCD `SDA` | `A4` | I2C Connection |
| I2C LCD `SCL` | `A5` | I2C Connection |
| Joystick `GND` | `GND` | Ground |
| Joystick `+5V` | `5V` | Power |
| Joystick `VRx` | `A6` | Input |
| Joystick `VRy` | `A7` | Input |
| Joystick `SW` | `D2` | Input |
| Pushbutton #1 (Restart) Leg 1 | `GND` | Ground |
| Pushbutton #1 (Restart) Leg 2 | `A3` | Connection |
| Pushbutton #2 (Mute) Leg 1 | `GND` | Ground |
| Pushbutton #2 (Mute) Leg 2 | `A2` | Connection |
| Passive Buzzer `+` | `A0` | Connection |
| Passive Buzzer `-` | GND | Ground |

### Schematic

Below is the schematic generated in Tinkercad:

[![Schematic](Schematic.png)](Schematic.png)

*Schematic coming soon*

---

### 🕹️ Wokwi Simulation

[Click here to open the simulation](https://wokwi.com/projects/482905125715682305)

## 🖼️ Project Photo

See the project (may have some issues viewing it on desktop):

[![Tetris Game](Tetris_Game_Image.png)](Tetris_Game_Image.png)

## 🎥 Video Demonstration

Watch the project in action + an explanation of the build:

[▶ Watch the Video](https://www.youtube.com/watch?v=9Pt5bM7-Elg)

---

## 📁 Repository Contents

- `Tetris_Game_MAX7219_LED_Matrix.ino` — Arduino source code
- `README.md` — Project documentation
- `LICENSE` — Apache License 2.0
- `Tetris_Game_Image.png` — Project photo
- `Tetris_Game.png` — Wiring Diagram
- `Schematic.png` — Coming Soon!

---

## 🛠️ Components Used

- Arduino Nano Board
- MAX7219 LED Matrices
- Pushbutton
- Analog Joystick
- I2C LCD
- Passive Buzzer
- Jumper wires

---

## 💡 What I Learned

I learned how to rotate tetrominoes on the LED Matrix using a formula instead of creating a different array for the tetromino. I also practiced using the joystick to incorporate movement & control into my projects.

---
## 📜 License

This project is licensed under the Apache License 2.0.
