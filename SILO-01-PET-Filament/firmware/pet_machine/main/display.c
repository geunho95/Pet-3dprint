#include "display.h"

#include <string.h>
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_vendor.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lvgl_port.h"
#include "esp_log.h"
#include "lvgl.h"
#include "widgets/gif/lv_gif.h"
#include "draw/lv_image_dsc.h"

static const char *TAG = "display";

// ─── GIF 데이터 ────────────────────────────────────────
extern const uint8_t animation_gif_start[] asm("_binary_animation_gif_start");
extern const uint8_t animation_gif_end[]   asm("_binary_animation_gif_end");
static lv_image_dsc_t s_gif_dsc;

// ─── LCD 핀 (Waveshare ESP32-C6-LCD-1.47 온보드) ──────
#define LCD_MOSI     6
#define LCD_SCLK     7
#define LCD_CS      14
#define LCD_DC      15
#define LCD_RST     21
#define LCD_BL      22
#define LCD_H_RES  172
#define LCD_V_RES  320
#define LCD_SPI_HOST SPI2_HOST

// ─── LVGL 위젯 ────────────────────────────────────────
static lv_obj_t *g_lbl_rpm     = NULL;
static lv_obj_t *g_lbl_status  = NULL;
static lv_obj_t *g_lbl_temp    = NULL;
static lv_obj_t *g_lbl_heater  = NULL;
static lv_obj_t *g_lbl_meters  = NULL;
static lv_obj_t *g_lbl_uptime  = NULL;
static lv_obj_t *g_lbl_limit   = NULL;

// ─── 백라이트 ─────────────────────────────────────────
static void backlight_init(void)
{
    ledc_timer_config_t t = {
        .speed_mode = LEDC_LOW_SPEED_MODE, .timer_num = LEDC_TIMER_1,
        .duty_resolution = LEDC_TIMER_8_BIT, .freq_hz = 1000,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&t));
    ledc_channel_config_t ch = {
        .gpio_num = LCD_BL, .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_1, .timer_sel = LEDC_TIMER_1,
        .duty = 200, .hpoint = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ch));
}

// ─── UI 구성 ──────────────────────────────────────────
static void ui_build(lv_display_t *disp)
{
    lv_obj_t *scr = lv_display_get_screen_active(disp);
    lv_obj_set_style_bg_color(scr, lv_color_black(), 0);

    // ── 타이틀 ──
    lv_obj_t *lbl_title = lv_label_create(scr);
    lv_label_set_text(lbl_title, "PET to Filament");
    lv_obj_set_style_text_color(lbl_title, lv_color_white(), 0);
    lv_obj_set_style_text_font(lbl_title, &lv_font_montserrat_16, 0);
    lv_obj_align(lbl_title, LV_ALIGN_TOP_MID, 0, 6);

    // ── div1 ──
    lv_obj_t *line1 = lv_obj_create(scr);
    lv_obj_set_size(line1, 152, 2);
    lv_obj_set_style_bg_color(line1, lv_color_make(60, 60, 60), 0);
    lv_obj_set_style_border_width(line1, 0, 0);
    lv_obj_align(line1, LV_ALIGN_TOP_MID, 0, 28);

    // ── MOTOR 섹션 ──
    lv_obj_t *lbl_m = lv_label_create(scr);
    lv_label_set_text(lbl_m, "MOTOR");
    lv_obj_set_style_text_color(lbl_m, lv_color_make(120, 120, 120), 0);
    lv_obj_set_style_text_font(lbl_m, &lv_font_montserrat_14, 0);
    lv_obj_align(lbl_m, LV_ALIGN_TOP_MID, 0, 35);

    g_lbl_rpm = lv_label_create(scr);
    lv_label_set_text(g_lbl_rpm, "--.- RPM");
    lv_obj_set_style_text_color(g_lbl_rpm, lv_color_white(), 0);
    lv_obj_set_style_text_font(g_lbl_rpm, &lv_font_montserrat_28, 0);
    lv_obj_align(g_lbl_rpm, LV_ALIGN_TOP_MID, 0, 54);

    g_lbl_status = lv_label_create(scr);
    lv_label_set_text(g_lbl_status, "STOP");
    lv_obj_set_style_text_color(g_lbl_status, lv_color_make(180, 180, 0), 0);
    lv_obj_set_style_text_font(g_lbl_status, &lv_font_montserrat_16, 0);
    lv_obj_align(g_lbl_status, LV_ALIGN_TOP_MID, 0, 91);

    // ── div2 ──
    lv_obj_t *line2 = lv_obj_create(scr);
    lv_obj_set_size(line2, 152, 2);
    lv_obj_set_style_bg_color(line2, lv_color_make(60, 60, 60), 0);
    lv_obj_set_style_border_width(line2, 0, 0);
    lv_obj_align(line2, LV_ALIGN_TOP_MID, 0, 114);

    // ── TEMP 섹션 ──
    lv_obj_t *lbl_t = lv_label_create(scr);
    lv_label_set_text(lbl_t, "TEMP");
    lv_obj_set_style_text_color(lbl_t, lv_color_make(120, 120, 120), 0);
    lv_obj_set_style_text_font(lbl_t, &lv_font_montserrat_14, 0);
    lv_obj_align(lbl_t, LV_ALIGN_TOP_MID, 0, 120);

    g_lbl_temp = lv_label_create(scr);
    lv_label_set_text(g_lbl_temp, "--.- C");
    lv_obj_set_style_text_color(g_lbl_temp, lv_color_white(), 0);
    lv_obj_set_style_text_font(g_lbl_temp, &lv_font_montserrat_28, 0);
    lv_obj_align(g_lbl_temp, LV_ALIGN_TOP_MID, 0, 138);

    g_lbl_heater = lv_label_create(scr);
    lv_label_set_text(g_lbl_heater, "HEATER OFF");
    lv_obj_set_style_text_color(g_lbl_heater, lv_color_make(120, 120, 120), 0);
    lv_obj_set_style_text_font(g_lbl_heater, &lv_font_montserrat_16, 0);
    lv_obj_align(g_lbl_heater, LV_ALIGN_TOP_MID, 0, 175);

    // ── div3 ──
    lv_obj_t *line3 = lv_obj_create(scr);
    lv_obj_set_size(line3, 152, 2);
    lv_obj_set_style_bg_color(line3, lv_color_make(60, 60, 60), 0);
    lv_obj_set_style_border_width(line3, 0, 0);
    lv_obj_align(line3, LV_ALIGN_TOP_MID, 0, 200);

    // ── 결과물 섹션 (가운데 정렬) ──
    g_lbl_meters = lv_label_create(scr);
    lv_label_set_text(g_lbl_meters, "0.0 m");
    lv_obj_set_style_text_color(g_lbl_meters, lv_color_make(100, 200, 255), 0);
    lv_obj_set_style_text_font(g_lbl_meters, &lv_font_montserrat_20, 0);
    lv_obj_align(g_lbl_meters, LV_ALIGN_TOP_MID, 0, 208);

    g_lbl_uptime = lv_label_create(scr);
    lv_label_set_text(g_lbl_uptime, "00:00:00");
    lv_obj_set_style_text_color(g_lbl_uptime, lv_color_make(120, 120, 120), 0);
    lv_obj_set_style_text_font(g_lbl_uptime, &lv_font_montserrat_14, 0);
    lv_obj_align(g_lbl_uptime, LV_ALIGN_TOP_MID, 0, 236);

    // 리밋 경고 — 평소엔 숨김
    g_lbl_limit = lv_label_create(scr);
    lv_label_set_text(g_lbl_limit, "BOTTLE EMPTY");
    lv_obj_set_style_text_color(g_lbl_limit, lv_color_make(255, 60, 60), 0);
    lv_obj_set_style_text_font(g_lbl_limit, &lv_font_montserrat_14, 0);
    lv_obj_align(g_lbl_limit, LV_ALIGN_TOP_MID, 0, 258);
    lv_obj_add_flag(g_lbl_limit, LV_OBJ_FLAG_HIDDEN);

    // ── GIF (하단 오른쪽) — RGB565로 프레임버퍼 절약 ──
    lv_obj_t *gif = lv_gif_create(scr);
    lv_gif_set_color_format(gif, LV_COLOR_FORMAT_RGB565);
    lv_gif_set_src(gif, &s_gif_dsc);
    lv_obj_align(gif, LV_ALIGN_BOTTOM_RIGHT, 0, 0);
}

// ─── 공개 API ─────────────────────────────────────────
void display_init(void)
{
    // GIF 디스크립터 초기화 (lv_gif_set_src은 lv_image_dsc_t 포인터 필요)
    memset(&s_gif_dsc, 0, sizeof(s_gif_dsc));
    s_gif_dsc.header.magic  = LV_IMAGE_HEADER_MAGIC;
    s_gif_dsc.header.cf     = LV_COLOR_FORMAT_RAW;
    s_gif_dsc.header.w      = 80;
    s_gif_dsc.header.h      = 80;
    s_gif_dsc.data_size     = (uint32_t)(animation_gif_end - animation_gif_start);
    s_gif_dsc.data          = animation_gif_start;

    spi_bus_config_t buscfg = {
        .mosi_io_num = LCD_MOSI, .miso_io_num = -1, .sclk_io_num = LCD_SCLK,
        .quadwp_io_num = -1, .quadhd_io_num = -1,
        .max_transfer_sz = LCD_H_RES * LCD_V_RES * 2,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(LCD_SPI_HOST, &buscfg, SPI_DMA_CH_AUTO));

    esp_lcd_panel_io_handle_t io_handle = NULL;
    esp_lcd_panel_io_spi_config_t io_cfg = {
        .dc_gpio_num = LCD_DC, .cs_gpio_num = LCD_CS,
        .pclk_hz = 40 * 1000 * 1000, .lcd_cmd_bits = 8, .lcd_param_bits = 8,
        .spi_mode = 0, .trans_queue_depth = 10,
    };
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi(
        (esp_lcd_spi_bus_handle_t)LCD_SPI_HOST, &io_cfg, &io_handle));

    esp_lcd_panel_handle_t panel_handle = NULL;
    esp_lcd_panel_dev_config_t panel_cfg = {
        .reset_gpio_num = LCD_RST, .rgb_endian = LCD_RGB_ENDIAN_RGB,
        .bits_per_pixel = 16,
    };
    ESP_ERROR_CHECK(esp_lcd_new_panel_st7789(io_handle, &panel_cfg, &panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_reset(panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_init(panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_invert_color(panel_handle, true));
    ESP_ERROR_CHECK(esp_lcd_panel_set_gap(panel_handle, 34, 0));
    ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel_handle, true));
    backlight_init();

    const lvgl_port_cfg_t lvgl_cfg = ESP_LVGL_PORT_INIT_CONFIG();
    ESP_ERROR_CHECK(lvgl_port_init(&lvgl_cfg));
    const lvgl_port_display_cfg_t disp_cfg = {
        .io_handle = io_handle, .panel_handle = panel_handle,
        .buffer_size = LCD_H_RES * LCD_V_RES / 2, .double_buffer = true,
        .hres = LCD_H_RES, .vres = LCD_V_RES, .monochrome = false,
        .rotation = { .mirror_x = true, .mirror_y = true },
        .flags = { .buff_dma = true, .swap_bytes = true },
    };
    lv_display_t *disp = lvgl_port_add_disp(&disp_cfg);

    if (lvgl_port_lock(0)) {
        ui_build(disp);
        lvgl_port_unlock();
    }

    ESP_LOGI(TAG, "LCD 초기화 완료 (%dx%d)", LCD_H_RES, LCD_V_RES);
}

void display_update(float rpm, bool motor_running, float temp_c, bool heater_on,
                    float meters, uint32_t uptime_sec, bool limit_triggered)
{
    if (!lvgl_port_lock(pdMS_TO_TICKS(20))) return;

    char buf[32];

    if (g_lbl_rpm) {
        snprintf(buf, sizeof(buf), "%.1f RPM", rpm);
        lv_label_set_text(g_lbl_rpm, buf);
    }

    if (g_lbl_status) {
        if (motor_running) {
            lv_label_set_text(g_lbl_status, "RUNNING");
            lv_obj_set_style_text_color(g_lbl_status, lv_color_make(0, 220, 80), 0);
        } else {
            lv_label_set_text(g_lbl_status, "STOP");
            lv_obj_set_style_text_color(g_lbl_status, lv_color_make(180, 180, 0), 0);
        }
    }

    if (g_lbl_temp) {
        if (temp_c > 0.0f) {
            snprintf(buf, sizeof(buf), "%.1f C", temp_c);
            lv_label_set_text(g_lbl_temp, buf);
        } else {
            lv_label_set_text(g_lbl_temp, "--.- C");
        }
    }

    if (g_lbl_heater) {
        if (heater_on) {
            lv_label_set_text(g_lbl_heater, "HEATER ON");
            lv_obj_set_style_text_color(g_lbl_heater, lv_color_make(255, 100, 30), 0);
        } else {
            lv_label_set_text(g_lbl_heater, "HEATER OFF");
            lv_obj_set_style_text_color(g_lbl_heater, lv_color_make(120, 120, 120), 0);
        }
    }

    if (g_lbl_meters) {
        snprintf(buf, sizeof(buf), "%.1f m", meters);
        lv_label_set_text(g_lbl_meters, buf);
    }

    if (g_lbl_uptime) {
        uint32_t h = uptime_sec / 3600;
        uint32_t m = (uptime_sec % 3600) / 60;
        uint32_t s = uptime_sec % 60;
        snprintf(buf, sizeof(buf), "%02lu:%02lu:%02lu",
                 (unsigned long)h, (unsigned long)m, (unsigned long)s);
        lv_label_set_text(g_lbl_uptime, buf);
    }

    if (g_lbl_limit) {
        if (limit_triggered)
            lv_obj_clear_flag(g_lbl_limit, LV_OBJ_FLAG_HIDDEN);
        else
            lv_obj_add_flag(g_lbl_limit, LV_OBJ_FLAG_HIDDEN);
    }

    lvgl_port_unlock();
}
