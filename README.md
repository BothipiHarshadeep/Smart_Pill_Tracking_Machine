# Smart Pill Tracking Machine
An Arduino-based system that shows the time and gives a buzzer and LCD reminder at set medication times.

## Components
Arduino Uno, DS3231 RTC, 16x2 I2C LCD, buzzer

## Connections
| Part | Arduino pin |
|---|---|
| RTC and LCD SDA | A4 |
| RTC and LCD SCL | A5 |
| Buzzer + | D8 |
| VCC / GND | 5V / GND |

## How to run
Install RTClib and LiquidCrystal I2C, edit the dose times in the code, and upload.


## Circuit
![Circuit diagram](sptm_blockdiagram.png)

## How it works
1. The DS3231 RTC keeps the current time.
2. The Arduino reads it and shows it on the LCD.
3. It compares the time with the preset dose times.
4. On a match, the LCD shows "Take medicine!" and the buzzer beeps.
5. The message then clears and the clock continues.

## Results
![Prototype](prototype.jpg)

### Future improvements
- Add a button to confirm that the medicine was taken.
- Allow dose times to be set without editing the code.
