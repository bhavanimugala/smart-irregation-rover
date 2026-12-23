# smart-irregation-rover
smart irregation rover description
The Smart Irrigation Rover is an intelligent agricultural robotic system developed to automate the process of soil moisture monitoring and irrigation. The main objective of this project is to reduce manual labour, minimize water wastage, and improve irrigation efficiency through automation.

The system uses an Arduino UNO microcontroller as its main processing unit. It integrates a soil moisture sensor, ultrasonic sensor, servo motor, water pump, relay module, motor driver, and LCD display to perform different agricultural operations.

The rover moves through the agricultural field using four DC motors controlled by an L298N motor driver. During its movement, the ultrasonic sensor continuously monitors the surrounding area and detects obstacles. When an obstacle is detected, the rover stops or changes its direction to avoid collisions.

At regular intervals, the rover stops to measure the soil moisture level. A servo motor positions the soil moisture sensor towards the soil for testing. Based on the measured moisture percentage, the system determines whether irrigation is required. If the soil is dry, the water pump is activated through a relay module to supply water. The irrigation duration is controlled according to the soil moisture level.

An LCD display provides real-time information such as soil moisture percentage, rover status, and irrigation condition. This project demonstrates the integration of embedded systems, robotics, sensor technology, and automatic irrigation for modern agriculture.
