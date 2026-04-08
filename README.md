# ⏰ ESP32 WiFi Digital Clock using 8x32 LED Dot Matrix

A smart **WiFi-based digital clock** built using **ESP32** and an **8x32 MAX7219 LED Dot Matrix Display**.  
This project automatically fetches the current time from the internet using **NTP (Network Time Protocol)** and displays it in a stylish digital format.

The clock is designed as a compact **desk clock project** and can show:

- Current Time
- AM / PM
- Day
- Date
- Smooth LED matrix output with clear font display

---

## 📌 Project Overview

This project uses the **ESP32 microcontroller** to connect to WiFi and synchronize the current time from an online time server.  
The fetched time is then formatted and displayed on an **8x32 LED Dot Matrix** using a compact pixel font.

The goal of this project was to create a **modern, attractive, and real-time digital clock** that is both useful and visually appealing.

---

## ⚙️ Features

- WiFi-based automatic time synchronization
- Real-time clock display using NTP
- 12-hour format with **AM / PM**
- Day and date display
- LED matrix based character rendering
- Compact and stylish desk clock design
- Smooth and readable font output

---

## 🛠️ Components Used

- **ESP32**
- **8x32 LED Dot Matrix Display (MAX7219)**
- **OLED Display** *(optional, if used in your version)*
- **3.7V Rechargeable Battery**
- **TP4056 Charging Module**
- **Touch Button / Switch**
- Jumper wires
- Breadboard / PCB

---

## 🔌 Circuit Connections

### LED Matrix to ESP32

| LED Matrix Pin | ESP32 Pin |
|---------------|-----------|
| VCC           | 3.3V / 5V |
| GND           | GND       |
| DIN           | GPIO 19   |
| CS            | GPIO 5    |
| CLK           | GPIO 18   |

> ⚠️ Note: Some MAX7219 modules work better with **5V supply**.  
> Make sure your wiring and module voltage are correct.

---

## 🟩 How the LED Dot Matrix Works

The **8x32 LED Dot Matrix** consists of small LEDs arranged in:

- **8 Rows**
- **32 Columns**

Each LED works like a **pixel**.

The ESP32 sends patterns of data to the matrix, and those patterns form:

- Numbers
- Letters
- Symbols

For example, the time `10:28 PM` is displayed by turning specific LEDs **ON** in the shape of each character.

This project uses a **small pixel font (5x7 / 6x8 style)** so that multiple characters can fit clearly on the matrix display.

---

## 🔤 Font Display

The clock uses a compact pixel font to display:

- Time → `10:28`
- AM / PM → `PM`
- Day → `MONDAY`
- Date → `06`

This makes the display look clean, readable, and attractive even on a small LED matrix.

---

## 🧠 Working Principle

1. ESP32 powers ON
2. Connects to WiFi
3. Fetches current time from NTP server
4. Formats time into readable text
5. Sends character data to LED matrix
6. Matrix displays the live digital clock
7. Updates continuously in loop

---

## 🔁 Code Flow

### `setup()`
- Initialize LED matrix display
- Set brightness
- Connect to WiFi
- Sync time using NTP server

### `loop()`
- Read current time
- Format hour, minute, AM/PM
- Format day and date
- Display the output on matrix
- Refresh continuously

---

## 📂 Project Structure

```bash
ESP32-WiFi-Digital-Clock/
│── ESP32_WiFi_Clock.ino
│── README.md
│── images/
│   └── output.jpg
```

---

## 🚀 Getting Started

### 1️⃣ Install Required Libraries

Install these libraries in **Arduino IDE**:

- `MD_Parola`
- `MD_MAX72XX`
- `SPI`
- `WiFi`
- `time.h`

---

### 2️⃣ Add Your WiFi Credentials

Inside the code, update:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
```

---

### 3️⃣ Upload the Code

- Select your **ESP32 board**
- Choose correct **COM Port**
- Upload the code using **Arduino IDE**

---

## 📷 Output Example

```text
10:28 PM
MONDAY 06
```

You can also add your project image here:

```md
![Project Output](images/output.jpg)
```

---

## 📚 Learning Outcomes

This project helped in understanding:

- ESP32 programming
- WiFi communication
- NTP time synchronization
- MAX7219 LED matrix interfacing
- Character rendering on pixel displays
- Real-time embedded systems

---

## 🔮 Future Improvements

Possible upgrades for this project:

- Alarm feature
- Temperature display
- Weather updates
- Auto brightness control
- Battery percentage indicator
- Scrolling text animations

---

## 🏷️ Tags

`ESP32` `Arduino` `Digital Clock` `WiFi Clock` `MAX7219` `LED Matrix` `IoT` `Embedded Systems` `Electronics Project`

---

## 📜 License

This project is open-source and available under the **MIT License**.

---

## 🙌 Author

**Ayush Srivastava**  
If you like this project, feel free to ⭐ the repository and share your feedback!
