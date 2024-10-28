#include <linux/input.h> // Для input_event, EV_ABS, ABS_X и других макросов
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>

#include "lvgl/lvgl.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <rpi_ws281x/ws2811.h>
// #include <bcm2835.h>
// #include <wiringPi.h>

#include "utils/board_init.h"
#include "gui/gui.h"

#ifdef __cplusplus
extern "C" {
#endif

#define LED_COUNT 24      // Количество светодиодов
#define LED_PIN 10        // Пин, к которому подключена лента (используйте GPIO18 для PWM)
#define LED_FREQ 800000   // Частота сигнала PWM
#define LED_DMA 10        // DMA канал (можно оставить 10)
#define LED_BRIGHTNESS 255 // Яркость светодиодов (0-255)
#define LED_STRIP_TYPE WS2811_STRIP_GRB // Тип светодиодов (WS2812 обычно GRB)

ws2811_t ledstring = {
    .freq = LED_FREQ,
    .dmanum = LED_DMA,
    .channel = {
        [0] = {
            .gpionum = LED_PIN,
            .invert = 0,
            .count = LED_COUNT,
            .strip_type = LED_STRIP_TYPE,
            .brightness = LED_BRIGHTNESS,
        },
    },
};

void set_led_color(int index, uint8_t red, uint8_t green, uint8_t blue) {
    // Устанавливаем цвет светодиода по индексу (0 до LED_COUNT - 1)
    if (index >= 0 && index < LED_COUNT) {
        ledstring.channel[0].leds[index] = (red << 16) | (green << 8) | blue;
    }
}

void show() {
    // Обновляем светодиоды, чтобы изменения вступили в силу
    ws2811_render(&ledstring);
}

extern void fill_led(uint8_t red, uint8_t green, uint8_t blue) {
   for (int i = 0; i < LED_COUNT; ++i) {
        set_led_color(i, red, green, blue);  // Красный цвет
    }
    show();
}

// --------------- Gui members ---------------
extern MessageBox gui_box_message;
extern ScreenMicsList gui_screen_MicsList;

int main(void)
{
    int result = system("sudo service lightdm stop");
    lv_init();

    lv_linux_disp_init();
    lv_linux_touch_init();

    gui_style_init();

    gui_screen_MicsList.Open();

    gui_box_message.Open("WELCOME", "This is the MicMaster system!"); //sdf1sdf

        if (ws2811_init(&ledstring) != WS2811_SUCCESS) {
        // std::cerr << "Failed to initialize LED strip" << std::endl;
        return 1;
    }

        fill_led(0, 10, 10); 

    /*Handle LVGL tasks*/
    while(1) {
        lv_timer_handler();
        usleep(5000);
    }

    return 0;
}

#ifdef __cplusplus
}
#endif
