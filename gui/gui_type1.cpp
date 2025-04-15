#include "gui_type1.h"

#ifdef __cplusplus
extern "C" {
#endif

#define LOG_TAG "gui_type1.cpp"

int rcvr_value = 10;
int rcvr_width = 100;
int rcvr_max_dgr;
int rcvr_min_dgr;

auto cb_encoder = [](int angle, int enc_iterator) {
    LOG.FUNC(LOG_TAG, "cb_encoder");
    LOG.DBG(LOG_TAG, "Encoder enc_iterator: %d", enc_iterator);
    LOG.DBG(LOG_TAG, "Encoder angle: %d", angle);

    rcvr_value = rcvr_value + enc_iterator;

    if(rcvr_value > RCVR_MAX_DGR) {
        rcvr_value = RCVR_MAX_DGR;
        LOG.DBG(LOG_TAG, "MAX");
    }
    if(rcvr_value < RCVR_MIN_DGR) {
        rcvr_value = RCVR_MIN_DGR;
        LOG.DBG(LOG_TAG, "MIN");
    }

    LOG.DBG(LOG_TAG, "rcvr_value: %d", rcvr_value);

    // Выделяем память под угол
    int * angle_ptr = new int(rcvr_value);

    lv_async_call(
        [](void * param) {
            int angle_val = *static_cast<int *>(param);
            gui_T1_interface._set_arc_value(angle_val);
            delete static_cast<int *>(param); // не забыть очистить!
        },
        angle_ptr);
};

static void cb_arc_val_changed(lv_event_t * e)
{
    lv_obj_t * arc   = static_cast<lv_obj_t *>(lv_event_get_target(e));
    lv_obj_t * label = static_cast<lv_obj_t *>(lv_event_get_user_data(e));

    lv_label_set_text_fmt(label, "%" LV_PRId32 "°", lv_arc_get_value(arc));
}

void Type1_gui_interface::_set_arc_value(int val)
{
    lv_arc_set_value(_strct_classData.obj_arc, val);
    lv_obj_send_event(_strct_classData.obj_arc, LV_EVENT_VALUE_CHANGED, NULL);
}

void Type1_gui_interface::Open()
{
    // ????????????????????????
    led_fill_color(BUTTONS_BG);
    encoder.run(cb_encoder);
    // ????????????????????????

    lv_obj_t * currentScr = lv_scr_act();
    if(lv_obj_is_valid(currentScr)) {
        lv_obj_del(currentScr);
    }

    lv_obj_t * targetScr = lv_obj_create(NULL);

    lv_obj_t * label;

    // Creating a header wrapper
    lv_obj_t * gui_headerWrap = lv_obj_create(targetScr);
    lv_obj_add_style(gui_headerWrap, &style_header_wrap, 0);

    // Creating a button back
    lv_obj_t * btnBack = lv_btn_create(targetScr);
    // lv_obj_add_event_cb(btnBack, cb_T1MainScr_btnBack, LV_EVENT_CLICKED, &_strct_classData);
    lv_obj_align(btnBack, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_add_style(btnBack, &style_header_buttons, 0);

    label = lv_label_create(btnBack);
    lv_label_set_text(label, LV_SYMBOL_LEFT);
    lv_obj_center(label);

    // Creating a Label mic Name
    lv_obj_t * gui_labelMicName = lv_label_create(gui_headerWrap);
    lv_obj_align(gui_labelMicName, LV_ALIGN_CENTER, 0, 0);

    // Creating a button settings
    lv_obj_t * btnSet = lv_btn_create(targetScr);
    // lv_obj_add_event_cb(btnSet, cb_T1MainScr_btnSettings, LV_EVENT_CLICKED, NULL);
    lv_obj_align(btnSet, LV_ALIGN_TOP_RIGHT, 0, 0);
    lv_obj_add_style(btnSet, &style_header_buttons, 0);

    label = lv_label_create(btnSet);
    lv_label_set_text(label, LV_SYMBOL_SETTINGS);
    lv_obj_center(label);

    // ---------------- Creating controllers ----------------
    lv_coord_t alighn_YOffet = 30;

    // Creating Label value
    lv_obj_t * gui_labelValue = lv_label_create(targetScr);
    lv_obj_align(gui_labelValue, LV_ALIGN_CENTER, 0, -75 + alighn_YOffet);
    lv_obj_add_style(gui_labelValue, &font_42, 0);

    // Creating a label "Parameter Name"
    lv_obj_t * gui_labelParamName = lv_label_create(targetScr);
    lv_obj_align(gui_labelParamName, LV_ALIGN_CENTER, 0, -25 + alighn_YOffet);

    // Create an Arc
    lv_obj_t * gui_arc = lv_arc_create(targetScr);
    lv_obj_set_size(gui_arc, 310, 310);
    lv_arc_set_mode(gui_arc, LV_ARC_MODE_SYMMETRICAL);
    lv_arc_set_rotation(gui_arc, 90);
    lv_arc_set_bg_angles(gui_arc, 0, 360);
    lv_arc_set_range(gui_arc, -180, 180);
    lv_arc_set_value(gui_arc, 10);
    lv_obj_align(gui_arc, LV_ALIGN_CENTER, 0, -50 + alighn_YOffet);

    lv_obj_add_event_cb(gui_arc, cb_arc_val_changed, LV_EVENT_VALUE_CHANGED, gui_labelValue);

    lv_arc_set_value(gui_arc, rcvr_value);

    // Save lvgl objects to class data structure
    _strct_classData.obj_arc    = gui_arc;
    _strct_classData.labelValue = gui_labelValue;

    //************************************************

    lv_scr_load(targetScr);
}

Type1_gui_interface gui_T1_interface;

//************************************************

#ifdef __cplusplus
}
#endif
