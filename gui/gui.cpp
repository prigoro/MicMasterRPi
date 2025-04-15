#include "gui.h"

#ifdef __cplusplus
extern "C" {
#endif

#define LOG_TAG "gui.cpp"

// Main GUI Styles
lv_style_t font_42;
lv_style_t font_18;
lv_style_t style_all_btns;
lv_style_t style_main_btns;
lv_style_t style_btn_list;
lv_style_t style_header_wrap;
lv_style_t style_footer_wrap;
lv_style_t style_list;
lv_style_t style_header_buttons;
lv_style_t style_box_wrapper;
lv_style_t style_msg_win;
lv_style_t style_input_win;

/*************************************************
 *                  Helpers
 *************************************************/

void gui_style_init()
{
    // Big font
    lv_style_init(&font_42);
    lv_style_set_text_font(&font_42, &lv_font_montserrat_42);

    // Small font
    lv_style_init(&font_18);
    lv_style_set_text_font(&font_18, &lv_font_montserrat_22);

    // Style of all buttons
    lv_style_init(&style_all_btns);
    lv_style_set_width(&style_all_btns, ALL_BUTTONS_WIDTH);
    lv_style_set_height(&style_all_btns, ALL_BUTTONS_HEIGHT);
    lv_style_set_radius(&style_all_btns, WIDGET_RADIUS);
    lv_style_set_bg_color(&style_all_btns, lv_color_hex(BUTTONS_BG));
    lv_style_set_text_align(&style_all_btns, LV_TEXT_ALIGN_CENTER);

    // Style of main buttons
    lv_style_init(&style_main_btns);
    lv_style_set_width(&style_main_btns, MAIN_BUTTONS_WIDTH);
    lv_style_set_height(&style_main_btns, MAIN_BUTTONS_HEIGHT);
    lv_style_set_radius(&style_main_btns, WIDGET_RADIUS);
    lv_style_set_bg_color(&style_main_btns, lv_color_hex(BUTTONS_BG));
    lv_style_set_text_align(&style_main_btns, LV_TEXT_ALIGN_CENTER);
    lv_style_set_text_line_space(&style_main_btns, 16);
    // lv_style_set_bg_grad_color(&style_main_btns, lv_palette_main(LV_PALETTE_BLUE));
    // lv_style_set_bg_grad_dir(&style_main_btns, LV_GRAD_DIR_VER);
    // lv_style_set_bg_grad_color(&style_main_btns, lv_palette_main(LV_PALETT));
    // lv_style_set_bg_grad_dir(&style_main_btns, LV_GRAD_DIR_HOR);

    // Style of list
    lv_style_init(&style_list);
    lv_style_set_bg_color(&style_list, lv_color_hex(0x000000));
    lv_style_set_pad_all(&style_list, 0);
    lv_style_set_border_width(&style_list, 0);
    lv_style_set_radius(&style_list, 0);

    // Style of list buttons
    lv_style_init(&style_btn_list);
    lv_style_set_bg_color(&style_btn_list, lv_color_hex(0x1B1B1B));
    lv_style_set_border_width(&style_btn_list, 2);
    lv_style_set_border_color(&style_btn_list, lv_color_black());
    lv_style_set_width(&style_btn_list, 660);
    lv_style_set_height(&style_btn_list, 66);
    lv_style_set_radius(&style_btn_list, WIDGET_RADIUS);

    // Style of header
    lv_style_init(&style_header_wrap);
    lv_style_set_width(&style_header_wrap, SCREEN_WIDTH - HEADER_BUTTONS_WIDTH - HEADER_BUTTONS_WIDTH - OBJECT_PADDING);
    lv_style_set_height(&style_header_wrap, SCRN_HEADER_HEIGHT);
    lv_style_set_pad_all(&style_header_wrap, 0);
    lv_style_set_bg_color(&style_header_wrap, lv_color_hex(HEADER_BG_GRAY));
    lv_style_set_radius(&style_header_wrap, WIDGET_RADIUS);
    lv_style_set_align(&style_header_wrap, LV_ALIGN_TOP_MID);

    // Style of Header buttons
    lv_style_init(&style_header_buttons);
    lv_style_set_width(&style_header_buttons, HEADER_BUTTONS_WIDTH);
    lv_style_set_height(&style_header_buttons, SCRN_HEADER_HEIGHT);
    lv_style_set_radius(&style_header_buttons, WIDGET_RADIUS);
    lv_style_set_bg_color(&style_header_buttons, lv_color_hex(BUTTONS_BG));

    // Style of footer
    lv_style_init(&style_footer_wrap);
    lv_style_set_width(&style_footer_wrap, SCREEN_WIDTH - HEADER_BUTTONS_WIDTH - HEADER_BUTTONS_WIDTH - OBJECT_PADDING);
    lv_style_set_height(&style_footer_wrap, FOOTER_HEIGHT);
    lv_style_set_pad_all(&style_footer_wrap, 0);
    lv_style_set_bg_color(&style_footer_wrap, lv_color_hex(HEADER_BG_GRAY));
    lv_style_set_radius(&style_footer_wrap, WIDGET_RADIUS);
    lv_style_set_border_width(&style_footer_wrap, 4);
    lv_style_set_border_color(&style_footer_wrap, lv_color_hex(0x000000));
    lv_style_set_text_color(&style_footer_wrap, lv_color_hex(0x999999));

    // Style of popup box wrapper
    lv_style_init(&style_box_wrapper);
    lv_style_set_width(&style_box_wrapper, lv_pct(100));
    lv_style_set_height(&style_box_wrapper, lv_pct(100));
    lv_style_set_border_width(&style_box_wrapper, 0);
    lv_style_set_bg_color(&style_box_wrapper, lv_color_hex(0x000000));
    lv_style_set_bg_opa(&style_box_wrapper, LV_OPA_70);
    lv_style_set_radius(&style_box_wrapper, 0);

    // Style of popup box
    lv_style_init(&style_msg_win);
    lv_style_set_border_width(&style_msg_win, 1);
    lv_style_set_border_color(&style_msg_win, lv_color_hex(WIDGET_BORDER_COLOR));
    lv_style_set_radius(&style_msg_win, WIDGET_RADIUS);
    lv_style_set_pad_all(&style_msg_win, 0);
    lv_style_set_align(&style_msg_win, LV_ALIGN_CENTER);

    // Style of input Box
    lv_style_init(&style_input_win);
    lv_style_set_border_width(&style_input_win, 0);
    lv_style_set_bg_color(&style_input_win, lv_color_hex(WIN_KEYB_BG_COLOR));
    lv_style_set_pad_all(&style_input_win, 0);
}

/*************************************************
 *                  Popup Box
 *************************************************/

PopupBox::PopupBox()
{}

struct_messageSize PopupBox::_GetMsgStringSize(const char * strMessage)
{
    struct_messageSize result;
    result.lineCount     = 0;
    result.maxLineLength = 0;

    const char * line = strMessage;
    std::size_t i;

    for(i = 0; strMessage[i] != '\0'; ++i) {
        char c = strMessage[i];
        if(c != '\n') {
        } else {
            result.lineCount++;
            if(i - (line - strMessage) > result.maxLineLength) {
                result.maxLineLength = i - (line - strMessage);
            }
            line = strMessage + i + 1;
        }
    }

    if(i - (line - strMessage) > result.maxLineLength) {
        result.maxLineLength = i - (line - strMessage);
    }
    result.lineCount++;

    return result;
}

void PopupBox::_Build(const char * message1, const char * message2)
{
    // Get text dimensions of the message1
    struct_messageSize struct_mssg1 = _GetMsgStringSize(message1);
    int width                       = (struct_mssg1.maxLineLength * 13 + (MSG_WIN_PADDING * 2));
    int height                      = (struct_mssg1.lineCount * 28) + ALL_BUTTONS_HEIGHT + (MSG_WIN_PADDING * 3);

    if(strlen(message2) > 0) {
        // Get text dimensions of the message2
        struct_messageSize struct_mssg2 = _GetMsgStringSize(message2);
        int width_msg2                  = (struct_mssg2.maxLineLength * 13 + (MSG_WIN_PADDING * 2));
        int height_msg2                 = (struct_mssg2.lineCount * 28) + MSG_WIN_PADDING / 2;

        if(width < width_msg2) {
            width = width_msg2;
        }

        height += height_msg2;
    }

    // Creating wrapper
    if(lv_obj_is_valid(_boxWrapper)) {
        lv_obj_del(_boxWrapper);
    }

    _boxWrapper = lv_obj_create(lv_scr_act());
    lv_obj_add_style(_boxWrapper, &style_box_wrapper, 0);

    // Creating box
    lv_obj_t * win    = lv_win_create(_boxWrapper);
    lv_obj_t * header = lv_win_get_header(win);
    lv_obj_set_height(header, 0);
    lv_obj_set_size(win, width, height);
    lv_obj_add_style(win, &style_msg_win, 0);

    _boxContent = lv_win_get_content(win);
    lv_obj_set_style_pad_all(_boxContent, 0, 0);

    // Creating message1 label
    label_msg1 = lv_label_create(_boxContent);
    lv_obj_align(label_msg1, LV_ALIGN_TOP_MID, 0, MSG_WIN_PADDING);
    lv_label_set_text(label_msg1, message1);

    // Creating message2 label
    if(strlen(message2) > 0) {
        label_msg2 = lv_label_create(_boxContent);
        // lv_obj_align_to(label_msg2, label_msg1, LV_ALIGN_OUT_BOTTOM_LEFT, 0, MSG_WIN_PADDING / 2);
        lv_obj_align(label_msg2, LV_ALIGN_TOP_MID, 0, 60 + MSG_WIN_PADDING / 2);

        lv_label_set_text(label_msg2, message2);
    }
    _isOpen = true;
    LOG.DBG(LOG_TAG, "PopupBox isOpen: %s", _isOpen ? "true" : "false");
}

bool PopupBox::isOpen()
{
    return _isOpen;
}

void PopupBox::Close()
{
    if(lv_obj_is_valid(_boxWrapper)) {
        lv_obj_del(_boxWrapper);
    } else {
        LOG.ERR(LOG_TAG, "PopupBox.Close() - Can't close, obj is invalid");
    }
    _isOpen = false;
    LOG.DBG(LOG_TAG, "PopupBox isOpen: %s", _isOpen ? "true" : "false");

    // ???????????????
    led_pulsation_stop();
    // ???????????????
}

/*************************************************
 *                  Message Box
 *************************************************/

void cb_MsgBoxClose(lv_event_t * e)
{
    gui_box_message.Close();
    // ???????????????
    led_pulsation_stop();
    // ???????????????
}

MessageBox::MessageBox()
{}

void MessageBox::Open(const char * message1, const char * message2, bool wrn)
{
    // printf("MessageBox::Open %s - %s", message1, message2);
    LOG.FUNC(LOG_TAG, "MessageBox::Open");

    _Build(message1, message2);

    // Creating the "Ok" button
    lv_obj_t * btn = lv_btn_create(_boxContent);
    lv_obj_align(btn, LV_ALIGN_BOTTOM_MID, 0, -MSG_WIN_PADDING);

    lv_obj_add_style(btn, &style_all_btns, 0);
    lv_obj_add_event_cb(btn, cb_MsgBoxClose, LV_EVENT_CLICKED, 0);

    lv_obj_t * label = lv_label_create(btn);
    lv_obj_center(label);
    lv_label_set_text(label, TEXT_BUTTON_OK);

    // ???????????????
    if(wrn) {
        led_pulsation_run(WARNING_COLOR);
        LOG.DBG(LOG_TAG, "MessageBox::Open - WRN");

    } else {
        led_pulsation_run();
    }
    // ???????????????
}

MessageBox gui_box_message;

/*************************************************
 *                  Dialog Box
 *************************************************/

bool DialogBoxResult = false;

void cb_DlgBoxOk(lv_event_t * e)
{
    DialogBoxResult = true;
    gui_box_dialog.Close();
}

void cb_DlgBoxCancel(lv_event_t * e)
{
    DialogBoxResult = false;
    gui_box_dialog.Close();
}

DialogBox::DialogBox()
{}

void DialogBox::Open(const char * message1, const char * message2)
{
    LOG.FUNC(LOG_TAG, "DialogBox::Open: %s - %s", message1, message2);

    _Build(message1, message2);

    // Creating the "Ok" button
    lv_obj_t * btnOk = lv_btn_create(_boxContent);
    lv_obj_align(btnOk, LV_ALIGN_BOTTOM_MID, (-ALL_BUTTONS_WIDTH / 2) - (MSG_WIN_PADDING / 2), -MSG_WIN_PADDING);

    lv_obj_add_style(btnOk, &style_all_btns, 0);
    lv_obj_add_event_cb(btnOk, cb_DlgBoxOk, LV_EVENT_CLICKED, 0);

    lv_obj_t * label = lv_label_create(btnOk);
    lv_obj_center(label);
    lv_label_set_text(label, TEXT_BUTTON_OK);

    // Creating the "Cancel" button
    lv_obj_t * btnCancel = lv_btn_create(_boxContent);
    lv_obj_align(btnCancel, LV_ALIGN_BOTTOM_MID, (ALL_BUTTONS_WIDTH / 2) + (MSG_WIN_PADDING / 2), -MSG_WIN_PADDING);

    lv_obj_add_style(btnCancel, &style_all_btns, 0);
    lv_obj_add_event_cb(btnCancel, cb_DlgBoxCancel, LV_EVENT_CLICKED, 0);

    label = lv_label_create(btnCancel);
    lv_obj_center(label);
    lv_label_set_text(label, TEXT_BUTTON_CANCEL);

    // ???????????????
    led_pulsation_run();
    // ???????????????
}

bool DialogBox::getResult()
{
    return DialogBoxResult;
}

DialogBox gui_box_dialog;

/*************************************************
 *                  Input Box
 *************************************************/

bool InputBoxResult = false;

InputBox::InputBox() {};

void InputBox::Open(const char * title, const char * defaultValue)
{
    LOG.FUNC(LOG_TAG, "InputBox::InputBox()");
    if(lv_obj_is_valid(_inputWin)) {
        lv_obj_del(_inputWin);
    }

    _inputWin         = lv_win_create(lv_scr_act());
    lv_obj_t * header = lv_win_get_header(_inputWin);
    lv_obj_set_height(header, 0);
    lv_obj_set_size(_inputWin, lv_pct(100), lv_pct(100));

    lv_obj_t * cont = lv_win_get_content(_inputWin);

    lv_obj_add_style(cont, &style_input_win, 0);

    // Create a header wrapper
    lv_obj_t * headerWrap = lv_obj_create(cont);
    lv_obj_add_style(headerWrap, &style_header_wrap, 0);

    // Create a button "Back"
    lv_obj_t * btnBack = lv_btn_create(cont);
    lv_obj_add_event_cb(btnBack, cb_InputBoxCancel, LV_EVENT_CLICKED, _inputWin);
    lv_obj_align(btnBack, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_add_style(btnBack, &style_header_buttons, 0);

    lv_obj_t * labelBtnBack = lv_label_create(btnBack);
    lv_label_set_text(labelBtnBack, LV_SYMBOL_LEFT);
    lv_obj_center(labelBtnBack);

    // Create a inputWin Label
    lv_obj_t * labelTitle = lv_label_create(headerWrap);
    lv_obj_align(labelTitle, LV_ALIGN_CENTER, 0, 0);
    lv_label_set_text(labelTitle, title);

    // Create a button "OK"
    lv_obj_t * inputWin_btnOK = lv_btn_create(cont);
    lv_obj_add_event_cb(inputWin_btnOK, cb_InputBoxOk, LV_EVENT_CLICKED, 0);
    lv_obj_align(inputWin_btnOK, LV_ALIGN_TOP_RIGHT, 0, 0);
    lv_obj_add_style(inputWin_btnOK, &style_header_buttons, 0);
    lv_obj_t * labelbtn_OK = lv_label_create(inputWin_btnOK);
    lv_label_set_text(labelbtn_OK, LV_SYMBOL_OK);
    lv_obj_center(labelbtn_OK);

    // Create text area
    _inputWin_textArea = lv_textarea_create(cont);
    lv_textarea_set_one_line(_inputWin_textArea, true);
    lv_textarea_set_password_mode(_inputWin_textArea, false);
    lv_obj_set_width(_inputWin_textArea, lv_pct(50));
    lv_textarea_set_max_length(_inputWin_textArea, INPUT_BOX_MAX_CHARS);
    lv_obj_add_event_cb(_inputWin_textArea, cb_InputBoxOk, LV_EVENT_READY, 0);
    lv_obj_add_state(_inputWin_textArea, LV_STATE_FOCUSED); // To be sure the cursor is visible
    lv_obj_align(_inputWin_textArea, LV_ALIGN_TOP_MID, 0, 150);
    lv_textarea_set_text(_inputWin_textArea, defaultValue);

    // Create a keyboard
    lv_obj_t * kb = lv_keyboard_create(cont);
    lv_obj_align(kb, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_keyboard_set_textarea(kb, _inputWin_textArea); // Focus it on one of the text areas to start

    // ???????????????
    led_pulsation_run();
    // ???????????????

    _isOpen = true;
}

const char * InputBox::GetText()
{
    return _resultStr;
}

bool InputBox::isOpen()
{
    return _isOpen;
}

void InputBox::Close()
{
    if(lv_obj_is_valid(_inputWin)) {
        std::strcpy(_resultStr, lv_textarea_get_text(_inputWin_textArea));
        // ???????????????
        led_pulsation_stop();
        // ???????????????
        lv_obj_del(_inputWin);
    } else {
        LOG.ERR(LOG_TAG, "InputBox.Close() - Can't close, obj is invalid");
    }
    _isOpen = false;
}

bool InputBox::getResult()
{
    return InputBoxResult;
}

InputBox gui_box_input;

void cb_InputBoxCancel(lv_event_t * e)
{
    gui_box_input.Close();
    InputBoxResult = false;
}
void cb_InputBoxOk(lv_event_t * e)
{
    gui_box_input.Close();
    InputBoxResult = true;
}

/*************************************************
 *              Screen Recievers List
 *************************************************/

void cb_micsList_btnRescan(lv_event_t * e)
{
    // gui_box_message.Open("Title", "Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit, sed \nndo eiusmod tempor "
    //                               "incididunt \nut labore et dolore magna aliqua. ");

    gui_T1_interface.Open();
}
void cb_micsList_btnAction(lv_event_t * e)
{
    gui_screen_Actions.Open();
    led_spinner_run(BUTTONS_BG, 0x000000);
}
void cb_micsList_btnPresets(lv_event_t * e)
{
    gui_screen_Presets.Open();
    led_spinner_stop();
}
void cb_micsList_btnSettingd(lv_event_t * e)
{
    gui_screen_Settings.Open();
}
void cb_micsList_btnRcvrsList(lv_event_t * e)
{}

ScreenMicsList::ScreenMicsList()
{}
void ScreenMicsList::Open()
{
    // ????????????????????????
    led_fill_color(BUTTONS_BG);
    // ????????????????????????

    lv_obj_t * currentScr = lv_scr_act();
    if(lv_obj_is_valid(currentScr)) {
        lv_obj_del(currentScr);
    }

    lv_obj_t * targetScr = lv_obj_create(NULL);

    lv_obj_t * label;

    // Button "Rescan"
    lv_obj_t * btn_rescan = lv_btn_create(targetScr);
    lv_obj_align(btn_rescan, LV_ALIGN_TOP_RIGHT, 0, 2);
    lv_obj_add_style(btn_rescan, &style_main_btns, 0);
    lv_obj_add_event_cb(btn_rescan, cb_micsList_btnRescan, LV_EVENT_CLICKED, NULL);

    label = lv_label_create(btn_rescan);
    lv_obj_center(label);
    lv_label_set_text(label, LV_SYMBOL_REFRESH TEXT_SCR_MLIST_BTN_RESCAN);

    // Button "Action"
    lv_obj_t * btn_action = lv_btn_create(targetScr);
    lv_obj_align_to(btn_action, btn_rescan, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 6);
    lv_obj_add_event_cb(btn_action, cb_micsList_btnAction, LV_EVENT_CLICKED, NULL);
    lv_obj_add_style(btn_action, &style_main_btns, 0);

    label = lv_label_create(btn_action);
    lv_obj_center(label);
    lv_label_set_text(label, LV_SYMBOL_CHARGE TEXT_SCR_MLIST_BTN_ACTION);

    // Button "Presets"
    lv_obj_t * btn_preset = lv_btn_create(targetScr);
    lv_obj_align_to(btn_preset, btn_action, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 6);
    lv_obj_add_event_cb(btn_preset, cb_micsList_btnPresets, LV_EVENT_CLICKED, NULL);
    lv_obj_add_style(btn_preset, &style_main_btns, 0);

    label = lv_label_create(btn_preset);
    lv_obj_center(label);
    lv_label_set_text(label, LV_SYMBOL_LIST TEXT_SCR_MLIST_BTN_PRESETS);

    // Button "Settings"
    lv_obj_t * btn_main_settings = lv_btn_create(targetScr);
    lv_obj_align_to(btn_main_settings, btn_preset, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 6);
    lv_obj_add_event_cb(btn_main_settings, cb_micsList_btnSettingd, LV_EVENT_CLICKED, NULL);
    lv_obj_add_style(btn_main_settings, &style_main_btns, 0);

    label = lv_label_create(btn_main_settings);
    lv_obj_center(label);
    lv_label_set_text(label, LV_SYMBOL_SETTINGS TEXT_SCR_MLIST_BTN_SETTINGS);

    // Load target screen
    lv_scr_load(targetScr);
}

ScreenMicsList gui_screen_MicsList;

/*************************************************
 *                  Screen Actions
 *************************************************/

void cb_actions_btnOK(lv_event_t * e)
{
    gui_box_message.Open("Title", "Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit, sed \nndo eiusmod tempor "
                                  "incididunt \nut labore et dolore magna aliqua. ");
}

void cb_actions_btnCancel(lv_event_t * e)
{
    gui_screen_MicsList.Open();
}

ScreenActions::ScreenActions() {};
void ScreenActions::Open()
{
    // ????????????????????????
    led_fill_color(BUTTONS_BG);
    // ????????????????????????

    lv_obj_t * currentScr = lv_scr_act();
    if(lv_obj_is_valid(currentScr)) {
        lv_obj_del(currentScr);
    }

    lv_obj_t * targetScr = lv_obj_create(NULL);

    // Create a Warning label Title
    lv_obj_t * glAct_labelWarning_Title = lv_label_create(targetScr);
    lv_obj_align(glAct_labelWarning_Title, LV_ALIGN_TOP_MID, 0, 30);
    // lv_label_set_recolor(glAct_labelWarning_Title, true);
    lv_obj_set_style_text_align(glAct_labelWarning_Title, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_add_style(glAct_labelWarning_Title, &font_42, 0);
    lv_label_set_text(glAct_labelWarning_Title, TEXT_SCR_ACTIONS_LABEL_WARNING_TITLE);

    // Create a Warning label
    lv_obj_t * glAct_labelWarning = lv_label_create(targetScr);
    lv_obj_align(glAct_labelWarning, LV_ALIGN_TOP_MID, 0, 80);
    lv_obj_set_style_text_align(glAct_labelWarning, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_text(glAct_labelWarning, TEXT_SCR_ACTIONS_LABEL_WARNING);

    // Create a check box "Set Zero"
    lv_obj_t * glAct_chbSetZero = lv_checkbox_create(targetScr);
    lv_checkbox_set_text(glAct_chbSetZero, TEXT_SCR_ACTIONS_CHB_SETZERO);
    lv_obj_align(glAct_chbSetZero, LV_ALIGN_TOP_LEFT, 10, 180);
    // lv_obj_add_event_cb(glAct_chbSetZero, cb_ActChBoxBtnSetZero, LV_EVENT_VALUE_CHANGED, NULL);

    // Create a check box "Go Home"
    lv_obj_t * glAct_chbGoHome = lv_checkbox_create(targetScr);
    lv_checkbox_set_text(glAct_chbGoHome, TEXT_SCR_ACTIONS_CHB_GOHOME);
    lv_obj_align_to(glAct_chbGoHome, glAct_chbSetZero, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 20);

    // Create a check box "Reset Width"
    lv_obj_t * glAct_chbResetWdth = lv_checkbox_create(targetScr);
    lv_checkbox_set_text(glAct_chbResetWdth, TEXT_SCR_ACTIONS_CHB_RESET_WIDTH);
    lv_obj_align_to(glAct_chbResetWdth, glAct_chbGoHome, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 20);

    // Create a check box "Reset Width"
    lv_obj_t * glAct_chbResetMIDI = lv_checkbox_create(targetScr);
    lv_checkbox_set_text(glAct_chbResetMIDI, TEXT_SCR_ACTIONS_CHB_RESET_MIDI);
    lv_obj_align_to(glAct_chbResetMIDI, glAct_chbResetWdth, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 20);

    // Create a button "Ok"
    lv_obj_t * glAct_btnOk = lv_btn_create(targetScr);
    lv_obj_align(glAct_btnOk, LV_ALIGN_BOTTOM_MID, -74, -10);
    lv_obj_set_style_bg_opa(glAct_btnOk, BUTTONS_OPA, 0);
    lv_obj_add_style(glAct_btnOk, &style_all_btns, 0);
    lv_obj_add_event_cb(glAct_btnOk, cb_actions_btnOK, LV_EVENT_LONG_PRESSED, NULL);

    lv_obj_t * label = lv_label_create(glAct_btnOk);
    lv_obj_center(label);
    lv_label_set_text(label, TEXT_BUTTON_OK);

    // Create a button "Cancel"
    lv_obj_t * glAct_btnCancel = lv_btn_create(targetScr);
    lv_obj_align_to(glAct_btnCancel, glAct_btnOk, LV_ALIGN_OUT_RIGHT_TOP, 10, 0);
    lv_obj_set_style_bg_opa(glAct_btnCancel, LV_OPA_80, 0);
    lv_obj_add_style(glAct_btnCancel, &style_all_btns, 0);
    lv_obj_add_event_cb(glAct_btnCancel, cb_actions_btnCancel, LV_EVENT_CLICKED, NULL);

    label = lv_label_create(glAct_btnCancel);
    lv_obj_center(label);
    lv_label_set_text(label, TEXT_BUTTON_CANCEL);

    // Load target screen
    lv_scr_load(targetScr);
}

ScreenActions gui_screen_Actions;

/*************************************************
 *                  Screen Projects
 *************************************************/

// ScreenPresets gui_screen_Presets;

/*************************************************
 *                  Screen Settings
 *************************************************/

lv_obj_t * glset_siderBrightnes;

auto cb_settings_encoder = [](int angle, int enc_iterator) {
    LOG.FUNC(LOG_TAG, "cb_settings_encoder");
    LOG.DBG(LOG_TAG, "Encoder Angle: %d", angle);
    LOG.DBG(LOG_TAG, "Encoder enc_iterator: %d", enc_iterator);

    int led_br = led_get_brightness();
    led_br = led_br + enc_iterator;

    if(led_br < LED_MAX_BRIGHTNESS) {
        LOG.DBG(LOG_TAG, "Encoder direction: +");
        led_set_brightness(led_br + 1);
    }

    if(!led_br > LED_MIN_BRIGHTNESS) {
        LOG.DBG(LOG_TAG, "Encoder direction: -");
        led_set_brightness(led_br - 1);
    }

    lv_async_call([](void * param) { lv_slider_set_value(glset_siderBrightnes, led_get_brightness(), LV_ANIM_OFF); },
                  nullptr);
};

void cb_settings_btnBack(lv_event_t * e)
{
    encoder.stop();
    gui_screen_MicsList.Open();
}

void cb_SliderBrightnes(lv_event_t * e)
{
    led_set_brightness(lv_slider_get_value(glset_siderBrightnes));
}

ScreenSettings::ScreenSettings()
{}

void ScreenSettings::Open()
{
    // ????????????????????????
    led_fill_color(BUTTONS_BG);
    led_pulsation_stop();
    encoder.run(cb_settings_encoder);
    // ????????????????????????

    lv_obj_t * currentScr = lv_scr_act();
    if(lv_obj_is_valid(currentScr)) {
        lv_obj_del(currentScr);
    }

    lv_obj_t * targetScr = lv_obj_create(NULL);

    // Creating a button Back
    lv_obj_t * btnHome3 = lv_btn_create(targetScr);
    lv_obj_add_event_cb(btnHome3, cb_settings_btnBack, LV_EVENT_CLICKED, NULL);
    lv_obj_align(btnHome3, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_add_style(btnHome3, &style_header_buttons, 0);

    lv_obj_t * labelbtnHome3 = lv_label_create(btnHome3);
    lv_label_set_text(labelbtnHome3, LV_SYMBOL_LEFT);
    lv_obj_center(labelbtnHome3);

    lv_obj_t * label = lv_label_create(targetScr);
    lv_obj_align(label, LV_ALIGN_TOP_MID, 0, 14);
    lv_label_set_text(label, TEXT_SCR_SETTINGS_TITLE);

    label = lv_label_create(targetScr);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, -20);
    lv_label_set_text(label, TEXT_SCR_SETTINHS_SLIDER_BRIGHT_TITLE);

    // Creating a slider "Display Brightnes"
    glset_siderBrightnes = lv_slider_create(targetScr);
    lv_slider_set_range(glset_siderBrightnes, LED_MIN_BRIGHTNESS, LED_MAX_BRIGHTNESS);
    lv_slider_set_value(glset_siderBrightnes, led_get_brightness(), LV_ANIM_OFF);
    lv_obj_set_width(glset_siderBrightnes, 580);
    lv_obj_add_event_cb(glset_siderBrightnes, cb_SliderBrightnes, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_align(glset_siderBrightnes, LV_ALIGN_CENTER, 0, 20);

    // Load target screen
    lv_scr_load(targetScr);
}

ScreenSettings gui_screen_Settings;

//************************************************

#ifdef __cplusplus
}
#endif