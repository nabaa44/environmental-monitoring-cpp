Environmental Monitoring System

Project Description

This project is a simple C++ program that simulates an environmental monitoring system.

It allows the user to add sensors, enter readings, update values, and check if the readings are within a safe range.

Project Features

- Add new sensors.
- Update sensor readings.
- Reset sensor values.
- Display sensor information.
- Delete sensors.
- Show a simple report.
- Display an alert when a reading is unsafe.

Sensor Types

The system includes three types of sensors:

Sensor| Valid Range| Alert
Temperature| -50 to 100| Above 35
Humidity| 0 to 100| Above 80
Air Quality| 0 to 500| Above 100

OOP Concepts

The project uses the following Object-Oriented Programming concepts:

- Classes and Objects: To represent different sensors.
- Encapsulation: To protect sensor data.
- Constructors: To initialize sensor objects.
- Destructors: To manage object deletion.
- Inheritance: To create different sensor types from one base class.
- Polymorphism: To handle different sensor types using a common interface.
- Function Overloading: To update sensor readings in different ways.
- Static Members: To count the number of sensors.

How to Run

The project requires a C++17 compiler.

1. Open the project in Dev-C++.
2. Add the "main.cpp" file.
3. Compile and run the program.

Program Menu

1. Add Sensor
2. Update Reading
3. Reset Sensor
4. Show Sensor
5. Delete Sensor
6. Report
7. Exit

Programming Language

C++ (C++17)
