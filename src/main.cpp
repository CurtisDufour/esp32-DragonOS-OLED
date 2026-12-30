#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include "bitmaps.h" 

// Define ESP32-C3 Supermini default I2C pins
#define SDA_PIN 1
#define SCL_PIN 3
#define LED_PIN 8
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Initialize U8g2 using Hardware I2C
// U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE);
// Note the argument order: rotation, reset, clock (SCL), data (SDA)
// Use Software I2C (arguments: rotation, clock=SCL, data=SDA, reset)
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, /* reset=*/ U8X8_PIN_NONE, /* clock=*/ SCL_PIN, /* data=*/ SDA_PIN);// Forward declaration of the tear effect function
void applyU8g2Tear(int startY, int height, int shiftX);

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW); // Turn on the onboard LED to indicate setup is complete
  // Wire.begin(SDA_PIN, SCL_PIN);
  u8g2.begin();
  //u8g2.setBusClock(100000); 
}

void loop() {
  u8g2.clearBuffer();

  // 1. Base Image is your main full-screen KrakenSDR logo
  u8g2.drawXBMP(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, krakenSDRBitmap);

  // 2. Roll for a glitch chance
  int glitchChance = random(0, 100);

  // --- SUBLIMINAL FLASH GLITCH ---
  // ~6% chance per frame to violently swap in the dragon flipped bitmap
  if (glitchChance < 6) {
    // Both are 128x64, so it draws instantly over the entire screen canvas
    u8g2.drawXBMP(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, dragonflippedBitmap);

    // Apply immediate tearing directly to the dragon to make the sudden flash look corrupted
    for (int i = 0; i < random(2, 5); i++) {
      applyU8g2Tear(random(0, SCREEN_HEIGHT), random(6, 16), random(-20, 20));
    }
  }
  // ---------------------------------
  
  // Standard background glitching (happens when the screen isn't flashing the dragon)
  else {
    if (glitchChance < 20) {
      // HORIZONTAL TEAR
      for (int i = 0; i < random(1, 4); i++) {
        applyU8g2Tear(random(0, SCREEN_HEIGHT), random(4, 12), random(-15, 15));
      }
    } 
    else if (glitchChance < 30) {
      // DIGITAL BLOCK INVERSION (XOR Bars)
      u8g2.setDrawColor(2); 
      u8g2.drawBox(0, random(0, SCREEN_HEIGHT - 12), SCREEN_WIDTH, random(4, 16));
      u8g2.setDrawColor(1); 
    }
  }

  // Always overlay a bit of static noise to keep things gritty
  if (random(0, 100) < 40) {
    int dots = random(10, 50);
    for (int i = 0; i < dots; i++) {
      u8g2.setDrawColor(random(0, 2)); 
      u8g2.drawPixel(random(0, SCREEN_WIDTH), random(0, SCREEN_HEIGHT));
    }
    u8g2.setDrawColor(1); 
  }

  u8g2.sendBuffer();
  
  // Snappy delay window keeps the flash to an instantaneous blip
  delay(random(20, 80)); 
}

// Function to shift a horizontal slice of pixels inside the RAM buffer
void applyU8g2Tear(int startY, int height, int shiftX) {
  uint8_t *buf = u8g2.getBufferPtr(); 
  uint16_t tileWidth = u8g2.getBufferTileWidth(); 

  for (int y = startY; y < startY + height; y++) {
    if (y >= SCREEN_HEIGHT) break;

    uint8_t tempRow[SCREEN_WIDTH];
    
    for (int x = 0; x < SCREEN_WIDTH; x++) {
      uint16_t byteIdx = x + (y / 8) * SCREEN_WIDTH;
      uint8_t bitMask = 1 << (x % 8); 
      tempRow[x] = (buf[byteIdx] & bitMask) ? 1 : 0;
    }
    
    for (int x = 0; x < SCREEN_WIDTH; x++) {
      int targetX = (x + shiftX + SCREEN_WIDTH) % SCREEN_WIDTH;
      u8g2.setDrawColor(tempRow[x]); 
      u8g2.drawPixel(targetX, y);
    }
  }
  u8g2.setDrawColor(1); 
}
