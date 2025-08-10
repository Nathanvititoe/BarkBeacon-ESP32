#pragma once
#include <Arduino.h>
#include "driver/i2s.h"
#include "globals.h"

class Microphone {
public:
  Microphone(gpio_num_t bitClockPin, gpio_num_t channelControlClockPin, gpio_num_t dataOutPin,
             int sampleRate);
  bool start();
  size_t read(int32_t* dst, size_t max_samples, TickType_t timeout = portMAX_DELAY);
  void stop();
  bool isStarted() const;

private:
  gpio_num_t bitClockPin;
  gpio_num_t channelControlClockPin;
  gpio_num_t dataOutPin;
  int sampleRate;
  bool started;
};
