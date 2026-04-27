#pragma once

#include <Arduino.h>

#include "machine_types.h"

class SafetyController;

class SerialCommandProcessor {
 public:
  void begin(Stream& serial);
  void update(MachineSettings& settings, const MachineTelemetry& telemetry, SafetyController& safety);

 private:
  void handleLine_(char* line, MachineSettings& settings, const MachineTelemetry& telemetry,
                   SafetyController& safety);
  void printHelp_() const;
  void printStatus_(const MachineTelemetry& telemetry) const;
  bool parseOnOff_(const char* token, bool& value) const;

  Stream* serial_ = nullptr;
  char buffer_[96] = {};
  size_t length_ = 0;
};
