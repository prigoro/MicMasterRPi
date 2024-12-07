#include "Led_driver.h"

#ifdef __cplusplus
extern "C" {
#endif

#define LOG_TAG "led_driver.cpp"

static std::atomic<bool> led_running_FLAG(true);
static std::atomic<bool> spinner_running_FLAG(false);
static std::atomic<bool> pulsation_running_FLAG(false);

static std::mutex mtx_led_buf;

int main_brightness = 70;

struct Led_Color_t
{
    std::atomic<uint8_t> r;
    std::atomic<uint8_t> g;
    std::atomic<uint8_t> b;
};

struct Leds_Position_t
{
    uint8_t led1_number;
    uint8_t led1_brightness;

    uint8_t led2_number;
    uint8_t led2_brightness;

    uint8_t led3_number;
    uint8_t led3_brightness;
};

static Led_Color_t led_frame_buf[LED_COUNT];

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

/*************************************************
 *              LED Running function
 *************************************************/

void led_run()
{
    if(ws2811_init(&led_l) != WS2811_SUCCESS) {
        std::cerr << "Failed to initialize LED strip" << std::endl;
    }

    // Starting a thread to constantly update the LEDs
    led_refresh_run();
}

/*************************************************
 *                      UTILS
 *************************************************/

// ------------ Ease InOut Function ------------

float _easeInOutQuad(float t)
{
    return t < 0.5f ? 2 * t * t : 1 - pow(-2 * t + 2, 2) / 2;
}

float _easeInOutCubic(float t)
{
    if(t < 0.5f) {
        return 4 * t * t * t; // Ускорение
    } else {
        t -= 1;                   // Уменьшаем t
        return 1 + 4 * t * t * t; // Замедление
    }
}

float _easeInOutSine(float t)
{
    return -(cos(M_PI * t) - 1) / 2; // Ускорение и замедление
}

// Test Thrd Tool
void led_test()
{
    std::thread([]() {
        while(true) {
            // led_spinner();
            // int i;
            // for(i = 0; i < 360; i++) {
            //     led_set_point(i, 100, 0, 0, 0, 0, 0);
            //     if(i == 359) {
            //         i = 0;
            //         for(int i = 0; i < LED_COUNT; i++) {
            //             led_frame_buf[i].r.store(0);
            //             led_frame_buf[i].g.store(0);
            //             led_frame_buf[i].b.store(0);
            //         }
            //     }
            //     // std::cout << "i: " << i << std::endl;
            //     std::this_thread::sleep_for(std::chrono::milliseconds(5));
            // }
        }
    }).detach();
}

// Set the color in the LED strip directly
void _led_set_color(int index, int red, int green, int blue, int led_strip_brightness)
{
    // Check if the index is within valid range
    if(index >= 0 && index < LED_COUNT) {
        // Limit brightness value to a maximum of 100
        led_strip_brightness = std::min(led_strip_brightness, 100);

        // Apply a quadratic function to modify brightness
        float factor = static_cast<float>(led_strip_brightness) / 100.0f;
        factor       = factor * factor; // Square the factor for non-linear scaling

        // Scale colors based on the brightness factor with rounding for accuracy
        red   = static_cast<int>(std::round(red * factor));
        green = static_cast<int>(std::round(green * factor));
        blue  = static_cast<int>(std::round(blue * factor));

        // Set the color in the LED strip using bitwise operations
        led_l.channel[0].leds[index] = (red << 16) | (green << 8) | blue;
    }
}

// Writing data to the Frame LED buffer
void _led_set_frame_buf(int index, uint8_t red, uint8_t green, uint8_t blue, uint8_t brightness)
{
    if(index >= 0 && index < sizeof(led_frame_buf)) {
        // Limit the brightness to a value from 0 to 100
        brightness = std::min(brightness, static_cast<uint8_t>(100));

        red   = static_cast<int>((static_cast<float>(red) * brightness) / 100.0f);
        green = static_cast<int>((static_cast<float>(green) * brightness) / 100.0f);
        blue  = static_cast<int>((static_cast<float>(blue) * brightness) / 100.0f);

        // Set the color
        std::unique_lock<std::mutex> lock(mtx_led_buf);
        led_frame_buf[index].r.store(red);
        led_frame_buf[index].g.store(green);
        led_frame_buf[index].b.store(blue);
        lock.unlock();
    }
}

// Converting the position in degrees to the actual position of the LED
Leds_Position_t _led_get_position(uint16_t degrees)
{
    float val = LED_RANGE / LED_COUNT;
    float num = degrees / val;

    int led1_num         = static_cast<int>(num);
    float fractionalPart = num - led1_num;

    // Определяем два следующих светодиода
    int led2_num = (led1_num + 1) % LED_COUNT;
    int led3_num = (led1_num + 2) % LED_COUNT;

    // Применяем сглаживание
    float easedFraction = _easeInOutQuad(fractionalPart);
    // float easedFraction = _easeInOutSine(fractionalPart);
    // float easedFraction = _easeInOutCubic(fractionalPart);

    // Распределяем яркость между тремя светодиодами
    int led1_br_perc = static_cast<int>((1.0f - easedFraction) * LED_BRIGHTNESS);
    int led2_br_perc = static_cast<int>((1.0f - 0.5f * easedFraction) * LED_BRIGHTNESS);
    int led3_br_perc = static_cast<int>((0.5f * easedFraction) * LED_BRIGHTNESS);

    Leds_Position_t pos;
    pos.led1_number     = led1_num;
    pos.led1_brightness = led1_br_perc;
    pos.led2_number     = led2_num;
    pos.led2_brightness = led2_br_perc;
    pos.led3_number     = led3_num;
    pos.led3_brightness = led3_br_perc;
    return pos;
}

void led_set_brightness(int brightness)
{
    main_brightness = brightness;
}

int led_get_brightness()
{
    return main_brightness;
}

/*************************************************
 *                  LED strip update
 *************************************************/

void _led_refreshing_thrd()
{
    std::thread([]() {
        while(led_running_FLAG.load()) {
            std::unique_lock<std::mutex> lock(mtx_led_buf);
            for(int i = 0; i < LED_COUNT; i++) {
                _led_set_color(i, led_frame_buf[i].r.load(), led_frame_buf[i].g.load(), led_frame_buf[i].b.load(),
                               main_brightness);
            }
            lock.unlock();
            ws2811_render(&led_l);
            // LOG.DBG(LOG_TAG, "main_brightness: %d", 5);

            std::this_thread::sleep_for(std::chrono::milliseconds(LED_REFRESHING_MS));
        }
    }).detach();
}

void led_refresh_once()
{
    std::unique_lock<std::mutex> lock(mtx_led_buf);
    for(int i = 0; i < LED_COUNT; i++) {
        _led_set_color(i, led_frame_buf[i].r.load(), led_frame_buf[i].g.load(), led_frame_buf[i].b.load(),
                       main_brightness);
    }
    lock.unlock();
    ws2811_render(&led_l);
}

void led_refresh_run()
{
    if(!!led_running_FLAG) {
        _led_refreshing_thrd(); // Запуск потока
        LOG.DBG(LOG_TAG, "Led was runing.");
    }
}

void led_refresh_stop()
{
    led_running_FLAG.store(false); // Остановка потока
}

/*************************************************
 *                  Led Effects
 *************************************************/

void led_fill_color(uint32_t hexColor)
{
    LOG.FUNC(LOG_TAG, "led_fill_color");
    // Processing HEX values ​​(0xRRGGBB)
    uint8_t r = (hexColor >> 16) & 0xFF;
    uint8_t g = (hexColor >> 8) & 0xFF;
    uint8_t b = hexColor & 0xFF;

    // std::cout << "led_fill_color " << std::endl;
    for(int i = 0; i < LED_COUNT; i++) {
        _led_set_frame_buf(i, r, g, b, 100);
    }
}

void led_set_point(uint16_t point, uint32_t hexColor_main, uint32_t hexColor_bg)
{
    // Processing HEX values ​​(0xRRGGBB)
    uint8_t r_main = (hexColor_main >> 16) & 0xFF;
    uint8_t g_main = (hexColor_main >> 8) & 0xFF;
    uint8_t b_main = hexColor_main & 0xFF;

    Leds_Position_t led_data = _led_get_position(point);

    // Clear leds
    led_fill_color(hexColor_bg);

    // Set Ledes
    _led_set_frame_buf(led_data.led1_number, r_main, g_main, b_main, led_data.led1_brightness);
    _led_set_frame_buf(led_data.led2_number, r_main, g_main, b_main, led_data.led2_brightness);
    _led_set_frame_buf(led_data.led3_number, r_main, g_main, b_main, led_data.led3_brightness);
}

// --------------- Spinner ---------------
void _led_spinner_thrd(uint8_t r_main, uint8_t g_main, uint8_t b_main, uint8_t r_bg, uint8_t g_bg, uint8_t b_bg)
{
    std::thread([=]() {
        // std::cout << "_led_spinner_thrd" << std::endl;

        uint8_t phase = 0;
        int cycle     = 0;

        Led_Color_t color1;
        Led_Color_t color2;

        Led_Color_t tmp_led_buff[sizeof(led_frame_buf)];

        // Save data to temporary buffer
        memcpy(tmp_led_buff, led_frame_buf, sizeof(led_frame_buf));

        color1.r.store(r_main);
        color1.g.store(g_main);
        color1.b.store(b_main);

        color2.r.store(r_bg);
        color2.g.store(g_bg);
        color2.b.store(b_bg);

        // Clean the leds
        for(int i = 0; i < LED_COUNT; i++) {
            _led_set_frame_buf(i, color2.r.load(), color2.g.load(), color2.b.load(), 100);
        }

        while(spinner_running_FLAG) {

            for(int point = 0; point < LED_RANGE; point++) {

                if(!spinner_running_FLAG) { // Interrupt the loop if the spinner is stopped
                    break;
                }

                float fractionalPart;

                float val = LED_RANGE / LED_COUNT;
                float num = point / val;

                int led_num     = static_cast<int>(num);
                int led_br_perc = static_cast<int>((num - led_num) * 100);
                led_br_perc     = static_cast<int>((_easeInOutQuad(led_br_perc)));

                if(cycle > LED_COUNT) {
                    cycle = 0;
                }

                led_num = led_num + cycle;
                if(led_num > LED_COUNT - 1) {
                    led_num = led_num - (LED_COUNT);
                }

                if(phase == 0) {
                    _led_set_frame_buf(led_num, color1.r.load(), color1.g.load(), color1.b.load(), led_br_perc);
                }

                if(phase == 1) {
                    _led_set_frame_buf(led_num, color2.r.load(), color2.g.load(), color2.b.load(), led_br_perc);
                }

                if(point == LED_RANGE - 1) { // Завершаем фазу
                    phase = (phase + 1) % 2;
                    cycle++; // Обновляем цикл
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(2));
            }
        }
        // Restore leds from temporary buffer
        memcpy(led_frame_buf, tmp_led_buff, sizeof(led_frame_buf));
    }).detach();
}

void led_spinner_run(uint32_t hexColor_main, uint32_t hexColor_bg)
{
    // Processing HEX values ​​(0xRRGGBB)
    uint8_t r_main = (hexColor_main >> 16) & 0xFF;
    uint8_t g_main = (hexColor_main >> 8) & 0xFF;
    uint8_t b_main = hexColor_main & 0xFF;

    uint8_t r_bg = (hexColor_bg >> 16) & 0xFF;
    uint8_t g_bg = (hexColor_bg >> 8) & 0xFF;
    uint8_t b_bg = hexColor_bg & 0xFF;

    if(!spinner_running_FLAG) {
        spinner_running_FLAG.store(true); // Запуск потока
        _led_spinner_thrd(r_main, g_main, b_main, r_bg, g_bg, b_bg);
    }

    LOG.DBG(LOG_TAG, "Spinner was launched");
}

void led_spinner_stop()
{
    spinner_running_FLAG.store(false); // Остановка потока
    LOG.DBG(LOG_TAG, "The spinner has been stopped");
}

// --------------- Pulsing ---------------
void _led_pulsation_thrd(int min_brightness_perc, float frequency, uint32_t hexColor = 0)
{
    std::thread([min_brightness_perc, frequency, hexColor]() {
        // Save data to temporary buffer
        Led_Color_t tmp_led_buff[sizeof(led_frame_buf)];
        memcpy(tmp_led_buff, led_frame_buf, sizeof(led_frame_buf));

        if(hexColor != 0) {
            led_fill_color(hexColor);
        }

        constexpr float pi = 3.14159f;
        auto start_time    = std::chrono::steady_clock::now();
        int max_brightness = main_brightness; // Current value of main_brightness as upper bound
        int min_brightness =
            static_cast<int>(std::round((max_brightness / 100.0f) * min_brightness_perc)); // Convert from percent

        while(pulsation_running_FLAG) {
            auto elapsed          = std::chrono::steady_clock::now() - start_time;
            float elapsed_seconds = std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count() / 1000.0f;

            // Calculate the current brightness value according to the sinusoidal law
            float brightness_factor = 0.5f * (1.0f + std::sin(2 * pi * frequency * elapsed_seconds));
            main_brightness = min_brightness + static_cast<int>((max_brightness - min_brightness) * brightness_factor);

            std::this_thread::sleep_for(std::chrono::milliseconds(1)); // Delay for smooth animation
            // std::cout << "Pulse_run" << std::endl;
        }
        main_brightness = max_brightness;
        memcpy(led_frame_buf, tmp_led_buff, sizeof(led_frame_buf));
    }).detach();

    // Restore data from temporary buffer
}

void led_pulsation_run(uint32_t hexColor)
{
    LOG.FUNC(LOG_TAG, "led_pulsation_run");
    if(!pulsation_running_FLAG) {
        if(hexColor != 0) {
            pulsation_running_FLAG.store(true); // Запуск потока
            _led_pulsation_thrd(LED_PULS_MIN_BR_PRC, LED_PULS_FRQ_HZ, hexColor);
            LOG.DBG(LOG_TAG, "Pulsing was launched with color: 0x%X", hexColor);
        } else {
            pulsation_running_FLAG.store(true); // Запуск потока
            _led_pulsation_thrd(LED_PULS_MIN_BR_PRC, LED_PULS_FRQ_HZ);
            LOG.DBG(LOG_TAG, "Pulsing was launched");
        }
    }
}

void led_pulsation_stop()
{
    pulsation_running_FLAG.store(false); // Остановка потока
    LOG.DBG(LOG_TAG, "Pulsing was stopped");
}

//************************************************

#ifdef __cplusplus
}
#endif