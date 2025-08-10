#include <Arduino.h>
#include "globals.h"
#include "Microphone/Microphone.h"

// create microphone instance
Microphone mic((gpio_num_t)bitClockPin, (gpio_num_t)channelControlClockPin, (gpio_num_t)dataOutPin, SAMPLE_RATE);

static int32_t sampleBuffer[512];  
const size_t sampleBatchSize = 512;

void setup() {
  Serial.begin(SERIAL_BAUD);
  delay(200); // wait for serial to init
  pinMode(motorPin, OUTPUT);

  // check if microphone started correctly
  if (!mic.start()) {
    Serial.println("Mic init FAILED. Check wiring/pins/clock.");
    while (true) delay(1000);
  }
  Serial.println("Mic init successful.");
}

void loop() {
}

void motorOn() {
  Serial.println("Turning Motor on");
  digitalWrite(motorPin, HIGH);
  delay(2000);
}

void motorOff() {
  Serial.println("Turning Motor off");
  digitalWrite(motorPin, LOW);
  delay(2000);
}