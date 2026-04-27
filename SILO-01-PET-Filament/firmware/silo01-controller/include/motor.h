#pragma once

#include <Arduino.h>

class PullerMotor {
 public:
  void begin();
  void setEnabled(bool enabled);
  void setTargetSpeedMmS(float speedMmS);
  void update(uint32_t nowUs);

  float getActualSpeedMmS() const;

 private:
  void applyEnable_(bool active);
  float stepsPerMillimeter_() const;

  bool enabled_ = false;
  bool pulseHigh_ = false;
  uint32_t lastUpdateUs_ = 0;
  uint32_t nextStepUs_ = 0;
  uint32_t pulseEndUs_ = 0;
  float targetSpeedMmS_ = 0.0f;
  float currentSpeedMmS_ = 0.0f;
};
