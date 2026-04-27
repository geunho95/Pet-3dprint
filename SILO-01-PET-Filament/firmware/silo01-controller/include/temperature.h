#pragma once

#include <Arduino.h>

class TemperatureController {
 public:
  void begin();
  void update(uint32_t nowMs, float targetTemperatureC);
  void setForcedOff(bool forcedOff);

  float getMeasuredTemperatureC() const;
  uint8_t getHeaterPwm() const;
  bool isSensorHealthy() const;

 private:
  float readThermistorC_() const;
  void applyHeaterPwm_(uint8_t pwm);

  float measuredTemperatureC_ = NAN;
  float integral_ = 0.0f;
  float lastError_ = 0.0f;
  uint32_t lastSampleMs_ = 0;
  uint8_t heaterPwm_ = 0;
  bool sensorHealthy_ = false;
  bool forcedOff_ = false;
  bool hasLastError_ = false;
};
