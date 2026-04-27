#include "motor.h"

#include <math.h>

#include "config.h"

namespace {

bool deadlineReached(uint32_t now, uint32_t deadline) {
  return static_cast<int32_t>(now - deadline) >= 0;
}

}  // namespace

void PullerMotor::begin() {
  pinMode(config::kPullerStepPin, OUTPUT);
  pinMode(config::kPullerDirPin, OUTPUT);
  pinMode(config::kPullerEnablePin, OUTPUT);

  digitalWrite(config::kPullerStepPin, LOW);
  digitalWrite(config::kPullerDirPin, HIGH);
  applyEnable_(false);
}

void PullerMotor::setEnabled(bool enabled) { enabled_ = enabled; }

void PullerMotor::setTargetSpeedMmS(float speedMmS) {
  targetSpeedMmS_ = constrain(speedMmS, -config::kMaxPullSpeedMmS, config::kMaxPullSpeedMmS);
}

void PullerMotor::update(uint32_t nowUs) {
  if (lastUpdateUs_ == 0) {
    lastUpdateUs_ = nowUs;
  }

  const float dt = static_cast<float>(nowUs - lastUpdateUs_) / 1000000.0f;
  lastUpdateUs_ = nowUs;

  const float desiredSpeed = enabled_ ? targetSpeedMmS_ : 0.0f;
  const float maxDelta = config::kPullerAccelerationMmS2 * dt;

  if (currentSpeedMmS_ < desiredSpeed) {
    currentSpeedMmS_ = min(currentSpeedMmS_ + maxDelta, desiredSpeed);
  } else if (currentSpeedMmS_ > desiredSpeed) {
    currentSpeedMmS_ = max(currentSpeedMmS_ - maxDelta, desiredSpeed);
  }

  const bool moving = fabsf(currentSpeedMmS_) > 0.001f;
  applyEnable_(enabled_ || moving);

  if (!moving) {
    if (pulseHigh_) {
      digitalWrite(config::kPullerStepPin, LOW);
      pulseHigh_ = false;
    }
    nextStepUs_ = nowUs;
    return;
  }

  digitalWrite(config::kPullerDirPin, currentSpeedMmS_ >= 0.0f ? HIGH : LOW);

  const float stepsPerSecond = fabsf(currentSpeedMmS_) * stepsPerMillimeter_();
  if (stepsPerSecond <= 0.0f) {
    return;
  }

  const uint32_t stepIntervalUs = max(
      static_cast<uint32_t>(1000000.0f / stepsPerSecond), config::kStepPulseWidthUs * 2UL);

  if (pulseHigh_ && deadlineReached(nowUs, pulseEndUs_)) {
    digitalWrite(config::kPullerStepPin, LOW);
    pulseHigh_ = false;
  }

  if (!pulseHigh_ && deadlineReached(nowUs, nextStepUs_)) {
    digitalWrite(config::kPullerStepPin, HIGH);
    pulseHigh_ = true;
    pulseEndUs_ = nowUs + config::kStepPulseWidthUs;
    nextStepUs_ = nowUs + stepIntervalUs;
  }
}

float PullerMotor::getActualSpeedMmS() const { return currentSpeedMmS_; }

void PullerMotor::applyEnable_(bool active) {
  const bool pinLevel = config::kPullerEnableActiveLow ? !active : active;
  digitalWrite(config::kPullerEnablePin, pinLevel ? HIGH : LOW);
}

float PullerMotor::stepsPerMillimeter_() const {
  const float stepsPerRevolution = config::kMotorStepsPerRevolution * config::kMotorMicrosteps;
  return stepsPerRevolution / (PI * config::kPullerRollerDiameterMm);
}
