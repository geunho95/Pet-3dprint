#include "motor.h"

#include <math.h>

#include "driver/ledc.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define MOTOR_STEP_GPIO     0

#define LEDC_MODE           LEDC_LOW_SPEED_MODE
#define LEDC_TIMER          LEDC_TIMER_0
#define LEDC_CHANNEL        LEDC_CHANNEL_0
#define LEDC_RESOLUTION     LEDC_TIMER_10_BIT
#define LEDC_DUTY_50PCT     512

#define STEPS_PER_REV       3200    // 200 × 16 microsteps

// Ramp: update every 20ms, accelerate at 300 steps/s²
// 0 → 200 in ~0.7s, 0 → 800 in ~2.7s, 0 → 1600 in ~5.3s
#define RAMP_INTERVAL_MS    20
#define ACCEL_STEPS_S2      300.0f
#define MIN_RUN_FREQ        54.0f   // below this → treat as stopped (LEDC 10-bit limit)

static volatile float s_target_freq = 0.0f;
static float s_current_freq = 0.0f;

static void apply_freq(float freq) {
    if (freq < MIN_RUN_FREQ) {
        ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, 0);
        ledc_update_duty(LEDC_MODE, LEDC_CHANNEL);
        return;
    }
    ledc_set_freq(LEDC_MODE, LEDC_TIMER, (uint32_t)freq);
    ledc_set_duty(LEDC_MODE, LEDC_CHANNEL, LEDC_DUTY_50PCT);
    ledc_update_duty(LEDC_MODE, LEDC_CHANNEL);
}

static void ramp_task(void *arg) {
    const float dt = RAMP_INTERVAL_MS / 1000.0f;
    const float max_delta = ACCEL_STEPS_S2 * dt;   // steps/s per tick

    while (1) {
        float target = s_target_freq;

        if (s_current_freq < target) {
            s_current_freq = fminf(s_current_freq + max_delta, target);
        } else if (s_current_freq > target) {
            s_current_freq = fmaxf(s_current_freq - max_delta, target);
        }

        apply_freq(s_current_freq);
        vTaskDelay(pdMS_TO_TICKS(RAMP_INTERVAL_MS));
    }
}

void motor_init(void) {
    ledc_timer_config_t timer_cfg = {
        .speed_mode      = LEDC_MODE,
        .duty_resolution = LEDC_RESOLUTION,
        .timer_num       = LEDC_TIMER,
        .freq_hz         = 200,
        .clk_cfg         = LEDC_AUTO_CLK,
    };
    ledc_timer_config(&timer_cfg);

    ledc_channel_config_t ch_cfg = {
        .speed_mode = LEDC_MODE,
        .channel    = LEDC_CHANNEL,
        .timer_sel  = LEDC_TIMER,
        .intr_type  = LEDC_INTR_DISABLE,
        .gpio_num   = MOTOR_STEP_GPIO,
        .duty       = 0,
        .hpoint     = 0,
    };
    ledc_channel_config(&ch_cfg);

    xTaskCreate(ramp_task, "motor_ramp", 2048, NULL, 5, NULL);
}

void motor_set_speed(uint32_t steps_per_sec) {
    s_target_freq = (float)steps_per_sec;
}

void motor_stop(void) {
    s_target_freq = 0.0f;
}

bool motor_is_running(void) {
    return s_current_freq >= MIN_RUN_FREQ;
}

float motor_get_rpm(void) {
    return s_current_freq / STEPS_PER_REV * 60.0f;
}

float motor_get_current_steps_per_sec(void) {
    return s_current_freq;
}
