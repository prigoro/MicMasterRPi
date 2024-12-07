#ifndef LED_DRIVER_H
#define LED_DRIVER_H

#include <cmath>
#include <stdlib.h>
#include <stdio.h>
#include <cstring>
#include <ostream>
#include <iostream>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <../main.h>

#include <../rpi_ws281x/ws2811.h>

#ifdef __cplusplus
extern "C" {
#endif

// #define LED_COUNT 24 // Количество светодиодов
// #define LED_PIN 10 // Пин, к которому подключена лента (используйте GPIO18 для PWM)
// #define LED_FREQ 800000                 // Частота сигнала PWM
// #define LED_DMA 10                      // DMA канал (можно оставить 10)
// #define LED_BRIGHTNESS 100              // Яркость светодиодов (0-100)
// #define LED_STRIP_TYPE WS2811_STRIP_GRB // Тип светодиодов (WS2812 обычно GRB)

// #define LED_RANGE 360
// #define LED_REFRESHING_MS 33
// #define LED_PULS_FRQ_HZ 1.0f
// #define LED_PULS_MIN_BR_PRC 50 // 0-100

// #define LED_MIN_BRIGHTNESS 20 // 0-100
// #define LED_MAX_BRIGHTNESS 100 // 0-100


extern int main_brightness;

void led_run();
void led_refresh_run();
void led_refresh_stop();
void led_refresh_once();
void led_set_brightness(int brightness);
int led_get_brightness();
void led_fill_color(uint32_t hexColor);

void led_set_point(uint16_t point, uint32_t hexColor_main, uint32_t hexColor_bg);
void led_spinner_run(uint32_t hexColor_main, uint32_t hexColor_bg);
void led_spinner_stop();
void led_pulsation_run(uint32_t hexColor = 0);
void led_pulsation_stop();

void led_test();

#ifdef __cplusplus
}
#endif

#endif /*LED_DRIVER_H*/