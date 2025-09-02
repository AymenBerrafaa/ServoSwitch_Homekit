ESP8266 HomeKit Servo Switch 🍏🔧
📖 Project Overview

This project is a DIY Apple HomeKit accessory built with an ESP8266 and an SG90 servo motor.
Instead of controlling a relay or light directly, the servo physically moves (e.g., presses a button, toggles a switch, or controls a lock).
The ESP8266 is flashed with a HomeKit-compatible firmware so it integrates directly with the Apple Home app.

🛠️ Components Used

ESP8266 NodeMCU

SG90 Servo motor

5V power supply USB adapter

Jumper wires 

💻 How It Works

ESP8266 connects to Wi-Fi and exposes itself as a HomeKit accessory.

In the Apple Home app, you can toggle the switch (On/Off).

When turned On → the SG90 servo rotates to ~90° 

When turned Off → the SG90 servo goes back to 0°.

The servo motion can be used to press a button, flip a mechanical switch, or move a small lock.

📜 Firmware

Code/firmware is provided in switch_apple_homekit.ino
my_accessory.c
wifi_info.h

🚀 Features

Works natively with Apple HomeKit (no extra hub required).

Servo can physically control any mechanical switch.

Low power ESP8266 with Wi-Fi connectivity.

Simple, reliable, and affordable DIY smart home solution.


Add battery power option with 18650 cells.

📸 Demo
