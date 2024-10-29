#include "Led_driver.h"

#ifdef __cplusplus
extern "C" {
#endif

static std::atomic<bool> led_running(true);
static std::atomic<bool> spinner_running(true);

static std::mutex led_mutex;

struct Led_Color_t
{
    std::atomic<uint8_t> r;
    std::atomic<uint8_t> g;
    std::atomic<uint8_t> b;
};

static Led_Color_t led_buf[24];

static ws2811_t led_l = {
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

void led_run()
{
    if(ws2811_init(&led_l) != WS2811_SUCCESS) {
        std::cerr << "Failed to initialize LED strip" << std::endl;
    }
    led_refresh_thrd();
}

void led_set_color(int index, uint8_t red, uint8_t green, uint8_t blue)
{
    if(index >= 0 && index < LED_COUNT) {
        led_l.channel[0].leds[index] = (red << 16) | (green << 8) | blue;
    }
}

void led_test()
{
    std::thread([]() {
        while(true) {
            // led_spinner();
            int i;
            for(i = 0; i < 360; i++) {
                led_set_point(i);
                if(i == 359) {
                    i = 0;
                    for(int i = 0; i < LED_COUNT; i++) {
                        led_buf[i].r.store(0);
                        led_buf[i].g.store(0);
                        led_buf[i].b.store(0);
                    }
                }
                std::cout << "i: " << i << std::endl;
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            }
        }
    }).detach();
}

void led_refresh_thrd()
{
    std::thread([]() {
        while(led_running.load()) {
            std::unique_lock<std::mutex> lock(led_mutex);
            for(int i = 0; i < LED_COUNT; i++) {
                led_set_color(i, led_buf[i].r.load(), led_buf[i].g.load(), led_buf[i].b.load());
            }
            lock.unlock();
            ws2811_render(&led_l);
            std::this_thread::sleep_for(std::chrono::milliseconds(33));
        }
    }).detach();
}

void led_fill_color(uint8_t red, uint8_t green, uint8_t blue)
{
    std::unique_lock<std::mutex> lock(led_mutex);
    for(int i = 0; i < LED_COUNT; i++) {
        led_buf[i].r.store(red);
        led_buf[i].g.store(green);
        led_buf[i].b.store(blue);
    }
    lock.unlock(); // Разблокируем мьютекс
    std::cout << "LED " << std::endl;
}

void led_stop_refresh()
{
    led_running.store(false); // Остановка потока
}

float round_to_two_decimal_places(float value)
{
    return std::round(value * 100.0f) / 100.0f; // Умножаем на 100 и делим обратно
}

void led_set_point(uint16_t point)
{

    float fractionalPart;

    float val = LED_RANGE / LED_COUNT;
    float num = round_to_two_decimal_places(point / val);

    float integerPart = std::modf(num, &fractionalPart);
    int led1_num      = static_cast<int>(fractionalPart);
    int led_br        = static_cast<int>((num - led1_num) * 100);

    int led2_num;
    if(led1_num == 23) {
        led2_num = 0;
    } else {
        led2_num = led1_num + 1;
    }

    int led1_br_perc = 100 - led_br;
    int led2_br_perc = led_br;
    int led3_br_perc = led_br;

    int led1_br = (led1_br_perc / 100.0f) * LED_BRIGHTNES;
    int led2_br = (led2_br_perc / 100.0f) * LED_BRIGHTNES;

    // Clear leds
    for(int i = 0; i < LED_COUNT; i++) {
        led_buf[i].r.store(0);
        led_buf[i].g.store(0);
        led_buf[i].b.store(0);
    }
    // Set Ledes
    led_buf[led1_num].r.store(led1_br);
    led_buf[led2_num].r.store(led2_br);

    // std::cout << "num: " << num << std::endl;
    std::cout << "led1_num: " << led1_num << " led1_br: " << led1_br << std::endl;
    std::cout << "led2_num: " << led2_num << " led2_br: " << led2_br << std::endl;
}

int set_br(int color, int brightnes)
{
    float r_br_fl = (color / 100.0) * brightnes;
    int br        = static_cast<int>(r_br_fl);
    return br;
}

void led_spinner()
{
    std::thread([]() {
        uint8_t phase = 0;
        int cycle     = 0;
        // uint8_t point;

        Led_Color_t color1;
        Led_Color_t color2;

        color1.r.store(0);
        color1.g.store(20);
        color1.b.store(10);

        color2.r.store(0);
        color2.g.store(5);
        color2.b.store(5);

        // CLear leds
        for(int i = 0; i < LED_COUNT; i++) {
            led_buf[i].r.store(color2.r.load());
            led_buf[i].g.store(color2.g.load());
            led_buf[i].b.store(color2.b.load());
        }

        while(spinner_running) {

            for(int point = 0; point < LED_RANGE; point++) {

                float fractionalPart;

                float val = LED_RANGE / LED_COUNT;
                float num = round_to_two_decimal_places(point / val);

                float integerPart = std::modf(num, &fractionalPart);
                int led1_num      = static_cast<int>(fractionalPart);
                int led1_br_perc  = static_cast<int>((num - led1_num) * 100);

                // std::cout << "led1_num: " << led1_num << std::endl;

                if(phase == 0) {
                    led_buf[led1_num].r.store(set_br(color1.r.load(), led1_br_perc));
                    led_buf[led1_num].g.store(set_br(color1.g.load(), led1_br_perc));
                    led_buf[led1_num].b.store(set_br(color1.b.load(), led1_br_perc));
                }

                if(phase == 1) {
                    led_buf[led1_num].r.store(set_br(color2.r.load(), led1_br_perc));
                    led_buf[led1_num].g.store(set_br(color2.g.load(), led1_br_perc));
                    led_buf[led1_num].b.store(set_br(color2.b.load(), led1_br_perc));
                }

                if(point == LED_RANGE - 1) { // Завершаем фазу
                    phase = (phase + 1) % 2;
                    if(phase == 0) cycle++; // Обновляем цикл
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
            }
        }

        // CLear leds
        for(int i = 0; i < LED_COUNT; i++) {
            led_buf[i].r.store(color2.r.load());
            led_buf[i].g.store(color2.g.load());
            led_buf[i].b.store(color2.b.load());
        }
    }).detach();
}

void led_spinner_stop()
{
    spinner_running.store(false); // Остановка потока
    std::cout << "stop" << std::endl;
}

void led_spinner_run()
{
    if(spinner_running) {

    } else {
        spinner_running.store(true); // Остановка потока
        led_spinner();
    }

    std::cout << "run" << std::endl;
}

//************************************************

#ifdef __cplusplus
}
#endif