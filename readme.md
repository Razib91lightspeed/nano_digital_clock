# Vintage Analog Clock & Date Tracker

A classic, vintage-style analog clock with an integrated temporary date display running on a round GC9A01A TFT display and an Arduino Nano. The project cycles seamlessly between an elegant 3-hand analog clock face and a digital day/date information screen every few seconds.

## 🌟 Features
* **Traditional 3-Hand Display:** Distinct layouts for Hour (thick white), Minute (thin white), and Second (thin red) hands.
* **Flicker-Free Animation:** Erases and redraws only the moving coordinates to maintain a smooth UI without screen flashing.
* **Intermittent Info Mode:** Automatically switches between a vintage dial face and a digital date panel (Day, Date, Month, Year).
* **Hardware-Optimized SPI:** Configured to use native silicon SPI engines for high refresh stability.

---

## 🛠️ Hardware Requirements

* 1x **Arduino Nano** (or compatible clone)
* 1x **GC9A01A Round TFT Display** (8-Pin SPI Red Board variant)
* 5x **1kΩ Resistors** (Mandatory for data lines logic-level protection)
* Breadboard and jump wires

---

## ⚠️ Critical Safety Configuration
The Arduino Nano operates on **5V logic signals**, but the GC9A01A display driver chip requires **2.8V - 3.3V logic signals**. 
> **DO NOT connect the data pins directly.** You must route the data signals through inline 1kΩ resistors acting as voltage buffers to prevent frying the display's controller chip.

### Wiring Reference Map

| Red Display Pin | Connects to Arduino Nano Pin | Wiring Route / Notes |
| :---: | :---: | :--- |
| **VCC** | **3.3V** | Direct Wire (Safe lower power rail) |
| **GND** | **GND** | Direct Wire |
| **CS** | **D8** | ➡️ Through a 1kΩ Resistor ⬅️ (Chip Select) |
| **RES** | **D9** | ➡️ Through a 1kΩ Resistor ⬅️ (Hardware Reset) |
| **A0** | **D10** | ➡️ Through a 1kΩ Resistor ⬅️ (Data/Command - DC) |
| **SDA** | **D11** | ➡️ Through a 1kΩ Resistor ⬅️ (Hardware MOSI) |
| **SCK** | **D13** | ➡️ Through a 1kΩ Resistor ⬅️ (Hardware SCK) |
| **LED** | **3.3V** | Direct Wire (Backlight power control) |

---

## 💻 Software & Library Setup

Before compiling, you must install the required display drivers via the Arduino IDE Library Manager (**Tools** ➡️ **Manage Libraries...**):

1. **Adafruit GFX Library**
2. **Adafruit GC9A01A**

### IDE Compilation Settings
If you are using a standard Chinese Arduino Nano clone, configure your upload settings as follows to avoid communication issues (`not in sync` errors):
* **Board:** `Arduino Nano`
* **Processor:** `ATmega328P (Old Bootloader)`
* **Port:** Select your active device communication port (e.g., `/dev/cu.usbserial-...`)

---

## 🔧 Code Configuration

To set your current time and date manually, adjust the global variables at the top of the main sketch file before flashing:

```cpp
// Set your current time and date here
int hours = 10;
int minutes = 12;
int seconds = 0;

int dayOfMonth = 22;
String dayOfWeek = "FRIDAY";
String monthText = "MAY";
int year = 2026;
```

![Vintage Analog Clock Working](clock.jpeg)

## License
This project is open-source. Feel free to modify, expand, or embed it into custom wearable or smart-home desk accessory projects.
