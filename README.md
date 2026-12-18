# Arduino Autonomous Rover Robot
![Arduino Autonomous Rover](rover-front.jpg)
An Arduino-based autonomous mobile robot developed to explore obstacle detection, motor control, sensor integration, and embedded system programming.

## Project Overview

This project focuses on building a three-wheeled autonomous robot capable of detecting obstacles and changing its direction to navigate its environment.

The robot combines ultrasonic distance measurement, DC motor control, animated OLED eyes, and an LCD information display.

## Hardware Components

- Arduino Uno
- L298N Motor Driver
- HC-SR04 Ultrasonic Distance Sensor
- SH1106 OLED Display
- I2C LCD Display
- DC Gear Motors
- 18650 Li-ion Batteries
- Three-Wheel Robot Chassis
### Hardware Layout

![Rover Hardware](rover-hardware.jpg)

### Electronic Components

![Rover Top View](rover-top.jpg)

## Implemented Features

- Autonomous forward movement
- Ultrasonic obstacle detection
- Automatic stopping when obstacles are detected
- Direction changes for obstacle avoidance
- PWM-based motor speed calibration
- Animated OLED eyes
- LCD status monitoring
- Basic autonomous navigation behavior
### OLED and LCD Display System

![Rover OLED and LCD Displays](rover-display.jpg)

## Development and Testing

The project was developed through iterative testing.

Key development activities included:

- Testing ultrasonic distance measurements
- Configuring motor directions
- Calibrating left and right motor speeds
- Integrating OLED and LCD displays
- Testing obstacle detection and avoidance
- Evaluating navigation behavior in indoor environments
### Mechanical Design

![Rover Side View](rover-side.jpg)

### Autonomous Rover Demonstration

Watch the 27-second demonstration video of the robot prototype.

[▶ Watch Rover Demonstration Video](rover-demo.mp4)

## Known Limitations

- Narrow obstacles may occasionally be detected late.
- Motor speed differences can affect straight-line movement.
- Navigation currently relies on ultrasonic distance measurements.

## Technologies Used

- Arduino
- C++
- Embedded Systems
- Sensor Integration
- PWM Motor Control
- I2C Communication

## Project Status

Working prototype with ongoing improvements to obstacle avoidance and movement control.

## Author

Ahmet Vurgun

Technical Systems | Robotics | Embedded Systems
