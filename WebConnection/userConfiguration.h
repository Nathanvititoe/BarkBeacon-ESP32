#pragma once
#include <Arduino.h>

// 
struct userConfiguration {
  bool bark  = true;
  bool howl  = true;
  bool growl = true;
  bool whine = true;
};

namespace UserConfig {
  // load default values at bootup
  void start();

  // Manually reload/save the config
  void load();
  void save();

  // modify the config
  userConfiguration& get();                 // reference to the singleton
  void set(const userConfiguration& cfg);   // replace all fields
  void setField(bool bark, bool howl, bool growl, bool whine);

  // convert toJSON for debugging
  String toJSON();
}
