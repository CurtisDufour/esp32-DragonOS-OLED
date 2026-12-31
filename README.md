makes a glitchy screen on a 0.96" OLED attached to an ESP32-c3. I have it optimized for the supermini.

https://github.com/user-attachments/assets/84f57fa9-59c4-43dc-a322-3ceba04ba7c5



# Hardware Requirements

• Microcontroller: ESP32 DevKit (e.g., ESP32-WROOM-32)

• Display: 0.96" or 1.3" I2C OLED Display (SSD1306 / SH1106)

• Cables: Micro-USB / USB-C data cable and jumper wires

# Wiring / Pinout




| OLED Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| **VCC / VDD** | `3V3` | 3.3V power |
| **GND** | `GND` | Common ground |
| **SCL / SCK** | `GPIO 3` | I2C Clock |
| **SDA** | `GPIO 1` | I2C Data |



# Prerequisites

1. Install Visual Studio Code.
2. Open VS Code, go to the Extensions tab (Ctrl+Shift+X), and install the PlatformIO IDE extension.
3. Ensure Git is installed on your machine.

# Installation & Flashing


## 1. Clone the Repository

Open a terminal and clone this project to your computer:
bash
git clone https://github.com/CurtisDufour/esp32-DragonOS-OLED.git
cd esp32-DragonOS-OLED
Use code with caution.

## 2. Open in PlatformIO

1. Launch VS Code.
2. Click the PlatformIO icon (alien head) on the left sidebar.
3. Select Open Project and choose the esp32-DragonOS-OLED folder you just cloned.
4. Wait a moment for PlatformIO to automatically download the required toolchains and libraries listed in platformio.ini.

## 3. Build and Upload to ESP32

1. Connect your ESP32 board to your computer via USB.
2. Click the PlatformIO: Upload button (right-pointing arrow →) on the bottom blue status bar.
	• Tip: If the upload stalls at Connecting........, hold down the BOOT button on your ESP32 until flashing begins.
3. (Optional) Click the Serial Monitor icon (plug symbol) on the bottom status bar to view debug output.

# Configuration

If you are using different I2C pins or a different OLED screen resolution (e.g., 128x32 instead of 128x64), update the pin definitions at the top of src/main.cpp before uploading.

# License

This project is open source and available under the MIT License.
