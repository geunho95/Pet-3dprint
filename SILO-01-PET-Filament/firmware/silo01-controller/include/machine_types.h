#pragma once

#include <Arduino.h>

enum class FaultCode : uint8_t {
  None = 0,
  SensorDisconnected,
  OverTemperature,
  ThermalRunaway,
  TemperatureRiseWhileOff,
  EmergencyStop
};

struct MachineSettings {
  float targetTemperatureC = 0.0f;
  float targetPullSpeedMmS = 0.0f;
  uint8_t fanPwm = 0;
  bool processEnabled = false;
  bool csvLoggingEnabled = true;
};

struct MachineTelemetry {
  uint32_t timestampMs = 0;
  float measuredTemperatureC = NAN;
  float targetTemperatureC = 0.0f;
  uint8_t heaterPwm = 0;
  float actualPullSpeedMmS = 0.0f;
  float targetPullSpeedMmS = 0.0f;
  uint8_t fanPwm = 0;
  bool sensorHealthy = false;
  bool processEnabled = false;
  FaultCode faultCode = FaultCode::None;
};

inline const char* faultCodeToString(FaultCode code) {
  switch (code) {
    case FaultCode::None:
      return "none";
    case FaultCode::SensorDisconnected:
      return "sensor_disconnected";
    case FaultCode::OverTemperature:
      return "over_temperature";
    case FaultCode::ThermalRunaway:
      return "thermal_runaway";
    case FaultCode::TemperatureRiseWhileOff:
      return "temperature_rise_while_off";
    case FaultCode::EmergencyStop:
      return "emergency_stop";
    default:
      return "unknown";
  }
}
