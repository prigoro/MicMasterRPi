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

#include "utils/board_init.h"
#include "gui/gui.h"

#ifdef __cplusplus
extern "C" {
#endif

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
