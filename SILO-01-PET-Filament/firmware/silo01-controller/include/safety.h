#pragma once

#include <Arduino.h>

#include "machine_types.h"

class SafetyController {
 public:
  void begin();
  void update(uint32_t nowMs, float measuredTemperatureC, float targetTemperatureC,
              uint8_t heaterPwm, bool sensorHealthy);
  void clearFault();

  bool hasFault() const;
  FaultCode faultCode() const;
  const char* faultName() const;

 private:
  bool emergencyStopActive_() const;
  void latchFault_(FaultCode code);

  FaultCode latchedFault_ = FaultCode::None;
  bool runawayWindowActive_ = false;
  uint32_t runawayStartMs_ = 0;
  float runawayStartTempC_ = NAN;
  bool heaterOffWindowActive_ = false;
  uint32_t heaterOffStartMs_ = 0;
  float heaterOffStartTempC_ = NAN;
};
