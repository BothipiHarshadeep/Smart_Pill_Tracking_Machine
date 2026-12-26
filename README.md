# Smart Pill Tracking Machine

## 1. Project Title

**Design and Development of a Smart Pill Tracking Machine**

## 2. Project Overview

The Smart Pill Tracking Machine is designed to assist in scheduled medication management by providing timely alerts and dispensing the required quantity of pills.

The project focuses on developing an automated system that helps organise medication schedules and reduces the possibility of missing scheduled doses.


## Connections
| Part | Arduino pin |
|---|---|
| RTC and LCD SDA | A4 |
| RTC and LCD SCL | A5 |
| Buzzer + | D8 |
| VCC / GND | 5V / GND |


## 3. Objectives

- To develop a smart medication tracking system.
- To provide alerts according to predefined medication schedules.
- To dispense the required quantity of pills.
- To reduce manual intervention in medication management.
- To explore embedded systems and automation applications.

## 4. Components / Hardware Used

- Microcontroller-based control unit
- Real-Time Clock (RTC) module
- Pill storage and dispensing mechanism
- Alert indication system
- Power supply
- Connecting wires

*The exact component models will be documented based on the hardware implementation.*

## 5. Software and Tools Used

- Embedded C / Microcontroller Programming
- Microcontroller Development Environment
- Electronic circuit interfacing tools

## 6. Working Principle

The system operates based on predefined medication schedules.

The controller tracks the scheduled time using a timing mechanism. When the programmed medication time is reached, an alert is generated to notify the user.

The dispensing mechanism is designed to release the required quantity of pills according to the programmed schedule.

## 7. Block Diagram

```text
       Medication Schedule
                |
                v
       Microcontroller Unit
                ^
                |
           RTC Module
                |
                v
        Alert Indication
                |
                v
       Pill Dispensing
          Mechanism
                |
                v
        Required Pill Quantity
```

## 8. Implementation

The project involves the following stages:

1. Designing the pill storage arrangement.
2. Setting up the microcontroller-based control unit.
3. Integrating the timing mechanism.
4. Programming the medication schedule.
5. Developing the alert mechanism.
6. Implementing the pill dispensing mechanism.
7. Testing the scheduled alert and dispensing functions.

## 9. Results and Output Images

The project aims to provide scheduled medication alerts and controlled dispensing of the required pill quantity.

Actual hardware photographs, circuit diagrams and testing results will be included to demonstrate the implementation.

## 10. Future Improvements

- Integration of an LCD display for medication information.
- Mobile application connectivity.
- Medication schedule customisation.
- Low-pill-level detection.
- Improved dispensing accuracy.
- Remote monitoring and notifications.
