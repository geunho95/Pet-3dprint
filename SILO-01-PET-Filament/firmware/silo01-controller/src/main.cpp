#include <Arduino.h>

#include "config.h"
#include "machine_types.h"
#include "motor.h"
#include "safety.h"
#include "serial_commands.h"
#include "temperature.h"

namespace {

MachineSettings settings = {
    config::kDefaultTargetTempC,
    config::kDefaultPullSpeedMmS,
    config::kDefaultFanPwm,
    false,
    true,
};

MachineTelemetry telemetry;
TemperatureController temperatureController;
PullerMotor pullerMotor;
SafetyController safetyController;
SerialCommandProcessor commandProcessor;

uint32_t lastCsvMs = 0;
bool csvHeaderPrinted = false;

void applyFanPwm() { analogWrite(config::kFanPin, settings.fanPwm); }

void refreshTelemetry(uint32_t nowMs) {
  telemetry.timestampMs = nowMs;
  telemetry.measuredTemperatureC = temperatureController.getMeasuredTemperatureC();
  telemetry.targetTemperatureC = settings.targetTemperatureC;
  telemetry.heaterPwm = temperatureController.getHeaterPwm();
  telemetry.actualPullSpeedMmS = pullerMotor.getActualSpeedMmS();
  telemetry.targetPullSpeedMmS = settings.targetPullSpeedMmS;
  telemetry.fanPwm = settings.fanPwm;
  telemetry.sensorHealthy = temperatureController.isSensorHealthy();
  telemetry.processEnabled = settings.processEnabled;
  telemetry.faultCode = safetyController.faultCode();
}

void printCsvHeaderIfNeeded() {
  if (csvHeaderPrinted) {
    return;
  }

  Serial.println(
      F("ms,temp_c,target_temp_c,heater_pwm,pull_speed_mm_s,target_pull_speed_mm_s,fan_pwm,"
        "process_enabled,sensor_ok,fault"));
  csvHeaderPrinted = true;
}

void logCsvIfDue(uint32_t nowMs) {
  if (!settings.csvLoggingEnabled) {
    return;
  }

  if ((nowMs - lastCsvMs) < config::kCsvIntervalMs) {
    return;
  }

  lastCsvMs = nowMs;
  printCsvHeaderIfNeeded();

  Serial.print(telemetry.timestampMs);
  Serial.print(',');
  Serial.print(telemetry.measuredTemperatureC, 2);
  Serial.print(',');
  Serial.print(telemetry.targetTemperatureC, 2);
  Serial.print(',');
  Serial.print(telemetry.heaterPwm);
  Serial.print(',');
  Serial.print(telemetry.actualPullSpeedMmS, 3);
  Serial.print(',');
  Serial.print(telemetry.targetPullSpeedMmS, 3);
  Serial.print(',');
  Serial.print(telemetry.fanPwm);
  Serial.print(',');
  Serial.print(telemetry.processEnabled ? 1 : 0);
  Serial.print(',');
  Serial.print(telemetry.sensorHealthy ? 1 : 0);
  Serial.print(',');
  Serial.println(faultCodeToString(telemetry.faultCode));
}

}  // namespace

void setup() {
  pinMode(config::kFanPin, OUTPUT);
  applyFanPwm();

  Serial.begin(config::kSerialBaud);
  delay(200);

  temperatureController.begin();
  pullerMotor.begin();
  safetyController.begin();
  commandProcessor.begin(Serial);

  Serial.println(F("SILO-01 controller boot"));
}

void loop() {
  const uint32_t nowMs = millis();
  const uint32_t nowUs = micros();

  refreshTelemetry(nowMs);
  commandProcessor.update(settings, telemetry, safetyController);

  temperatureController.setForcedOff(safetyController.hasFault());
  temperatureController.update(nowMs, settings.targetTemperatureC);

  safetyController.update(nowMs, temperatureController.getMeasuredTemperatureC(),
                          settings.targetTemperatureC, temperatureController.getHeaterPwm(),
                          temperatureController.isSensorHealthy());

  if (safetyController.hasFault()) {
    settings.processEnabled = false;
  }

  temperatureController.setForcedOff(safetyController.hasFault());
  pullerMotor.setEnabled(settings.processEnabled && !safetyController.hasFault());
  pullerMotor.setTargetSpeedMmS(settings.targetPullSpeedMmS);
  pullerMotor.update(nowUs);

  applyFanPwm();
  refreshTelemetry(nowMs);
  logCsvIfDue(nowMs);
}
