# falling fruit finder

### Module 4: Tangible Notification System
This is a physical interface for Falling Fruit, a collaborative map platform displaying locations of edible plants and free food around in public spaces. The ESP32 fetches location and distance data from the [Fallen Fruit API](https://petstore.swagger.io/?url=https://fallingfruit.org/api/0.3/openapi.yml#/) and displays the closest edible plants to the user relative to the location of the board itself. A servo motor then turns a 3D printed arrow to point to the corresponding cardinal direction that the plant is in.


https://github.com/user-attachments/assets/7a2e6d52-85f3-496c-a2aa-873e249d582c

### Controls:
- Left / lower button (GPIO0): shows next entry (ordered in increasing physical distance from the user)
- Right / upper button (GPIO35): shows previous entry

The servo horn was custom modeled, based off of the servo horn from Lab 4. The 3D model for the enclosure was pre-provided, but I painted it!


Requirements
---
**Software:**
- Arduino 2.3.10 (may support lower)
  - TFT_eSPI library by Bodmer
  - [ESP 32 library](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html)
- TTGO T-Display driver [(CHXXX)](https://www.wch-ic.com/downloads/CH34XSER_MAC_ZIP.html)

**Hardware:**
- LILYGO ESP32 TTGO T-Display, with headers soldered
- Servo motor (SG90 microservo)
- Assorted wires


Wiring
---
The servo motor is wired directly to the ESP32 headers as follows, though out of order:

- `GND` (brown) to `G`
- `5V` (red) to `5V`
- `Signal (PWM)` (orange) to Pin `27`

<img width="447" height="713" alt="fritzing_diagram" src="https://github.com/user-attachments/assets/d5273993-82d4-4348-b2cd-a0fd452b094d" />
<img width="498" height="553" alt="breadboard" src="https://github.com/user-attachments/assets/95f49447-1c12-4626-9cbe-057ea198a68c" />


Setup
---
1) Download both .STL files from `/CAD` and print
2) Attach servo horn to the top of the servo motor
3) Assemble both servo motor and ESP32 board inside of the printed enclosure
4) ``git clone`` this repo and open ``falling-fruit-finder.ino`` in Arduino
5) Edit lines 8 and 9 in ``falling-fruit-finder.ino`` to include your own WiFi credentials
6) Compile and upload ``falling-fruit-finder.ino`` to the ESP32

    <img width="206" height="170" alt="serial" src="https://github.com/user-attachments/assets/4b6cb842-873d-4d20-9023-bc7e9c3592e0" />


Demo w/ hardware
---

https://github.com/user-attachments/assets/649adfd4-724f-46b1-94fd-c12252767401






