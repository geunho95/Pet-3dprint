#include "safety.h"

#include <math.h>

#include "config.h"

void SafetyController::begin() {
  if (config::kUseEmergencyStop) {
    pinMode(config::kEmergencyStopPin, INPUT_PULLUP);
  }
}

void SafetyController::update(uint32_t nowMs, float measuredTemperatureC, float targetTemperatureC,
                              uint8_t heaterPwm, bool sensorHealthy) {
  if (latchedFault_ != FaultCode::None) {
    return;
  }

  if (emergencyStopActive_()) {
    latchFault_(FaultCode::EmergencyStop);
    return;
  }

  if (!sensorHealthy || !isfinite(measuredTemperatureC)) {
    latchFault_(FaultCode::SensorDisconnected);
    return;
  }

  if (measuredTemperatureC >= config::kAbsoluteMaxTempC) {
    latchFault_(FaultCode::OverTemperature);
    return;
  }

  if (targetTemperatureC >= config::kMinTargetTempC &&
      measuredTemperatureC > (targetTemperatureC + config::kOverTargetMarginC)) {
    latchFault_(FaultCode::OverTemperature);
    return;
  }

  if (targetTemperatureC >= config::kMinTargetTempC &&
      heaterPwm >= config::kRunawayHeaterThreshold) {
    if (!runawayWindowActive_) {
      runawayWindowActive_ = true;
      runawayStartMs_ = nowMs;
      runawayStartTempC_ = measuredTemperatureC;
    } else if ((nowMs - runawayStartMs_) >= config::kThermalRunawayWindowMs &&
               measuredTemperatureC < (runawayStartTempC_ + config::kThermalRunawayMinRiseC)) {
      latchFault_(FaultCode::ThermalRunaway);
      return;
    }

    if (measuredTemperatureC >= (targetTemperatureC - 10.0f) ||
        measuredTemperatureC >= (runawayStartTempC_ + config::kThermalRunawayMinRiseC)) {
      runawayWindowActive_ = false;
    }
  } else {
    runawayWindowActive_ = false;
  }

  if (heaterPwm == 0) {
    if (!heaterOffWindowActive_) {
      heaterOffWindowActive_ = true;
      heaterOffStartMs_ = nowMs;
      heaterOffStartTempC_ = measuredTemperatureC;
    } else if ((nowMs - heaterOffStartMs_) >= config::kUnexpectedRiseWindowMs &&
               measuredTemperatureC > (heaterOffStartTempC_ + config::kTempRiseWhileOffC)) {
      latchFault_(FaultCode::TemperatureRiseWhileOff);
    }
  } else {
    heaterOffWindowActive_ = false;
  }
}

void SafetyController::clearFault() {
  if (emergencyStopActive_()) {
    return;
  }

  latchedFault_ = FaultCode::None;
  runawayWindowActive_ = false;
  heaterOffWindowActive_ = false;
}

bool SafetyController::hasFault() const { return latchedFault_ != FaultCode::None; }

FaultCode SafetyController::faultCode() const { return latchedFault_; }

const char* SafetyController::faultName() const { return faultCodeToString(latchedFault_); }

bool SafetyController::emergencyStopActive_() const {
  if (!config::kUseEmergencyStop) {
    return false;
  }

  const bool rawState = digitalRead(config::kEmergencyStopPin) == HIGH;
  return config::kEmergencyStopActiveLow ? !rawState : rawState;
}

void SafetyController::latchFault_(FaultCode code) { latchedFault_ = code; }
