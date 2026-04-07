#pragma once

#include <Arduino.h>
#include <helpers/ESP32Board.h>

// LILYGO T-Display v1.1 board with SX1276
class LilyGoTDisplayBoard : public ESP32Board {
public:
  const char* getManufacturerName() const override {
    return "LILYGO T-Display DIY";
  }

  uint16_t getBattMilliVolts() override {
    analogReadResolution(12);

    uint32_t raw = 0;
    for (int i = 0; i < 8; i++) {
      raw += analogReadMilliVolts(PIN_VBAT_READ);
    }
    raw = raw / 8;

    return (2 * raw);
  }
};