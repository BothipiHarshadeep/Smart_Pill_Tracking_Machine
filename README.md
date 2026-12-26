# Smart Pill Tracking Machine

## 1. Project Overview
The Smart Pill Tracking Machine is an Arduino-based project designed to provide scheduled medication reminders and assist in dispensing the required quantity of pills.

The system uses a real-time clock to track medication timings and provides alerts to remind users when it is time to take their medication.

## Connections
| Part | Arduino pin |
|---|---|
| RTC and LCD SDA | A4 |
| RTC and LCD SCL | A5 |
| Buzzer + | D8 |
| VCC / GND | 5V / GND |




## 2. Objectives
- Provide medication reminders at scheduled times.
- Assist in controlled pill dispensing.
- Reduce the chances of missing medication schedules.
- Develop an automated and user-friendly medication assistance system.

## 3. Hardware Components
- Arduino Uno
- RTC DS3231 Module
- SG90 Servo Motor
- 16×2 LCD Display
- Buzzer
- IR Sensor

## 4. Software and Tools
- Arduino IDE
- Embedded C/C++ 
- Arduino Uno Microcontroller

## 5. Working Principle
The RTC DS3231 module maintains the current time and provides it to the Arduino Uno. The Arduino compares the current time with the programmed medication schedule.

When the scheduled time is reached:
1. The buzzer provides an alert.
2. The LCD displays the medication reminder.
3. The servo motor operates the dispensing mechanism.
4. The IR sensor assists in detecting pill movement or dispensing.

## 6. System Architecture
The Arduino Uno acts as the main controller and coordinates the RTC module, LCD, buzzer, servo motor, and IR sensor.

## 7. Implementation
The hardware components are interfaced with the Arduino Uno. The programmed system monitors the medication schedule and controls the alert and dispensing operations.

## 8. Results and Output

The system displays real-time medication reminders and tracks medicine-taking events using the IR sensor.

### Serial Monitor Output

The output demonstrates:
- Medicine-taking detection through the IR sensor.
- Tracking of the number of medicine-taking events.
- Display of the configured medication interval.
- Repeated medication reminders.

### Observed Output

![Serial Monitor Output](Images/Output_Display.webp.jpeg)

The displayed output shows two medicine-taking detection events and the corresponding tracking information.

## 9. Future Improvements
- Multiple medication schedules.
- Improved pill dispensing accuracy.
- Medication history tracking.
- Additional safety features.

## 10. Learning Outcomes
- Arduino programming and interfacing.
- Real-time clock implementation.
- Sensor and actuator interfacing.
- Embedded system development.
- Automation of a practical application.

## 11. Project Gallery

### Hardware Setup
![Hardware Setup](Images/Hardware_Setup.jpeg)

### Project Model
![Project Model](Images/Project_Model.png)

### Circuit Diagram
![Circuit Diagram](Circuit_Diagram/sptm_blockdiagram.png)

## 12. Repository Structure

```text
smart-pill-tracking-machine/
├── README.md
├── Code/
│   ├── README.md
│   └── smart_pill_tracking.ino
├── Circuit_Diagram/
│   ├── README.md
│   └── circuit_diagram.png
├── Images/
│   ├── README.md
│   ├── hardware_setup.png
│   └── project_model.png
└── Documentation/
    ├── README.md
    └── project_report.pdf
