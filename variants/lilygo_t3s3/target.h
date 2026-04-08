#pragma once

#define RADIOLIB_STATIC_ONLY 1
#include <RadioLib.h>
#include <helpers/radiolib/RadioLibWrappers.h>
#include <helpers/ESP32Board.h>
#include <helpers/radiolib/CustomSX1262Wrapper.h>
#include <helpers/AutoDiscoverRTCClock.h>
#include <helpers/SensorManager.h>
#ifdef DISPLAY_CLASS
  #include <helpers/ui/SSD1306Display.h>
  #include <helpers/ui/MomentaryButton.h>
#endif

class LilygoT3S3Board : public ESP32Board {
public:
  void setGpio(uint32_t values) override {
    // set led values
    // digitalWrite(PIN_USER_BTN, values & 1);
  }

  uint32_t getGpio() override {
    // get led value
    return digitalRead(PIN_USER_BTN);
  }
};

class LilygoT3S3SensorManager : public SensorManager {
public:
  bool querySensors(uint8_t requester_permissions, CayenneLPP &telemetry) override {
    telemetry.addDigitalInput(TELEM_CHANNEL_SELF, digitalRead(PIN_USER_BTN));
    return true;
  }
};

extern LilygoT3S3Board board;
extern WRAPPER_CLASS radio_driver;
extern AutoDiscoverRTCClock rtc_clock;
extern LilygoT3S3SensorManager sensors;

#ifdef DISPLAY_CLASS
  extern DISPLAY_CLASS display;
  extern MomentaryButton user_btn;
#endif

bool radio_init();
uint32_t radio_get_rng_seed();
void radio_set_params(float freq, float bw, uint8_t sf, uint8_t cr);
void radio_set_tx_power(int8_t dbm);
mesh::LocalIdentity radio_new_identity();

