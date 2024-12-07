#ifndef MAIN_CONF_H
#define MAIN_CONF_H

// ************************************
//               GUI
// ************************************

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 480
#define SCRN_HEADER_HEIGHT 56
#define HEADER_BUTTONS_WIDTH 64
#define OBJECT_PADDING 6
#define FOOTER_HEIGHT 50
#define HEADER_BG_GRAY 0x111111
#define BUTTONS_OPA LV_OPA_40
#define ALL_BUTTONS_WIDTH 160
#define ALL_BUTTONS_HEIGHT 56
#define MAIN_BUTTONS_WIDTH 134
#define MAIN_BUTTONS_HEIGHT 115
#define WIDGET_RADIUS 4
#define BUTTONS_BG 0x2E51AE
#define WARNING_COLOR 0xd10046

#define MSG_WIN_PADDING 30
#define WIDGET_BORDER_COLOR 0x343434
#define WIN_KEYB_BG_COLOR 0x000000

// ************************************
//              LED Strip
// ************************************

#define LED_COUNT 24 // Number of LEDs
#define LED_PIN 10 // The pin the tape is connected to (use GPIO18 for PWM)
#define LED_FREQ 800000                 // PWM signal frequency
#define LED_DMA 10                      // DMA channel (you can leave 10)
#define LED_BRIGHTNESS 100              // LED brightness (0-100)
#define LED_STRIP_TYPE WS2811_STRIP_GRB // LED type (WS2812 usually GRB)

#define LED_RANGE 360
#define LED_REFRESHING_MS 33
#define LED_PULS_FRQ_HZ 1.0f
#define LED_PULS_MIN_BR_PRC 50 // 0-100

#define LED_MIN_BRIGHTNESS 20  // 0-100
#define LED_MAX_BRIGHTNESS 100 // 0-100

// ************************************
//              AS5600
// ************************************

#define AS5600_I2C_ADDR 0x36
#define ANGLE_MSB_REG 0x0E
#define ANGLE_LSB_REG 0x0F
#define CONF_REG 0x07

#define HYSTERESIS_MODE 1 // Possible values: 0 (OFF), 1 (1 LSB), 2 (2 LSBs), 3 (3 LSBs)
#define MEDIAN_WINDOW 5

// ************************************
//               Loging
// ************************************

#define LOG_INFO_TXT "[INFO]   "
#define LOG_INFO_CLR "32" // 32 - green, 31 - red, 33 - yellow, 34 - blue, 37 - white

#define LOG_FUNC_TXT "[FUNC]   "
#define LOG_FUNC_CLR "34" // 32 - green, 31 - red, 33 - yellow, 34 - blue, 37 - white

#define LOG_WRN_TXT "[WARNING]"
#define LOG_WRN_CLR "33" // 32 - green, 31 - red, 33 - yellow, 34 - blue, 37 - white

#define LOG_ERR_TXT "[ERROR]  "
#define LOG_ERR_CLR "31" // 32 - green, 31 - red, 33 - yellow, 34 - blue, 37 - white

#define LOG_DBG_TXT "[DEBUG]  "
#define LOG_DBG_CLR "37" // 32 - green, 31 - red, 33 - yellow, 34 - blue, 37 - white

#define LOG_USE_Color 1
#define LOG_USE_BOLD_FNT 1
#define LOG_SHOW_TIME 0
#define LOG_SHOW_KIND 1
#define LOG_SHOW_TAG 1

#define LOG_SHOW_INFO_LOGS 1
#define LOG_SHOW_FUNC_LOGS 1
#define LOG_SHOW_WARNING_LOGS 1
#define LOG_SHOW_ERRORS_LOGS 1
#define LOG_SHOW_DEBUG_LOGS 1

#endif // MAIN_CONF_H
