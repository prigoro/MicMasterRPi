#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

// LVGL

void lvglTimerHandlerThread()
{
    std::thread([]() {
        std::cout << "[INFO] Starting LVGL timer handler thread." << std::endl;
        while(true) {
            lv_timer_handler();
            usleep(5000);
        }
        std::cout << "[INFO] LVGL timer handler thread stopped." << std::endl;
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
    std::cout << "1 " << std::endl;

    led_run();
    std::cout << "2 " << std::endl;

    // led_test();

    led_spinner();

    std::cout << "3 " << std::endl;

    gui_style_init();
    std::cout << "4 " << std::endl;

    gui_screen_MicsList.Open();

    gui_box_message.Open("WELCOME", "This is the MicMaster system!"); // sdf1sdf

    lvglTimerHandlerThread();

    while(1) {
    }

    return 0;
}

#ifdef __cplusplus
}
#endif
