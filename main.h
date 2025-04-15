#ifndef MAIN_H
#define MAIN_H

#include <linux/input.h> // Для input_event, EV_ABS, ABS_X и других макросов
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
// #include <iostream>

#include "lvgl/lvgl.h"
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <thread>
#include <mutex>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <linux/i2c-dev.h> // Для I2C операций
#include <functional>
#include <filesystem>
#include <iostream>
#include <fstream>

#include "main_conf.h"

#include "utils/loging.h"
#include "utils/board_init.h"
#include "utils/Led_driver.h"
#include "utils/as5600_driver.h"

#include "gui/scr_projects.h"

#include "gui/gui.h"
#include "gui/gui_type1.h"


#ifdef __cplusplus
extern "C" {
#endif

extern std::mutex lv_mutex;


#ifdef __cplusplus
}
#endif

#endif // MAIN_H