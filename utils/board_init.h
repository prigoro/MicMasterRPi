#ifndef BOARD_INIT_H
#define BOARD_INIT_H

#include <linux/input.h> // Для input_event, EV_ABS, ABS_X и других макросов
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>

#include "../lvgl/lvgl.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

#include <rpi_ws281x/ws2811.h>

#ifdef __cplusplus
extern "C" {
#endif

// #define LED_COUNT 24 // Количество светодиодов
// #define LED_PIN 10 // Пин, к которому подключена лента (используйте GPIO18 для PWM)
// #define LED_FREQ 800000                 // Частота сигнала PWM
// #define LED_DMA 10                      // DMA канал (можно оставить 10)
// #define LED_BRIGHTNESS 255              // Яркость светодиодов (0-255)
// #define LED_STRIP_TYPE WS2811_STRIP_GRB // Тип светодиодов (WS2812 обычно GRB)



static const char * getenv_default(const char * name, const char * dflt);
void lv_linux_disp_init(void);
void lv_linux_touch_init(void);
void touchpad_read(lv_indev_t * indev, lv_indev_data_t * data);

// void led_start();
// void set_led_color(int index, uint8_t red, uint8_t green, uint8_t blue);
// void show();
// void fill_led(uint8_t red, uint8_t green, uint8_t blue);

#ifdef __cplusplus
}
#endif

#endif /*BOARD_INIT_H*/