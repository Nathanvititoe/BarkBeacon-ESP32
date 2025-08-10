#include "microphone.h"

Microphone::Microphone(gpio_num_t bitClockPin, gpio_num_t channelControlClockPin, gpio_num_t dataOutPin,
                       int sampleRate)
  : bitClockPin(bitClockPin), channelControlClockPin(channelControlClockPin), dataOutPin(dataOutPin),
    sampleRate(sampleRate), started(false) {}
/*
* Configures and initializes the microphone instance, this handles "pinMode" for the microphone
* @returns boolean if the instance is started
*/
bool Microphone::start() {
  // if its already started, dont reconfig or reinstall drivers
  if (started) return true;

  i2s_config_t cfg = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
    .sample_rate = sampleRate,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
    .communication_format = (i2s_comm_format_t)(I2S_COMM_FORMAT_I2S | I2S_COMM_FORMAT_I2S_MSB),
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 4,
    .dma_buf_len = 1024,
    .use_apll = false,
    .tx_desc_auto_clear = false,
    .fixed_mclk = 0
  };
  i2s_pin_config_t pins = {
    .bck_io_num = bitClockPin,
    .ws_io_num = channelControlClockPin,
    .data_out_num = I2S_PIN_NO_CHANGE,
    .data_in_num = dataOutPin
  };

  // install drivers, set the i2s pin and set clock timing for mono channel audio
  if (i2s_driver_install(I2S_NUM_0, &cfg, 0, nullptr) != ESP_OK) return false;
  if (i2s_set_pin(I2S_NUM_0, &pins) != ESP_OK) return false;
  if (i2s_set_clk(I2S_NUM_0, sampleRate, I2S_BITS_PER_SAMPLE_32BIT, I2S_CHANNEL_MONO) != ESP_OK) return false;

  started = true;
  return true;
}

/*
* Read input from the microphone
* @param dst - data destination, where to put data
* @param maxSamples - number of samples to collect before sending
* @param timeout - number of ms waiting before stopping 
* @returns ??
*/
size_t Microphone::read(int32_t* dst, size_t maxSamples, TickType_t timeout) {
  if (!started || !dst) return 0;
  size_t bytesRead = 0;
  if (i2s_read(I2S_NUM_0, dst, maxSamples * sizeof(int32_t), &bytesRead, timeout) != ESP_OK) return 0;
  return bytesRead / sizeof(int32_t);
}

/*
* Stop the microphone and uninstall drivers
*/
void Microphone::stop() {
  if (!started) return;
  i2s_driver_uninstall(I2S_NUM_0);
  started = false;
}

/*
* check if the microphone has been initialized/started
* @returns whether the microphone is currently running
*/
bool Microphone::isStarted() const {
  return started;
}