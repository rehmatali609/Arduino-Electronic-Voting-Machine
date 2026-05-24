# Electronic Voting Machine (EVM) 

An embedded systems project featuring an **Electronic Voting Machine (EVM)** built with an Arduino/ATmega microcontroller. This project was developed as a semester project for the **Microprocessor & Interfacing** course. 

The system allows users to vote for four candidates (A, B, C, or D) using hardware push-buttons and displays live vote tallies on a 16x2 LCD. It also features a dedicated results button that calculates and displays the winner.

---

## 👥 Project Contributors
* **Sajjad Akbar Khan** - (Reg No: 2023634)
* **Rehmat Ali** - (Reg No: 2023609)
* **Course:** Microprocessor & Interfacing (Semester Project)

---

## 🚀 Features
* **Custom LCD Driver:** Instead of using standard libraries (like `<LiquidCrystal.h>`), this project implements low-level, custom **4-bit parallel communication** control functions (`lcdInit`, `lcdCommand`, `lcdData`, etc.) to control the hitachi HD44780-compliant LCD.
* **Live Tallying:** Real-time updates of votes cast for candidates A, B, C, and D.
* **Debounced Inputs:** Basic hardware-software delay tracking prevents duplicate false votes from single button presses.
* **Winner Resolution Logic:** Instantly displays the winning candidate when the results button is pressed, handles ties, clears the memory, and resets for the next voting cycle.

---

## 🔌 Hardware Configurations

### 16x2 LCD Connection (4-Bit Mode)
| LCD Pin | Arduino Pin | Description |
| :---: | :---: | :--- |
| **RS** | 13 | Register Select |
| **EN** | 12 | Enable/Pulse Pin |
| **D4** | 11 | Data Line 4 |
| **D5** | 10 | Data Line 5 |
| **D6** | 9 | Data Line 6 |
| **D7** | 8 | Data Line 7 |

### Push-Buttons (Active LOW with Internal Pull-ups)
| Button | Arduino Pin | Function |
| :---: | :---: | :--- |
| **S1** | 7 | Vote for Candidate **A** |
| **S2** | 6 | Vote for Candidate **B** |
| **S3** | 5 | Vote for Candidate **C** |
| **S4** | 4 | Vote for Candidate **D** |
| **S5** | 3 | Show Result / Reset Machine |

---

## ⚙️ How It Works

1. **Initialization:** On boot-up, the system initializes the custom 4-bit LCD driver, runs a welcome screen displaying the creators' project details, and boots up the voting layout.
2. **Voting Phase:** Pressing buttons `S1` through `S4` increments the vote count for the respective candidate on the screen.
3. **Result Phase:** Pressing `S5` evaluates the votes:
   * Compares all scores to declare the absolute highest winner (e.g., `"A is Winner"`).
   * Displays `"Tie / No Result"` if there is a tie.
   * Displays `"No Voting..."` if no buttons were pressed.
4. **Auto-Reset:** After displaying the winner for 3 seconds, all system metrics clear to zero automatically for a new election round.

---

## 🛠️ Software Setup
1. Clone this repository to your local machine.
2. Open the main `.ino` sketch file using the **Arduino IDE**.
3. Select your microcontroller board (e.g., Arduino Uno/Nano).
4. Connect your hardware matching the pin configurations detailed above.
5. Click **Upload** to compile and run the project!
