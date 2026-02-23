# ❤️ ESP32 OLED Heart Animation (U8g2)

A smooth animated heart drawing on a **128x64 OLED display** using the **ESP32** and **U8g2 library**.  
Includes centered text and a fully filled heart animation.

---

## ✨ Features

- 📟 Works with **SH1106 / SSD1306 OLED (I2C)**
- 💬 Centered multi-line text
- ❤️ Heart outline animation (~1 second)
- 🔴 Fully filled heart after drawing
- ⚡ Smooth rendering using U8g2 full buffer mode

---

## 🛠 Hardware Required

- ESP32
- 128x64 OLED Display (I2C)
- Jumper wires

---

## 🔌 Wiring

| OLED Pin | ESP32 Pin |
|----------|----------|
| VCC      | 3.3V     |
| GND      | GND      |
| SCL (SCK)| GPIO 22  |
| SDA      | GPIO 21  |

---

## 📦 Library Required

Install from Arduino Library Manager:

- **U8g2 by olikraus**

---

## 🚀 How It Works

1. Displays first line of text
2. Displays second line after delay
3. Draws heart outline progressively
4. Fills the heart completely using vertical scan lines

---

## 🧠 Core Concept
The heart is generated using a parametric equation:
x = 16 sin³(t)
y = 13 cos(t) - 5 cos(2t) - 2 cos(3t) - cos(4t)


Then:
- Scaled to fit OLED
- Animated step-by-step
- Filled using vertical line scanning (since U8g2 has no `getPixel()`)

---

## 📸 Output

- Text:
- Grounded w/o you,
BE MY 5V?
- Followed by a **smooth heart animation ❤️**

---

## ⚙️ Customization

You can tweak:

- `scale` → change heart size  
- `cy` → move heart up/down  
- `delay()` → control animation speed  
- Fonts → change using `u8g2.setFont()`

---

## 🐞 Common Issues

### ❌ Only half heart visible
- Reduce `scale`
- Adjust `cy` (vertical center)

### ❌ Text going outside screen
- Use smaller font: `u8g2_font_6x10_tr`

### ❌ OLED not working
- Check I2C address (0x3C usually)
- Verify wiring (SDA/SCL)

---

## 💡 Future Improvements

- 💓 Beating heart animation
- ✨ Glow / pulse effect
- 🔤 Typing text animation
- 🎵 Buzzer sound sync

---

## ❤️ Made With

- ESP32  
- U8g2 Library  
- A little bit of math & love 😉

---

## ⭐ Support

If you like this project:
- ⭐ Star the repo
- 🍴 Fork it
- 💡 Share improvements

---

The heart is generated using a parametric equation:
