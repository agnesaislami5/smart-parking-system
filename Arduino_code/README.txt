Smart Parking System

An Arduino-based automated parking system designed to monitor parking space availability and control entrance and exit barriers.Features
- Detects occupancy of 6 parking spaces using LDR sensors.
- Uses LEDs to indicate available and occupied spaces.
- Displays the number of available spaces on a TM1637 display.
- Automatically controls the entrance barrier using an HC-SR04 ultrasonic sensor.
- Uses an IR remote control to activate the exit barrier.

Hardware
- Arduino Nano
- 6 × LDR sensors
- 6 × LEDs
- HC-SR04 ultrasonic sensor
- Servo motor
- IR receiver and remote control
- TM1637 display
- Resistors and connecting wires

Software
- Arduino IDE
- C++
- Servo.h
- IRremote.h
- TM1637Display.h

Project Structure

Smart-Parking/
├── Arduino_Code/
│   └── Smart_Parking.ino
├── Images/
└── Smart_Parking_Report.docx

Project Purpose

This project demonstrates the practical application of embedded systems, electronic sensors, actuators, and microcontroller programming in automated parking management.