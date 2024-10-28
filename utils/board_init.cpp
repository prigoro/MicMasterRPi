#include "board_init.h"

#ifdef __cplusplus
extern "C" {
#endif

lv_display_t * disp;

// DISPLAY INIT
static const char * getenv_default(const char * name, const char * dflt)
{
    return getenv(name) ?: dflt;
}

#if LV_USE_LINUX_FBDEV
void lv_linux_disp_init(void)
{
    const char * device = getenv_default("LV_LINUX_FBDEV_DEVICE", "/dev/fb0");
    disp = lv_linux_fbdev_create();

    lv_linux_fbdev_set_file(disp, device);
}
#elif LV_USE_LINUX_DRM
void lv_linux_disp_init(void)
{
    const char * device = getenv_default("LV_LINUX_DRM_CARD", "/dev/dri/card0");
    lv_display_t * disp = lv_linux_drm_create();

    lv_linux_drm_set_file(disp, device, -1);
}
#elif LV_USE_SDL
void lv_linux_disp_init(void)
{
    const int width  = atoi(getenv("LV_SDL_VIDEO_WIDTH") ?: "800");
    const int height = atoi(getenv("LV_SDL_VIDEO_HEIGHT") ?: "480");

    lv_sdl_window_create(width, height);
}
#else
#error Unsupported configuration
#endif

// INPUT DEVICE INIT

// int evdev_fd;
// void touchpad_read(lv_indev_t * indev, lv_indev_data_t * data) {
//     struct input_event ev;
//     while (read(evdev_fd, &ev, sizeof(struct input_event)) > 0) {
//         if (ev.type == EV_ABS) {
//             printf("EV_ABS\n");
//             if (ev.code == ABS_X) {
//                 data->point.x = ev.value;
//                 data->state = LV_INDEV_STATE_PRESSED;
//             } else if (ev.code == ABS_Y) {
//                 data->point.y = ev.value;
//                 data->state = LV_INDEV_STATE_PRESSED;
//             }
//         } else if (ev.type == EV_KEY && ev.code == BTN_TOUCH) {
//             data->state = (ev.value) ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
//         }
//     }
// }

void lv_linux_touch_init(void)
{
    lv_indev_t *touch = lv_evdev_create(LV_INDEV_TYPE_POINTER, "/dev/input/event4");
    lv_indev_set_display(touch, disp);

    // lv_indev_t * indev = lv_indev_create();
    // lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    // lv_indev_set_read_cb(indev, touchpad_read);
    // lv_indev_set_display(indev, disp);

    // evdev_fd = open("/dev/input/event4", O_RDONLY | O_NONBLOCK);
    // if(evdev_fd == -1) {
    //     perror("Unable to open /dev/input/event4");
    // }
}

#ifdef __cplusplus
}
#endif
