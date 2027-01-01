#include <Arduino.h>
#include <LovyanGFX.hpp>
#include "bitmaps.h"
#include "dragon_rgb565.h"

#define LED_PIN 8
#define SCREEN_W 240
#define SCREEN_H 240

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_GC9A01 _panel_instance;
  lgfx::Bus_SPI _bus_instance;

public:
  LGFX(void) {
    {
      auto cfg = _bus_instance.config();
      cfg.spi_host = SPI2_HOST;
      cfg.spi_mode = 0;
      cfg.freq_write = 40000000;
      cfg.freq_read = 16000000;
      cfg.spi_3wire = true;
      cfg.use_lock = true;
      cfg.dma_channel = SPI_DMA_CH_AUTO;
      cfg.pin_sclk = 4;
      cfg.pin_mosi = 3;
      cfg.pin_miso = -1;
      cfg.pin_dc   = 10;
      _bus_instance.config(cfg);
      _panel_instance.setBus(&_bus_instance);
    }
    {
      auto cfg = _panel_instance.config();
      cfg.pin_cs           = 1;
      cfg.pin_rst          = 0;
      cfg.pin_busy         = -1;
      cfg.panel_width      = SCREEN_W;
      cfg.panel_height     = SCREEN_H;
      cfg.offset_x         = 0;
      cfg.offset_y         = 0;
      cfg.offset_rotation  = 0;
      cfg.dummy_read_pixel = 8;
      cfg.dummy_read_bits  = 1;
      cfg.readable         = false;
      cfg.invert           = true;
      cfg.rgb_order        = true;
      cfg.dlen_16bit       = false;
      cfg.bus_shared       = false;
      _panel_instance.config(cfg);
    }
    setPanel(&_panel_instance);
  }
};

LGFX tft;
LGFX_Sprite canvas(&tft);

void applyRgbTear(int startY, int height, int shiftX, bool chromaShift);
void invertRgbBox(int x, int y, int w, int h);

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  tft.init();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);

  // Full 240x240 16-bit RGB565 offscreen buffer (~115 KB)
  canvas.setColorDepth(16);
  canvas.createSprite(SCREEN_W, SCREEN_H);
  canvas.setSwapBytes(true); // Ensures PROGMEM RGB565 endianness matches SPI
}

void loop() {
  // 1. Base Image: Full-screen 240x240 colorized DragonOS circle
  canvas.pushImage(0, 0, SCREEN_W, SCREEN_H, dragonOS_240x240);

  int glitchChance = random(0, 100);

  // --- SUBLIMINAL FLASH GLITCH (~7% chance) ---
  // Flashes the high-contrast KrakenSDR / inverted dragon frame with heavy tearing
  if (glitchChance < 7) {
    canvas.fillSprite(TFT_BLACK);
    if (random(0, 2) == 0) {
      // Scaled 128x64 KrakenSDR logo in Electric Cyan
      canvas.drawXBitmap(56, 88, krakenSDRBitmap, 128, 64, 0x07FF);
    } else {
      // Inverted crimson/white dragon flash
      for (int y = 0; y < SCREEN_H; y++) {
        for (int x = 0; x < SCREEN_W; x++) {
          uint16_t c = pgm_read_word(&dragonOS_240x240[y * SCREEN_W + x]);
          canvas.drawPixel(x, y, ~c); // Bitwise color invert!
        }
      }
    }
    for (int i = 0; i < random(3, 6); i++) {
      applyRgbTear(random(0, SCREEN_H), random(8, 24), random(-35, 35), true);
    }
  } 
  // --- STANDARD GLITCHING ---
  else {
    if (glitchChance < 22) {
      // HORIZONTAL RGB TEAR
      for (int i = 0; i < random(1, 4); i++) {
        applyRgbTear(random(0, SCREEN_H), random(5, 18), random(-25, 25), (random(0, 2) == 0));
      }
    } 
    else if (glitchChance < 32) {
      // DIGITAL COLOR INVERT BAR
      invertRgbBox(0, random(0, SCREEN_H - 20), SCREEN_W, random(6, 20));
    }
  }

  // 3. Static noise overlay
  if (random(0, 100) < 40) {
    int dots = random(15, 60);
    for (int i = 0; i < dots; i++) {
      uint16_t staticCol = (random(0, 2) == 0) ? TFT_CYAN : TFT_WHITE;
      canvas.drawPixel(random(0, SCREEN_W), random(0, SCREEN_H), staticCol);
    }
  }

  // Push full 240x240 frame to screen
  canvas.pushSprite(0, 0);

  delay(random(25, 85));
}

// Shifts a horizontal slice in the 16-bit buffer and optionally shifts RGB channels
void applyRgbTear(int startY, int height, int shiftX, bool chromaShift) {
  uint16_t* buf = (uint16_t*)canvas.getBuffer();

  for (int y = startY; y < startY + height && y < SCREEN_H; y++) {
    uint16_t tempRow[SCREEN_W];
    uint16_t* rowPtr = &buf[y * SCREEN_W];

    memcpy(tempRow, rowPtr, SCREEN_W * sizeof(uint16_t));

    for (int x = 0; x < SCREEN_W; x++) {
      int targetX = (x + shiftX + SCREEN_W) % SCREEN_W;
      uint16_t px = tempRow[x];
      if (chromaShift && px != 0x0000) {
        // Shift hue toward magenta/cyan for a chromatic aberration effect
        px ^= 0xF81F; 
      }
      rowPtr[targetX] = px;
    }
  }
}

// Inverts colors inside a horizontal glitch bar
void invertRgbBox(int x, int y, int w, int h) {
  uint16_t* buf = (uint16_t*)canvas.getBuffer();
  for (int py = y; py < y + h && py < SCREEN_H; py++) {
    uint16_t* rowPtr = &buf[py * SCREEN_W];
    for (int px = x; px < x + w && px < SCREEN_W; px++) {
      rowPtr[px] = ~rowPtr[px];
    }
  }
}
