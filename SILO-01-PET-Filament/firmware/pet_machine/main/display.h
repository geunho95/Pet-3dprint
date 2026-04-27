#pragma once

#include <stdbool.h>
#include <stdint.h>

// ST7789 1.47" onboard LCD (172×320).
// Call display_init() once at boot (before tasks start).
// Call display_update() from any task — handles LVGL locking internally.

void display_init(void);
void display_update(float rpm, bool motor_running, float temp_c, bool heater_on,
                    float meters, uint32_t uptime_sec, bool limit_triggered);
