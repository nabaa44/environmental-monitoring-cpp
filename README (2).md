# Environmental Monitoring System (environmental-monitoring-cpp)

## Project Description
A simple C++17 console program that simulates an environmental monitoring station.
The user adds sensors (temperature, humidity, air quality), updates their readings,
and the program validates every reading and shows an ALERT when a value is unsafe.

## Project Objectives
- Apply the OOP concepts studied in the course in one practical program.
- Model real devices as classes and objects with clear responsibilities.
- Protect data with encapsulation and reject invalid readings.
- Handle different sensor types through one common base class.

## Features
- Add, update, reset, show, and delete sensors
- Each sensor type has its own valid range and alert rule
- Report with total sensors and total alerts

| Sensor | Valid range | ALERT when |
|---|---|---|
| Temperature | -50 to 100 | above 35 |
| Humidity | 0 to 100 | above 80 |
| Air Quality | 0 to 500 | above 100 |

## OOP Concepts Applied

| Concept | Where it appears |
|---|---|
| Classes and Objects | `Sensor`, `TemperatureSensor`, `HumiditySensor`, `AirQualitySensor`; each sensor object keeps its own state |
| Encapsulation | `id` and `value` are `private`; `value` changes only through `update()`, which validates it |
| Constructors | Each class has a constructor with an initializer list; derived constructors pass `id` and `location` to the `Sensor` constructor |
| Destructors | `virtual ~Sensor()` decreases the sensor counter; deleting a sensor calls it |
| Inheritance | The three sensor classes inherit publicly from `Sensor` |
| Polymorphism | `getType()`, `getStatus()`, `defaultValue()` and `inRange()` are `virtual` and overridden; `Sensor` is abstract and sensors are used through `Sensor*` |
| Function Overloading | `update(double)` and `update()` |
| Access Modifiers | `private`: `id`, `value`, `count`; `protected`: `location`, `inRange()`; `public`: the interface |
| Static member | `Sensor::count` with the static function `getCount()` |
| const functions | `getId()`, `getValue()`, `show()` and the getters do not modify the object |

## Class Overview
```
Sensor (abstract)
 ├── TemperatureSensor
 ├── HumiditySensor
 └── AirQualitySensor
```

## How to Compile and Run
Requires a C++17 compiler.
```bash
g++ -std=c++17 main.cpp -o monitor
./monitor          # Linux / macOS
monitor.exe        # Windows
```
In Dev-C++: create a console project, add `main.cpp`, and add `-std=c++17` in the compiler options.

## Menu
1. Add Sensor  2. Update Reading  3. Reset Sensor  4. Show One Sensor  5. Delete Sensor  6. Report  0. Exit
