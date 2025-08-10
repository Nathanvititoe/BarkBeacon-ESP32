#ifndef GLOBALS_H
#define GLOBALS_H

#include <Arduino.h>
#include "driver/i2s.h"

// ==========================
// Global constant variables
// ==========================
// ----- Vibration Motor Config/Pin -----
constexpr int motorPin = 9;

// TODO: Re-evaluate pins after circuit build
// ---- Microphone Config/Pins ----
constexpr int bitClockPin = 26;             // mic bit-clock pin
constexpr int channelControlClockPin = 25;  // channel control clock pin
constexpr int dataOutPin = 34;              // mic data out pin

// ---- I2S config ----
constexpr int SAMPLE_RATE = 16000;
constexpr int micBufferLength = 256;
constexpr int micBufferCount = 8;

// ---- Serial Monitor Config  ----
constexpr int SERIAL_BAUD = 115200;

#endif
