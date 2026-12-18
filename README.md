<!-- TODO: add board photos (img/...) -->

# LaskaKit Smart WiFi Sensor ESP32-C3 — a tiny WiFi sensor that plugs straight into USB-C

**Smart WiFi Sensor** is a small **ESP32-C3** board with sensors on board. Instead of a USB-C socket it has a **male USB-C plug**, so you plug it directly into a USB-C charger, power bank or computer — no cable needed. Measured values can be sent over WiFi to Home Assistant, [TMEP.cz](https://tmep.cz) or your own application.

The board comes in two versions:

| Version | Sensors | Measures |
|---------|---------|----------|
| **SHT40** | Sensirion SHT40 | temperature and humidity |
| **STCC4 + SHT40** | Sensirion STCC4 + SHT40 | CO₂ concentration, temperature and humidity |

The SHT40 sits on a tab of the PCB separated by a milled slot, so it is heated as little as possible by the ESP32 and the regulator.

---

## Main Features

- **ESP32-C3-MINI-1-N4** — RISC-V core, 2.4 GHz WiFi and Bluetooth LE, 4 MB Flash, PCB antenna
- **Male USB-C plug** for power and programming — the ESP32-C3 has native USB, no USB-UART converter needed
- **RT9080** 3.3 V / 600 mA regulator, Schottky diode on the input and **ESD protection** of the USB data lines and power
- Addressable **SK6812** RGB LED on GPIO9
- **RESET** and **FLASH** buttons
- **μŠup I2C** connector (JST-SH 4-pin) for more sensors or an OLED display
- **μŠup SPI** connector (1 mm, 6-pin)
- Jumper to select the STCC4 I2C address (0x64 / 0x65)
- 4 mounting holes ⌀ 2.5 mm

---

## Specifications

- **Module:** ESP32-C3-MINI-1-N4 (4 MB Flash, PCB antenna)
- **Power supply:** 5 V from USB-C (max. 5.5 V)
- **Regulator:** RT9080, 3.3 V, max. 600 mA
- **PCB size:** 35.6 × 33.5 mm (1.6 mm thick)
- **Mounting holes:** 4 × ⌀ 2.5 mm, spacing 30.5 × 28.5 mm

**SHT40 (both versions):**
- I2C address 0x44
- Temperature accuracy typ. ±0.2 °C, humidity accuracy typ. ±1.8 % RH

**STCC4 (STCC4 + SHT40 version only):**
- Measurement principle: thermal conductivity
- CO₂ measurement range: 400 – 5,000 ppm
- Accuracy: ±(100 ppm + 10 % of reading)
- Operating temperature: 10 – 40 °C
- I2C address 0x64 (default) or 0x65

---

## How the sensors are connected

**SHT40 version:** the SHT40 is connected directly to the ESP32-C3 I2C bus (GPIO8 / GPIO10), together with the μŠup I2C connector.

**STCC4 + SHT40 version:** the STCC4 is on the ESP32-C3 I2C bus and the SHT40 is connected to the **STCC4's second (controller) I2C bus**. The STCC4 reads temperature and humidity itself, uses them to compensate the CO₂ measurement and passes them on. The ESP32-C3 therefore reads CO₂, temperature and humidity from the STCC4 only — **the SHT40 at 0x44 is not visible in this version**.

Which path is used is set by 0 Ω resistors next to the SHT40:

| Version | Fitted | Not fitted |
|---------|--------|------------|
| SHT40 | R8, R9 | R7, R10, STCC4 |
| STCC4 + SHT40 | R7, R10 | R8, R9 |

That is why the examples for one version do not work on the other (see below).

### STCC4 I2C address

The **STCC4_ADDR** jumper is connected to GND by a thin trace by default → address **0x64**. For address **0x65**, cut the trace and bridge the middle pad to the VCC pad.

---

## Pinout

| Function | GPIO |
|----------|------|
| I2C SDA | 8 |
| I2C SCL | 10 |
| SPI MISO | 2 |
| SPI CS | 3 |
| SPI CLK | 6 |
| SPI MOSI | 7 |
| RGB LED SK6812 (DIN) + FLASH button | 9 |
| USB D− / D+ | 18 / 19 |

### μŠup I2C (JST-SH 4-pin)

| Pin | Signal |
|-----|--------|
| 1 | GND |
| 2 | 3.3 V |
| 3 | SDA (GPIO8) |
| 4 | SCL (GPIO10) |

4.7 kΩ pull-up resistors on SDA and SCL are on the board.

### μŠup SPI (6-pin, 1 mm)

| Pin | Signal |
|-----|--------|
| 1 | GND |
| 2 | 3.3 V |
| 3 | SDO / MISO (GPIO2) |
| 4 | CLK (GPIO6) |
| 5 | SDI / MOSI (GPIO7) |
| 6 | CS (GPIO3) |

### Things to keep in mind

- **GPIO9** is both the RGB LED data input and the FLASH button. It is a strapping pin — it must not be held LOW at boot, otherwise the ESP32-C3 starts in download mode.
- **GPIO2** and **GPIO8** are strapping pins too (they have pull-ups on the board). Devices on the μŠup connectors must not pull them LOW at boot.
- The other GPIOs (0, 1, 4, 5, RX, TX) are not broken out.

---

## Programming in Arduino IDE

1. Install ESP32 support (Boards Manager → *esp32* by Espressif Systems).
2. Set:
   - **Board:** ESP32C3 Dev Module
   - **USB CDC On Boot:** Enabled
3. Plug the board into a USB-C port of your computer and select its COM port.

If the board does not connect or upload fails: hold **FLASH**, briefly press **RESET**, release **FLASH** and upload again. Press RESET after uploading.

---

## Example codes

| Example | Board version | Description |
|---------|---------------|-------------|
| [LED](SW/Simple/LED) | both | Cycles the RGB LED through red, green, blue and white |
| [SHT40](SW/Simple/SHT40) | SHT40 | Temperature and humidity to Serial Monitor |
| [SHT40_OLED_13](SW/Simple/SHT40_OLED_13) | SHT40 | Temperature and humidity on a [1.3" 128×64 OLED display](https://www.laskakit.cz/laskakit-oled-displej-128x64-1-3--i2c/) connected via μŠup |
| [STCC4](SW/Simple/STCC4) | STCC4 + SHT40 | CO₂, temperature and humidity to Serial Monitor |

Required libraries:
- [Adafruit NeoPixel](https://github.com/adafruit/Adafruit_NeoPixel) — LED
- [Adafruit SHT4x](https://github.com/adafruit/Adafruit_SHT4X) — SHT40
- [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library) and [Adafruit SH110X](https://github.com/adafruit/Adafruit_SH110X) — OLED
- [Sensirion I2C STCC4](https://github.com/Sensirion/arduino-i2c-stcc4) and [Sensirion Core](https://github.com/Sensirion/arduino-core) — STCC4

**Note on the STCC4:** the sensor continuously calibrates its baseline on its own (ASC). It expects to see fresh air of around 400 ppm at least occasionally (ideally once a week) — e.g. when the room is aired.

---

## Repository contents

| Folder | Contents |
|--------|----------|
| `HW` | Schematic (PDF) |
| `Production` | Board file (.brd), Gerber data, BOM and CPL for JLCPCB |
| `3D` | 3D model of the board (STEP, Fusion 360) |
| `SW` | Example codes for Arduino IDE |

---

## Versions

**v1.1** — R2 removed, μŠup connectors moved  
**v1.0** — initial version

Details in [Version.md](Version.md).

---

📦 **Buy Smart WiFi Sensor in our e-shop:**  
➡️ TODO: add laskakit.cz link

💾 **Example codes:**  
➡️ [SW](SW)

License: [TAPR Open Hardware License](LICENSE.txt)
