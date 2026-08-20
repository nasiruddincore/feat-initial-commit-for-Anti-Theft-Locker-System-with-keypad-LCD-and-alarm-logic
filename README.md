# 🛡️ Anti-Theft Locker System (Embedded Systems Project)

An industry-oriented, microcontroller-based electronic security locker featuring $4 \times 4$ matrix keypad authentication, I2C LCD user feedback, servo-driven latch control, and brute-force intrusion detection with buzzer/LED alarms.

![Simulation Preview](screenshots/dashboard_home.png)

## 🚀 Features
- **Keyless Digital Authentication:** Secure 4-digit PIN entry using a multiplexed $4 \times 4$ keypad.
- **Visual & Audio Feedback:** Real-time prompts and masking via a 16x2 I2C LCD.
- **Electromechanical Actuation:** Automated servo/solenoid lock control with auto-re-locking timers.
- **Intrusion Prevention:** 3-attempt failure counter triggering an automated lockdown and audio-visual alarm.

## 🛜 Tech Stack & Hardware
- **Microcontroller:** Arduino UNO (ATmega328P)
- **Input:** $4 \times 4$ Matrix Keypad
- **Output/Display:** 16x2 I2C LCD, Active Buzzer, Red/Green LEDs
- **Actuator:** SG90 Servo Motor / 5V Solenoid Lock
- **Language:** Embedded C / Arduino IDE

## 📂 Folder Structure
- `src/` - Source code files
- `circuit_diagram/` - Schematic and wiring diagrams
- `simulation/` - Wokwi simulation JSON configuration
- `screenshots/` - Visual proof of simulation and hardware operation

## 🚀 How to Run
1. Clone the repository: `git clone https://github.com/YOUR_USERNAME/Anti-Theft-Locker-Embedded-System.git`
2. Open `src/main.ino` in Arduino IDE or load `simulation/wokwi_diagram.json` in Wokwi.
3. Install dependencies (`Keypad`, `LiquidCrystal_I2C`, `Servo`).
4. Compile and run.

## 📄 License
This project is open-source and available under the [MIT License](LICENSE).