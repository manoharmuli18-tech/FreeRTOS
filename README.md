# FreeRTOS_multi-task_performance
## Project Overview:-
- My goal to done this :-read a sensor and drive an output(FAN) using FreeRTOS tsak and queue instead of continous polling 

- This project demonstrates a system that continuosly monitors temperature without blocking cpu and automatically controls a DC fan and update the OLED display readings

---

## Components Required:-

- ESP32 development board
- Temperature sensor
- 12v battery
- DC motor with fan or LED
- OLED display
- Connecting Wires
- PC for code compiled

## Hardware connection:-
- connect sensor Vs to ESP32 (5V pin)
- connect sensor Vout (data) to 4/5 pin
- connect led +v to 14 pin
- connect OLED VCC to 3V3 pin
- connect all led,temperature,OLED,Battery GND to ESP32 GND pin (for sharing same ground)
  
## Installation:-

- Open the project in arduino IDE.
- open file,click on new project,check THINKER AI Board
- type code in editor
- Connect ESP32 to PC via USB cable
- compile and Upload code to ESP32
- Power the ESP32 and adjust sensor value to blink the led

## My Experience:-
- Detailed explanation and my rectified mistakes:-
- [https://homeautomationesp32.blogspot.com/2026/12/interruptbasedtemperaturefan.html](https://homeautomationesp32.blogspot.com/2026/12/freertos.html)

## Licence:-

This project is licenced under the MIT License.
- see the [LICENSE](LICENSE) file.

---

## About the Developer:-

- **Name:** Venkata Manohar Reddy M
- **Email:** manoharmuli18@gmail.com
- **GitHub:** https://github.com/manoharmuli18-tech
- **LinkedIn:** https://www.linkedin.com/in/muli-manohar-57134a408
- **Portfolio:** https://manoharmuli18-tech.github.io/portifolio/
- **status:-** open to collaboration & freelance automation gigs!

---
---
## Acknowlegments:-
Thanks to the maker community and open source projects for inspiration.
