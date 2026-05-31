#include <Arduino.h>
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ILI9341 _panel;
  lgfx::Bus_SPI       _bus;

public:
  LGFX() {
    auto cfg = _bus.config();
    cfg.spi_host   = SPI2_HOST;
    cfg.spi_mode   = 0;
    cfg.freq_write = 27000000;
    cfg.freq_read  =  8000000;
    cfg.pin_sclk   = 18;
    cfg.pin_mosi   = 19;
    cfg.pin_miso   = 20;
    cfg.pin_dc     =  4;
    _bus.config(cfg);
    _panel.setBus(&_bus);

    auto pcfg = _panel.config();
    pcfg.pin_cs    =  5;
    pcfg.pin_rst   =  3;
    pcfg.pin_busy  = -1;
    pcfg.invert    = false;
    pcfg.rgb_order = true;  // colors correct (red=red, green=green, blue=blue)
    _panel.config(pcfg);

    setPanel(&_panel);
  }
};

LGFX tft;

// rotation 6 = portrait, upright, not mirrored on this clone panel.

void drawLbl(int y, const char* text) {
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextSize(1);
  tft.setCursor(4, y);
  tft.print(text);
}

void drawVal(int y, const char* text) {
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(4, y);
  tft.print(text);
}

void setup() {
  tft.init();
  // This clone's flipped rotations have a quirky GRAM offset, so a single
  // fillScreen can leave stale pixels in an unaddressed strip. Wipe across
  // every rotation once at boot to guarantee the whole panel is black.
  for (int r = 0; r < 8; r++) {
    tft.setRotation(r);
    tft.fillScreen(TFT_BLACK);
  }

  tft.setRotation(6);
  tft.fillScreen(TFT_BLACK);

  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(4, 8);
  tft.print("WEATHER STATION");

  tft.drawFastHLine(0, 28, 240, TFT_DARKGREY);

  drawLbl( 34, "INDOOR");
  drawLbl( 48, "Temperature");
  drawVal( 58, "23.4 C");
  drawLbl( 80, "CO2");
  drawVal( 90, "842 ppm");

  tft.drawFastHLine(0, 114, 240, TFT_DARKGREY);

  drawLbl(120, "OUTDOOR");
  drawLbl(134, "Temperature");
  drawVal(144, "8.2 C");
  drawLbl(166, "Pressure");
  drawVal(176, "1013 hPa");
  drawLbl(198, "Rain last hour");
  drawVal(208, "2.4 mm");
  drawLbl(230, "Rain last 24h");
  drawVal(240, "8.1 mm");
}

void loop() {}
