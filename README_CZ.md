<!-- TODO: doplnit fotky desky (img/...) -->

# LaskaKit Smart WiFi Sensor ESP32-C3 — malé WiFi čidlo, které zasuneš rovnou do USB-C

**Smart WiFi Sensor** je malá deska s **ESP32-C3** a čidly přímo na desce. Místo USB-C zásuvky má **USB-C konektor (samec)**, takže ji zasuneš rovnou do USB-C nabíječky, powerbanky nebo počítače — bez kabelu. Naměřené hodnoty pak můžeš posílat přes WiFi do Home Assistantu, na [TMEP.cz](https://tmep.cz) nebo do vlastní aplikace.

Deska se vyrábí ve dvou verzích:

| Verze | Čidla | Měří |
|-------|-------|------|
| **SHT40** | Sensirion SHT40 | teplotu a vlhkost vzduchu |
| **STCC4 + SHT40** | Sensirion STCC4 + SHT40 | koncentraci CO₂, teplotu a vlhkost vzduchu |

Čidlo SHT40 je umístěné na výběžku desky odděleném frézovanou drážkou, aby ho co nejméně ohřívalo ESP32 a stabilizátor.

---

## Hlavní vlastnosti

- **ESP32-C3-MINI-1-N4** — RISC-V jádro, WiFi 2,4 GHz a Bluetooth LE, 4 MB Flash, anténa na DPS
- **USB-C konektor (samec)** pro napájení i programování — ESP32-C3 má USB přímo v čipu, převodník USB-UART není potřeba
- Stabilizátor **RT9080** 3,3 V / 600 mA, Schottkyho dioda na vstupu a **ESD ochrana** datových linek USB i napájení
- Adresovatelná RGB LED **SK6812** na GPIO9
- Tlačítka **RESET** a **FLASH**
- Konektor **μŠup I2C** (JST-SH 4pin) pro další čidla nebo OLED displej
- Konektor **μŠup SPI** (1 mm, 6pin)
- Propojka pro volbu I2C adresy STCC4 (0x64 / 0x65)
- 4 montážní otvory ⌀ 2,5 mm

---

## Specifikace

- **Modul:** ESP32-C3-MINI-1-N4 (4 MB Flash, anténa na DPS)
- **Napájení:** 5 V z USB-C (max. 5,5 V)
- **Stabilizátor:** RT9080, 3,3 V, max. 600 mA
- **Rozměry DPS:** 35,6 × 33,5 mm (tloušťka 1,6 mm)
- **Montážní otvory:** 4 × ⌀ 2,5 mm, rozteč 30,5 × 28,5 mm

**SHT40 (obě verze):**
- I2C adresa 0x44
- Přesnost teploty typ. ±0,2 °C, přesnost vlhkosti typ. ±1,8 % RH

**STCC4 (jen verze STCC4 + SHT40):**
- Princip měření: tepelná vodivost (thermal conductivity)
- Rozsah měření CO₂: 400 – 5 000 ppm
- Přesnost: ±(100 ppm + 10 % z naměřené hodnoty)
- Provozní teplota: 10 – 40 °C
- I2C adresa 0x64 (výchozí) nebo 0x65

---

## Jak jsou zapojená čidla

**Verze SHT40:** SHT40 je připojené přímo na I2C sběrnici ESP32-C3 (GPIO8 / GPIO10), stejně jako μŠup I2C konektor.

**Verze STCC4 + SHT40:** STCC4 je na I2C sběrnici ESP32-C3 a SHT40 je připojené k **druhé (řídicí) I2C sběrnici STCC4**. STCC4 si teplotu a vlhkost čte sám, používá je ke kompenzaci měření CO₂ a předává je dál. ESP32-C3 tak čte CO₂, teplotu i vlhkost jen ze STCC4 — **SHT40 na adrese 0x44 v této verzi nevidíš**.

Která cesta je zapojená, určují 0Ω rezistory u SHT40:

| Verze | Osazené | Neosazené |
|-------|---------|-----------|
| SHT40 | R8, R9 | R7, R10, STCC4 |
| STCC4 + SHT40 | R7, R10 | R8, R9 |

Proto ukázky pro jednu verzi nefungují na druhé (viz níže).

### I2C adresa STCC4

Propojka **STCC4_ADDR** je ve výchozím stavu spojená tenkou cestou na GND → adresa **0x64**. Pro adresu **0x65** cestu přeruš a propoj prostřední plošku s ploškou VCC.

---

## Pinout

| Funkce | GPIO |
|--------|------|
| I2C SDA | 8 |
| I2C SCL | 10 |
| SPI MISO | 2 |
| SPI CS | 3 |
| SPI CLK | 6 |
| SPI MOSI | 7 |
| RGB LED SK6812 (DIN) + tlačítko FLASH | 9 |
| USB D− / D+ | 18 / 19 |

### μŠup I2C (JST-SH 4pin)

| Pin | Signál |
|-----|--------|
| 1 | GND |
| 2 | 3,3 V |
| 3 | SDA (GPIO8) |
| 4 | SCL (GPIO10) |

Pull-up rezistory 4,7 kΩ na SDA a SCL jsou na desce.

### μŠup SPI (6pin, 1 mm)

| Pin | Signál |
|-----|--------|
| 1 | GND |
| 2 | 3,3 V |
| 3 | SDO / MISO (GPIO2) |
| 4 | CLK (GPIO6) |
| 5 | SDI / MOSI (GPIO7) |
| 6 | CS (GPIO3) |

### Na co si dát pozor

- **GPIO9** je zároveň datový vstup RGB LED a tlačítko FLASH. Jde o tzv. strapping pin — při startu nesmí být držený v LOW, jinak ESP32-C3 naběhne do režimu nahrávání.
- **GPIO2** a **GPIO8** jsou také strapping piny (mají pull-up na desce). Zařízení připojené na μŠup nesmí tyto piny při startu stahovat do LOW.
- Ostatní GPIO (0, 1, 4, 5, RX, TX) nejsou vyvedené.

---

## Programování v Arduino IDE

1. Nainstaluj podporu ESP32 (Boards Manager → *esp32* od Espressif Systems).
2. Nastav:
   - **Board:** ESP32C3 Dev Module
   - **USB CDC On Boot:** Enabled
3. Zasuň desku do USB-C portu počítače a vyber příslušný COM port.

Pokud se deska nepřipojí nebo nahrávání selže: drž **FLASH**, krátce stiskni **RESET**, pusť **FLASH** a nahraj program znovu. Po nahrání stiskni RESET.

---

## Ukázkové kódy

| Ukázka | Verze desky | Popis |
|--------|-------------|-------|
| [LED](SW/Simple/LED) | obě | Mění barvy RGB LED (červená, zelená, modrá, bílá) |
| [SHT40](SW/Simple/SHT40) | SHT40 | Teplota a vlhkost do Serial Monitoru |
| [SHT40_OLED_13](SW/Simple/SHT40_OLED_13) | SHT40 | Teplota a vlhkost na [OLED displeji 1,3" 128×64](https://www.laskakit.cz/laskakit-oled-displej-128x64-1-3--i2c/) připojeném přes μŠup |
| [STCC4](SW/Simple/STCC4) | STCC4 + SHT40 | CO₂, teplota a vlhkost do Serial Monitoru |

Potřebné knihovny:
- [Adafruit NeoPixel](https://github.com/adafruit/Adafruit_NeoPixel) — LED
- [Adafruit SHT4x](https://github.com/adafruit/Adafruit_SHT4X) — SHT40
- [Adafruit GFX](https://github.com/adafruit/Adafruit-GFX-Library) a [Adafruit SH110X](https://github.com/adafruit/Adafruit_SH110X) — OLED
- [Sensirion I2C STCC4](https://github.com/Sensirion/arduino-i2c-stcc4) a [Sensirion Core](https://github.com/Sensirion/arduino-core) — STCC4

**Poznámka k STCC4:** čidlo průběžně samo kalibruje nulový bod (ASC). Počítá s tím, že bude alespoň občas (ideálně jednou týdně) na čerstvém vzduchu s koncentrací kolem 400 ppm — např. při vyvětrání místnosti.

---

## Obsah repozitáře

| Složka | Obsah |
|--------|-------|
| `HW` | Schéma (PDF) |
| `Production` | Soubor desky (.brd), Gerber data, BOM a CPL pro JLCPCB |
| `3D` | 3D model desky (STEP, Fusion 360) |
| `SW` | Ukázkové kódy pro Arduino IDE |

---

## Verze

**v1.1** — odstraněn R2, přesunuté μŠup konektory  
**v1.0** — první verze

Podrobnosti v [Version.md](Version.md).

---

📦 **Smart WiFi Sensor na e-shopu:**  
➡️ TODO: doplnit odkaz na laskakit.cz

💾 **Ukázkové kódy:**  
➡️ [SW](SW)

Licence: [TAPR Open Hardware License](LICENSE.txt)
