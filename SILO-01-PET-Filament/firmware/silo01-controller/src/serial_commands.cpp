#include "serial_commands.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"
#include "safety.h"

namespace {

void trimInPlace(char* text) {
  if (text == nullptr) {
    return;
  }

  size_t start = 0;
  const size_t length = strlen(text);
  while (start < length && isspace(static_cast<unsigned char>(text[start])) != 0) {
    ++start;
  }

  size_t end = length;
  while (end > start && isspace(static_cast<unsigned char>(text[end - 1])) != 0) {
    --end;
  }

  if (start > 0) {
    memmove(text, text + start, end - start);
  }
  text[end - start] = '\0';
}

bool equalsIgnoreCase(const char* lhs, const char* rhs) {
  if (lhs == nullptr || rhs == nullptr) {
    return false;
  }

  while (*lhs != '\0' && *rhs != '\0') {
    if (toupper(static_cast<unsigned char>(*lhs)) !=
        toupper(static_cast<unsigned char>(*rhs))) {
      return false;
    }
    ++lhs;
    ++rhs;
  }

  return *lhs == '\0' && *rhs == '\0';
}

}  // namespace

void SerialCommandProcessor::begin(Stream& serial) {
  serial_ = &serial;
  printHelp_();
}

void SerialCommandProcessor::update(MachineSettings& settings, const MachineTelemetry& telemetry,
                                    SafetyController& safety) {
  if (serial_ == nullptr) {
    return;
  }

  while (serial_->available() > 0) {
    const int value = serial_->read();
    if (value < 0) {
      break;
    }

    const char character = static_cast<char>(value);
    if (character == '\r') {
      continue;
    }

    if (character == '\n') {
      buffer_[length_] = '\0';
      if (length_ > 0) {
        handleLine_(buffer_, settings, telemetry, safety);
      }
      length_ = 0;
      continue;
    }

    if (length_ < (sizeof(buffer_) - 1)) {
      buffer_[length_++] = character;
    }
  }
}

void SerialCommandProcessor::handleLine_(char* line, MachineSettings& settings,
                                         const MachineTelemetry& telemetry,
                                         SafetyController& safety) {
  trimInPlace(line);
  if (line[0] == '\0') {
    return;
  }

  char* savePtr = nullptr;
  char* command = strtok_r(line, " \t", &savePtr);
  char* arg1 = strtok_r(nullptr, " \t", &savePtr);
  char* arg2 = strtok_r(nullptr, " \t", &savePtr);

  if (equalsIgnoreCase(command, "HELP")) {
    printHelp_();
    return;
  }

  if (equalsIgnoreCase(command, "STATUS")) {
    printStatus_(telemetry);
    return;
  }

  if (equalsIgnoreCase(command, "START")) {
    if (safety.hasFault()) {
      serial_->print(F("ERR fault="));
      serial_->println(safety.faultName());
      return;
    }
    settings.processEnabled = true;
    serial_->println(F("OK process=on"));
    return;
  }

  if (equalsIgnoreCase(command, "STOP")) {
    settings.processEnabled = false;
    serial_->println(F("OK process=off"));
    return;
  }

  if (equalsIgnoreCase(command, "CLEAR")) {
    settings.processEnabled = false;
    safety.clearFault();
    serial_->print(F("OK fault="));
    serial_->println(safety.faultName());
    return;
  }

  if (equalsIgnoreCase(command, "TEMP")) {
    if (arg1 == nullptr) {
      serial_->println(F("ERR usage: TEMP <celsius>"));
      return;
    }
    settings.targetTemperatureC = atof(arg1);
    serial_->print(F("OK target_temp_c="));
    serial_->println(settings.targetTemperatureC, 2);
    return;
  }

  if (equalsIgnoreCase(command, "SPEED")) {
    if (arg1 == nullptr) {
      serial_->println(F("ERR usage: SPEED <mm_per_s>"));
      return;
    }
    settings.targetPullSpeedMmS = atof(arg1);
    serial_->print(F("OK target_speed_mm_s="));
    serial_->println(settings.targetPullSpeedMmS, 3);
    return;
  }

  if (equalsIgnoreCase(command, "FAN")) {
    if (arg1 == nullptr) {
      serial_->println(F("ERR usage: FAN <0-255>"));
      return;
    }

    const long value = strtol(arg1, nullptr, 10);
    settings.fanPwm = static_cast<uint8_t>(constrain(static_cast<int>(value), 0, config::kPwmMax));
    serial_->print(F("OK fan_pwm="));
    serial_->println(settings.fanPwm);
    return;
  }

  if (equalsIgnoreCase(command, "CSV")) {
    bool enabled = settings.csvLoggingEnabled;
    if (arg1 == nullptr || !parseOnOff_(arg1, enabled)) {
      serial_->println(F("ERR usage: CSV <ON|OFF>"));
      return;
    }
    settings.csvLoggingEnabled = enabled;
    serial_->print(F("OK csv="));
    serial_->println(settings.csvLoggingEnabled ? F("on") : F("off"));
    return;
  }

  if (equalsIgnoreCase(command, "SET")) {
    if (arg1 == nullptr || arg2 == nullptr) {
      serial_->println(F("ERR usage: SET <TEMP|SPEED|FAN> <value>"));
      return;
    }

    char nestedLine[96];
    strncpy(nestedLine, arg1, sizeof(nestedLine) - 1);
    nestedLine[sizeof(nestedLine) - 1] = '\0';
    strncat(nestedLine, " ", sizeof(nestedLine) - strlen(nestedLine) - 1);
    strncat(nestedLine, arg2, sizeof(nestedLine) - strlen(nestedLine) - 1);
    handleLine_(nestedLine, settings, telemetry, safety);
    return;
  }

  serial_->println(F("ERR unknown command"));
}

void SerialCommandProcessor::printHelp_() const {
  if (serial_ == nullptr) {
    return;
  }

  serial_->println(F("Commands:"));
  serial_->println(F("  HELP"));
  serial_->println(F("  STATUS"));
  serial_->println(F("  TEMP <celsius>"));
  serial_->println(F("  SPEED <mm_per_s>"));
  serial_->println(F("  FAN <0-255>"));
  serial_->println(F("  START"));
  serial_->println(F("  STOP"));
  serial_->println(F("  CLEAR"));
  serial_->println(F("  CSV <ON|OFF>"));
}

void SerialCommandProcessor::printStatus_(const MachineTelemetry& telemetry) const {
  if (serial_ == nullptr) {
    return;
  }

  serial_->print(F("status temp_c="));
  serial_->print(telemetry.measuredTemperatureC, 2);
  serial_->print(F(" target_temp_c="));
  serial_->print(telemetry.targetTemperatureC, 2);
  serial_->print(F(" heater_pwm="));
  serial_->print(telemetry.heaterPwm);
  serial_->print(F(" speed_mm_s="));
  serial_->print(telemetry.actualPullSpeedMmS, 3);
  serial_->print(F(" target_speed_mm_s="));
  serial_->print(telemetry.targetPullSpeedMmS, 3);
  serial_->print(F(" fan_pwm="));
  serial_->print(telemetry.fanPwm);
  serial_->print(F(" process="));
  serial_->print(telemetry.processEnabled ? F("on") : F("off"));
  serial_->print(F(" sensor="));
  serial_->print(telemetry.sensorHealthy ? F("ok") : F("bad"));
  serial_->print(F(" fault="));
  serial_->println(faultCodeToString(telemetry.faultCode));
}

bool SerialCommandProcessor::parseOnOff_(const char* token, bool& value) const {
  if (equalsIgnoreCase(token, "ON")) {
    value = true;
    return true;
  }
  if (equalsIgnoreCase(token, "OFF")) {
    value = false;
    return true;
  }
  return false;
}
