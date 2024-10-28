#ifndef MAIN_H
#define MAIN_H

#include <linux/input.h> // Для input_event, EV_ABS, ABS_X и других макросов
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <iostream>

#include "lvgl/lvgl.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <rpi_ws281x/ws2811.h>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <condition_variable>

// #include <bcm2835.h>
// #include <wiringPi.h>

#include "utils/board_init.h"
#include "gui/gui.h"

#ifdef __cplusplus
extern "C" {
#endif


// Объявление функции
void fill_led(uint8_t red, uint8_t green, uint8_t blue);
void fillLedThread(uint8_t red, uint8_t green, uint8_t blue);
void updateColor(uint8_t r, uint8_t g, uint8_t b);

#ifdef __cplusplus
}
#endif

#endif // MAIN_H