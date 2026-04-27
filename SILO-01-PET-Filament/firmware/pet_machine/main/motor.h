#pragma once

#include <stdbool.h>
#include <stdint.h>

// DRV8825 STEP pulse on GPIO0. DIR hardwired HIGH, EN hardwired GND.
// 1/16 microstep → 3200 steps/rev.
// Acceleration ramp runs internally; speed changes are always gradual.

void motor_init(void);          // call once at boot
void motor_set_speed(uint32_t steps_per_sec);   // target; ramp handles transition
void motor_stop(void);          // decelerate to 0

bool motor_is_running(void);
float motor_get_rpm(void);
float motor_get_current_steps_per_sec(void);
