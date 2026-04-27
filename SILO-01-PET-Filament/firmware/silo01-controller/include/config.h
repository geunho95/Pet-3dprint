#pragma once

#include <Arduino.h>

namespace config {

constexpr unsigned long kSerialBaud = 115200;
constexpr uint8_t kPwmMax = 255;

#if defined(ARDUINO_ARCH_ESP32)
constexpr uint8_t kHeaterPin = 25;
constexpr uint8_t kThermistorPin = 34;
constexpr uint8_t kPullerStepPin = 26;
constexpr uint8_t kPullerDirPin = 27;
constexpr uint8_t kPullerEnablePin = 14;
constexpr uint8_t kFanPin = 33;
constexpr uint8_t kEmergencyStopPin = 32;
constexpr uint16_t kAdcMaxCount = 4095;
#else
constexpr uint8_t kHeaterPin = 3;
constexpr uint8_t kThermistorPin = A0;
constexpr uint8_t kPullerStepPin = 2;
constexpr uint8_t kPullerDirPin = 4;
constexpr uint8_t kPullerEnablePin = 7;
constexpr uint8_t kFanPin = 5;
constexpr uint8_t kEmergencyStopPin = A1;
constexpr uint16_t kAdcMaxCount = 1023;
#endif

constexpr bool kPullerEnableActiveLow = true;
constexpr bool kUseEmergencyStop = false;
constexpr bool kEmergencyStopActiveLow = true;

// Assumes a divider with the fixed resistor to Vcc and the NTC to GND.
constexpr float kThermistorNominalOhms = 100000.0f;
constexpr float kSeriesResistorOhms = 100000.0f;
constexpr float kThermistorBeta = 3950.0f;
constexpr float kThermistorNominalTempC = 25.0f;

constexpr uint32_t kTemperatureSampleMs = 100;
constexpr float kMinTargetTempC = 40.0f;
constexpr float kAbsoluteMaxTempC = 285.0f;
constexpr float kOverTargetMarginC = 30.0f;

constexpr float kPidKp = 10.0f;
constexpr float kPidKi = 0.35f;
constexpr float kPidKd = 45.0f;
constexpr float kPidIntegralLimit = 400.0f;

constexpr uint8_t kRunawayHeaterThreshold = 180;
constexpr uint32_t kThermalRunawayWindowMs = 15000;
constexpr float kThermalRunawayMinRiseC = 5.0f;
constexpr uint32_t kUnexpectedRiseWindowMs = 20000;
constexpr float kTempRiseWhileOffC = 12.0f;

constexpr float kDefaultTargetTempC = 0.0f;
constexpr float kDefaultPullSpeedMmS = 0.0f;
constexpr uint8_t kDefaultFanPwm = 0;

constexpr float kMotorStepsPerRevolution = 200.0f;
constexpr float kMotorMicrosteps = 16.0f;
constexpr float kPullerRollerDiameterMm = 11.0f;
constexpr float kMaxPullSpeedMmS = 12.0f;
constexpr float kPullerAccelerationMmS2 = 25.0f;
constexpr uint32_t kStepPulseWidthUs = 4;

constexpr uint32_t kCsvIntervalMs = 500;

}  // namespace config
