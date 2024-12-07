#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

#define LOG_TAG "main.cpp"

// LVGL
std::mutex lv_mutex;

void lvglTimerHandlerThread()
{
    std::thread([]() {
        LOG.INFO(LOG_TAG, "Starting LVGL timer handler thread.");
        while(true) {
            // std::lock_guard<std::mutex> lock(lv_mutex);
            lv_timer_handler();
            usleep(5000);
        }
        LOG.INFO(LOG_TAG, "LVGL timer handler thread stopped.");
    }).detach();
}

// end LVGL
// --------------- Gui members ---------------
extern MessageBox gui_box_message;
extern ScreenMicsList gui_screen_MicsList;

int main(void)
{
    int result = system("sudo service lightdm stop");

    lv_init();

    lv_linux_disp_init();
    lv_linux_touch_init();

    led_run();

    gui_style_init();

    gui_screen_MicsList.Open();

    gui_box_message.Open("WELCOME", "This is the MicMaster system!"); // sdf1sdf

    lvglTimerHandlerThread();

    // as5600_run();

    while(1) {
    }

    return 0;
}

#ifdef __cplusplus
}
#endif
