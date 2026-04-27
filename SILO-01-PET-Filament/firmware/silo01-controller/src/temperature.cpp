#include "temperature.h"

#include <math.h>

#include "config.h"

namespace {

float clampFloat(float value, float minValue, float maxValue) {
  if (value < minValue) {
    return minValue;
  }
  if (value > maxValue) {
    return maxValue;
  }
  return value;
}

}  // namespace

void TemperatureController::begin() {
  pinMode(config::kHeaterPin, OUTPUT);
  applyHeaterPwm_(0);
  lastSampleMs_ = millis() - config::kTemperatureSampleMs;

#if defined(ARDUINO_ARCH_ESP32)
  analogReadResolution(12);
#endif
}

void TemperatureController::update(uint32_t nowMs, float targetTemperatureC) {
  if ((nowMs - lastSampleMs_) < config::kTemperatureSampleMs) {
    return;
  }
  lastSampleMs_ = nowMs;

  measuredTemperatureC_ = readThermistorC_();
  sensorHealthy_ = isfinite(measuredTemperatureC_) && measuredTemperatureC_ > -20.0f &&
                   measuredTemperatureC_ < 400.0f;

  if (!sensorHealthy_ || forcedOff_ || targetTemperatureC < config::kMinTargetTempC) {
    integral_ = 0.0f;
    lastError_ = 0.0f;
    hasLastError_ = false;
    applyHeaterPwm_(0);
    return;
  }

  const float sampleSeconds = static_cast<float>(config::kTemperatureSampleMs) / 1000.0f;
  const float error = targetTemperatureC - measuredTemperatureC_;
  integral_ += error * sampleSeconds;
  integral_ = clampFloat(integral_, -config::kPidIntegralLimit, config::kPidIntegralLimit);

  float derivative = 0.0f;
  if (hasLastError_) {
    derivative = (error - lastError_) / sampleSeconds;
  }

  const float output = (config::kPidKp * error) + (config::kPidKi * integral_) +
                       (config::kPidKd * derivative);
  const uint8_t pwm =
      static_cast<uint8_t>(constrain(static_cast<int>(lroundf(output)), 0, config::kPwmMax));

  lastError_ = error;
  hasLastError_ = true;
  applyHeaterPwm_(pwm);
}

void TemperatureController::setForcedOff(bool forcedOff) {
  forcedOff_ = forcedOff;
  if (forcedOff_) {
    integral_ = 0.0f;
    lastError_ = 0.0f;
    hasLastError_ = false;
    applyHeaterPwm_(0);
  }
}

float TemperatureController::getMeasuredTemperatureC() const { return measuredTemperatureC_; }

uint8_t TemperatureController::getHeaterPwm() const { return heaterPwm_; }

bool TemperatureController::isSensorHealthy() const { return sensorHealthy_; }

float TemperatureController::readThermistorC_() const {
  const int raw = analogRead(config::kThermistorPin);
  if (raw <= 0 || raw >= config::kAdcMaxCount) {
    return NAN;
  }

  const float resistance = config::kSeriesResistorOhms *
                           (static_cast<float>(raw) /
                            static_cast<float>(config::kAdcMaxCount - raw));

  if (resistance <= 0.0f) {
    return NAN;
  }

  const float nominalTemperatureK = config::kThermistorNominalTempC + 273.15f;
  const float steinhart =
      (1.0f / nominalTemperatureK) +
      (logf(resistance / config::kThermistorNominalOhms) / config::kThermistorBeta);

  if (steinhart <= 0.0f) {
    return NAN;
  }

  return (1.0f / steinhart) - 273.15f;
}

void TemperatureController::applyHeaterPwm_(uint8_t pwm) {
  heaterPwm_ = pwm;
  analogWrite(config::kHeaterPin, heaterPwm_);
}
