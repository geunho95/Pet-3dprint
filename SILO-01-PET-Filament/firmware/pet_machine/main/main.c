#include <stdio.h>
#include <math.h>

#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "motor.h"
#include "display.h"

static const char *TAG = "silo01";

// ─── 리밋 스위치 ───────────────────────────────────────
// GPIO18: 장력 감지. pull-up 내장. 스트립 소진 시 열림 → HIGH.
#define LIMIT_SW_GPIO          18
#define LIMIT_SW_TRIGGERED      0   // strip 소진 = GPIO LOW (pull-up, 스위치 → GND)

// ─── 필라멘트 미터 계산 ────────────────────────────────
// 실제 풀러 휠 직경(mm)에 맞게 조정
#define PULL_WHEEL_MM       10.0f

// 500ms 주기 1틱당 누적 미터: rpm/60 * π*D * 0.5s
#define METERS_PER_TICK(rpm) \
    ((rpm) / 60.0f * (float)M_PI * (PULL_WHEEL_MM / 1000.0f) * 0.5f)

static const struct {
    uint32_t steps_per_sec;
    const char *label;
} kSpeeds[] = {
    {533,  "LOW   10 RPM"},
    {1600, "MID   30 RPM"},
    {3200, "HIGH  60 RPM"},
};

void app_main(void) {
    ESP_LOGI(TAG, "SILO-01 boot");
    display_init();
    motor_init();

    // 리밋 스위치 GPIO 초기화
    gpio_config_t sw_cfg = {
        .pin_bit_mask  = (1ULL << LIMIT_SW_GPIO),
        .mode          = GPIO_MODE_INPUT,
        .pull_up_en    = GPIO_PULLUP_ENABLE,
        .pull_down_en  = GPIO_PULLDOWN_DISABLE,
        .intr_type     = GPIO_INTR_DISABLE,
    };
    gpio_config(&sw_cfg);

    float   g_meters          = 0.0f;
    bool    g_limit_triggered = false;
    int     idx               = 0;
    const int n = sizeof(kSpeeds) / sizeof(kSpeeds[0]);

    while (1) {
        // ── 리밋 스위치 체크 ──
        if (gpio_get_level(LIMIT_SW_GPIO) == LIMIT_SW_TRIGGERED) {
            if (!g_limit_triggered) {
                ESP_LOGW(TAG, "리밋 스위치 트리거 — 페트병 소진, 모터 정지");
                motor_stop();
                g_limit_triggered = true;
            }
            uint32_t uptime = (uint32_t)(esp_timer_get_time() / 1000000ULL);
            display_update(0.0f, false, 0.0f, false, g_meters, uptime, true);
            vTaskDelay(pdMS_TO_TICKS(500));
            continue;
        }

        ESP_LOGI(TAG, "target -> %s (%lu steps/s)",
                 kSpeeds[idx].label, (unsigned long)kSpeeds[idx].steps_per_sec);
        motor_set_speed(kSpeeds[idx].steps_per_sec);

        for (int t = 0; t < 10; t++) {
            vTaskDelay(pdMS_TO_TICKS(500));

            if (gpio_get_level(LIMIT_SW_GPIO) == LIMIT_SW_TRIGGERED) {
                ESP_LOGW(TAG, "리밋 스위치 트리거 — 모터 정지");
                motor_stop();
                g_limit_triggered = true;
                break;
            }

            float    rpm     = motor_get_rpm();
            bool     running = motor_is_running();
            uint32_t uptime  = (uint32_t)(esp_timer_get_time() / 1000000ULL);

            if (running)
                g_meters += METERS_PER_TICK(rpm);

            ESP_LOGI(TAG, "  now %.0f steps/s  %.2f RPM  %.3f m total",
                     motor_get_current_steps_per_sec(), rpm, g_meters);
            display_update(rpm, running, 0.0f, false, g_meters, uptime, false);
        }

        if (g_limit_triggered) continue;

        idx = (idx + 1) % n;
        if (idx == 0) {
            ESP_LOGI(TAG, "target -> STOP");
            motor_stop();

            // 실제로 8 RPM 아래로 내려갈 때까지 대기 (최대 15s)
            for (int t = 0; t < 30; t++) {
                vTaskDelay(pdMS_TO_TICKS(500));
                uint32_t uptime = (uint32_t)(esp_timer_get_time() / 1000000ULL);
                display_update(motor_get_rpm(), motor_is_running(), 0.0f, false,
                               g_meters, uptime, false);
                if (gpio_get_level(LIMIT_SW_GPIO) == LIMIT_SW_TRIGGERED) {
                    motor_stop();
                    g_limit_triggered = true;
                    break;
                }
                if (!motor_is_running()) break;
            }

            // 완전히 멈춘 후 2초 홀드
            for (int t = 0; t < 4 && !g_limit_triggered; t++) {
                vTaskDelay(pdMS_TO_TICKS(500));
                uint32_t uptime = (uint32_t)(esp_timer_get_time() / 1000000ULL);
                display_update(0.0f, false, 0.0f, false, g_meters, uptime, false);
                if (gpio_get_level(LIMIT_SW_GPIO) == LIMIT_SW_TRIGGERED) {
                    motor_stop();
                    g_limit_triggered = true;
                }
            }
        }
    }
}
