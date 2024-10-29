#ifndef LED_DRIVER_H
#define LED_DRIVER_H

#include <cmath>
#include <stdlib.h>
#include <stdio.h>
#include <ostream>
#include <iostream>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <condition_variable>

#include <../rpi_ws281x/ws2811.h>

#ifdef __cplusplus
extern "C" {
#endif

#define LED_COUNT 24 // Количество светодиодов
#define LED_PIN 10 // Пин, к которому подключена лента (используйте GPIO18 для PWM)
#define LED_FREQ 800000                 // Частота сигнала PWM
#define LED_DMA 10                      // DMA канал (можно оставить 10)
#define LED_BRIGHTNESS 100              // Яркость светодиодов (0-255)
#define LED_STRIP_TYPE WS2811_STRIP_GRB // Тип светодиодов (WS2812 обычно GRB)

#define LED_RANGE 360
#define LED_BRIGHTNES 100.0f

 
// std::atomic<uint8_t> red(0), green(10), blue(5);
// std::atomic<bool> led_run(true); // Флаг для управления потоком

void led_run();
void led_set_color(int index, uint8_t red, uint8_t green, uint8_t blue);
void led_refresh_thrd();
void led_fill_color(uint8_t r, uint8_t g, uint8_t b);
void led_stop_refresh();
void led_set_point(uint16_t point);
void led_spinner();
void led_spinner_run();
void led_spinner_stop();
void led_test();


#ifdef __cplusplus
}
#endif

#endif /*LED_DRIVER_H*/