#include "user_configuration.h"
#include <Preferences.h>  // Arduino NVS(Flash) Storage

/*
* Preferences is the Arduino wrapper for esp32 NVS Flash Storage, for saving objects (key,value) 
* that persist between power on/off
*/
namespace {
Preferences prefs;                       // instance for NVS(flash) read/write
userConfiguration cfg;                   // curr copy of config (in RAM)
bool started = false;                    // whether start was called?
constexpr const char* NS = "bb-config";  // NVS Namespace
constexpr const char* KEY = "cfg_blob";  // NVS single blob key
}

/*
* Set the configuration to the default values
*/
void setDefaults() {
  cfg = DetectionConfig{};  // uses default values
}

/*
* Open NVS(flash storage) namespace for read/write
*/
void UserConfig::start() {
  if (started) return;     // dont reopen if already started
  prefs.start(NS, false);  // start in read-only mode
  load();                  // load saved values or defaults
  started = true;          // toggle bool tracker
}

/*
* Load existing config values from NVS(Flash), or load default config 
*/
void UserConfig::load() {
  if (!started) prefs.begin(NS, false);

  size_t sz = prefs.getBytesLength(KEY);
  if (sz > 0) {
    setDefaults();  // prefill defaults, then overwrite 
    const size_t toRead = (sz < sizeof(userConfiguration)) ? sz : sizeof(userConfiguration);
    size_t got = prefs.getBytes(KEY, &cfg, toRead);
    if (got == toRead) return;  // good read (partial or full)
  }
  // Missing key or bad read → defaults
  setDefaults();
}

/*
* Save class values in preferences (NVS Flash Storage)
* @returns the saved configuration
*/
void UserConfig::save() {
  prefs.putBool("bark", cfg.bark);
  prefs.putBool("howl", cfg.howl);
  prefs.putBool("growl", cfg.growl);
  prefs.putBool("whine", cfg.whine);
  prefs.flush();  // force write now
}

/*
* Retrieve the config struct
*/
userConfiguration& UserConfig::get() {
  return cfg;
}

/*
* Set the config struct 
*/
void UserConfig::set(const userConfiguration& in) {
  cfg = in;
}

/*
* Change single user configuration field
*/
void UserConfig::setField(bool bark, bool howl, bool growl, bool whine) {
  cfg.bark = bark;
  cfg.howl = howl;
  cfg.growl = growl;
  cfg.whine = whine;
}

/*
* Convert configuration struct to json for sending over HTTP
*/
String UserConfig::toJSON() {
  String j = "{";
  j += "\"bark\":" + String(cfg.bark ? "true" : "false") + ",";
  j += "\"howl\":" + String(cfg.howl ? "true" : "false") + ",";
  j += "\"growl\":" + String(cfg.growl ? "true" : "false") + ",";
  j += "\"whine\":" + String(cfg.whine ? "true" : "false");
  j += "}";
  return j;
}
