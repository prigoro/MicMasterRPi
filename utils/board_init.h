#ifndef BOARD_INIT_H
#define BOARD_INIT_H

#include <linux/input.h>  // Для input_event, EV_ABS, ABS_X и других макросов
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>


#include "../lvgl/lvgl.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C"
{
#endif

static const char *getenv_default(const char *name, const char *dflt);
void lv_linux_disp_init(void);
void lv_linux_touch_init(void);
void touchpad_read(lv_indev_t * indev, lv_indev_data_t * data);


#ifdef __cplusplus
}
#endif

#endif  /*BOARD_INIT_H*/