# Optoelectronic Distance Measurement System 📡

This project implements a low-cost distance measurement system using an **IR Photodiode** and **Arduino**. It utilizes **Digital Signal Processing (DSP)** techniques to filter noise and the **Inverse Square Law** for distance calculation.

## 🛠 Features
- **Ambient Light Calibration:** Automatically detects and removes background light interference.
- **Moving Average Filter:** Reduces signal noise by averaging 40 samples per cycle.
- **Mathematical Modeling:** Uses `1/sqrt(signal)` relationship for linearization.

## 🔌 Circuit Schematic
![Circuit Schematic](circuit.png)
*(Note: BPW34 Photodiode is used in reverse bias with a transimpedance configuration logic)*

## 💻 Tech Stack
- **Hardware:** Arduino Uno R3, BPW34 Photodiode, IR LED
- **Software:** C++ (Arduino IDE)
- **Simulation:** TINA-TI

## 👨‍💻 Author
**Ismail Kutay Yilmaz** - Electrical & Electronics Engineering Student
