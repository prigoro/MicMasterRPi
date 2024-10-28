#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

// Переменные для хранения текущих значений RGB
std::atomic<uint8_t> red(0), green(10), blue(5);
std::atomic<bool> running(true); // Флаг для управления потоком
std::atomic<bool> lvglRunning(true);

#define LED_COUNT 24 // Количество светодиодов
#define LED_PIN 10 // Пин, к которому подключена лента (используйте GPIO18 для PWM)
#define LED_FREQ 800000                 // Частота сигнала PWM
#define LED_DMA 10                      // DMA канал (можно оставить 10)
#define LED_BRIGHTNESS 255              // Яркость светодиодов (0-255)
#define LED_STRIP_TYPE WS2811_STRIP_GRB // Тип светодиодов (WS2812 обычно GRB)

// LVGL

// Функция для запуска lv_timer_handler() с задержкой
void lvglTimerHandlerThread()
{
    std::thread([]() {
    std::cout << "[INFO] Starting LVGL timer handler thread." << std::endl;
    while(lvglRunning) {
        lv_timer_handler(); // Обработка событий LVGL
        usleep(5000);       // Задержка 5 мс
    }
    std::cout << "[INFO] LVGL timer handler thread stopped." << std::endl;
    }).detach();
}

// Функция для остановки потока
void stopLvglTimerHandler()
{
    lvglRunning = false;
}

// end LVGL

ws2811_t ledstring = {
    .freq   = LED_FREQ,
    .dmanum = LED_DMA,
    .channel =
        {
            [0] =
                {
                    .gpionum    = LED_PIN,
                    .invert     = 0,
                    .count      = LED_COUNT,
                    .strip_type = LED_STRIP_TYPE,
                    .brightness = LED_BRIGHTNESS,
                },
        },
};

void set_led_color(int index, uint8_t red, uint8_t green, uint8_t blue)
{
    // Устанавливаем цвет светодиода по индексу (0 до LED_COUNT - 1)
    if(index >= 0 && index < LED_COUNT) {
        ledstring.channel[0].leds[index] = (red << 16) | (green << 8) | blue;
    }
}

void show()
{
    // Обновляем светодиоды, чтобы изменения вступили в силу
    ws2811_render(&ledstring);
}

void fill_led(uint8_t red, uint8_t green, uint8_t blue)
{
    for(int i = 0; i < LED_COUNT; ++i) {
        set_led_color(i, red, green, blue); // Красный цвет
    }
    show();
}

void fillLedContinuous()
{
    std::thread([]() {
        while(running.load()) {
            // Считываем текущие значения RGB
            uint8_t r = red.load();
            uint8_t g = green.load();
            uint8_t b = blue.load();
            fill_led(r, g, b); // Выполняем функцию с текущими значениями
            std::this_thread::sleep_for(std::chrono::milliseconds(33)); // Задержка для 30 Гц
        }
    }).detach();
}

// Функция для обновления значений RGB
void updateColor(uint8_t r, uint8_t g, uint8_t b)
{
    red.store(r);
    green.store(g);
    blue.store(b);
}

void stopFillLed()
{
    running.store(false); // Остановка потока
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

    if(ws2811_init(&ledstring) != WS2811_SUCCESS) {
        std::cerr << "Failed to initialize LED strip" << std::endl;
        return 1;
    }

    // fill_led(0, 5, 5);
    fillLedContinuous(); // Запуск фонового потока для управления светодиодами

    gui_screen_MicsList.Open();

    gui_box_message.Open("WELCOME", "This is the MicMaster system!"); // sdf1sdf

    lvglTimerHandlerThread();

    /*Handle LVGL tasks*/
    while(1) {
    }

    return 0;
}

#ifdef __cplusplus
}
#endif
