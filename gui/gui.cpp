#include "gui.h"

#ifdef __cplusplus
extern "C" {
#endif

// Main GUI Styles
lv_style_t font_42;
lv_style_t font_18;
lv_style_t style_all_btns;
lv_style_t style_main_btns;
lv_style_t style_header_wrap;
lv_style_t style_footer_wrap;
lv_style_t style_list;
lv_style_t style_header_buttons;
lv_style_t style_box_wrapper;
lv_style_t style_msg_win;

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
    lv_style_set_bg_color(&style_all_btns, BUTTONS_BG);
    lv_style_set_text_align(&style_all_btns, LV_TEXT_ALIGN_CENTER);

    // Style of main buttons
    lv_style_init(&style_main_btns);
    lv_style_set_width(&style_main_btns, MAIN_BUTTONS_WIDTH);
    lv_style_set_height(&style_main_btns, MAIN_BUTTONS_HEIGHT);
    lv_style_set_radius(&style_main_btns, WIDGET_RADIUS);
    lv_style_set_bg_color(&style_main_btns, BUTTONS_BG);
    lv_style_set_text_align(&style_main_btns, LV_TEXT_ALIGN_CENTER);
    lv_style_set_text_line_space(&style_main_btns, 16);
    // lv_style_set_bg_grad_color(&style_main_btns, lv_palette_main(LV_PALETTE_BLUE));
    // lv_style_set_bg_grad_dir(&style_main_btns, LV_GRAD_DIR_VER);
    // lv_style_set_bg_grad_color(&style_main_btns, lv_palette_main(LV_PALETT));
    // lv_style_set_bg_grad_dir(&style_main_btns, LV_GRAD_DIR_HOR);

    // Style of header
    lv_style_init(&style_header_wrap);
    lv_style_set_width(&style_header_wrap, SCREEN_WIDTH - HEADER_BUTTONS_WIDTH - HEADER_BUTTONS_WIDTH - OBJECT_PADDING);
    lv_style_set_height(&style_header_wrap, SCRN_HEADER_HEIGHT);
    lv_style_set_pad_all(&style_header_wrap, 0);
    lv_style_set_bg_color(&style_header_wrap, HEADER_BG_GRAY);
    lv_style_set_radius(&style_header_wrap, WIDGET_RADIUS);
    lv_style_set_align(&style_header_wrap, LV_ALIGN_TOP_MID);

    // Style of Header buttons
    lv_style_init(&style_header_buttons);
    lv_style_set_width(&style_header_buttons, HEADER_BUTTONS_WIDTH);
    lv_style_set_height(&style_header_buttons, SCRN_HEADER_HEIGHT);
    lv_style_set_radius(&style_header_buttons, WIDGET_RADIUS);
    lv_style_set_bg_color(&style_header_buttons, BUTTONS_BG);

    // Style of footer
    lv_style_init(&style_footer_wrap);
    lv_style_set_width(&style_footer_wrap, SCREEN_WIDTH - HEADER_BUTTONS_WIDTH - HEADER_BUTTONS_WIDTH - OBJECT_PADDING);
    lv_style_set_height(&style_footer_wrap, FOOTER_HEIGHT);
    lv_style_set_pad_all(&style_footer_wrap, 0);
    lv_style_set_bg_color(&style_footer_wrap, HEADER_BG_GRAY);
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
    lv_style_set_bg_opa(&style_box_wrapper, LV_OPA_60);
    lv_style_set_radius(&style_box_wrapper, 0);

    // Style of popup box
    lv_style_init(&style_msg_win);
    lv_style_set_border_width(&style_msg_win, 1);
    lv_style_set_border_color(&style_msg_win, WIDGET_BORDER_COLOR);
    lv_style_set_radius(&style_msg_win, WIDGET_RADIUS);
    lv_style_set_pad_all(&style_msg_win, 0);
    lv_style_set_align(&style_msg_win, LV_ALIGN_CENTER);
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
}

void PopupBox::Close()
{
    if(lv_obj_is_valid(_boxWrapper)) {
        lv_obj_del(_boxWrapper);
    } else {
        printf("PopupBox.Close() - Can't close, obj is invalid");
    }
}

/*************************************************
 *                  Message Box
 *************************************************/

void cb_MsgBoxClose(lv_event_t * e)
{
    gui_box_message.Close();
}

MessageBox::MessageBox()
{}

void MessageBox::Open(const char * message1, const char * message2)
{
    // printf("MessageBox::Open %s - %s", message1, message2);

    _Build(message1, message2);

    // Creating the "Ok" button
    lv_obj_t * btn = lv_btn_create(_boxContent);
    lv_obj_align(btn, LV_ALIGN_BOTTOM_MID, 0, -MSG_WIN_PADDING);

    lv_obj_add_style(btn, &style_all_btns, 0);
    lv_obj_add_event_cb(btn, cb_MsgBoxClose, LV_EVENT_CLICKED, 0);

    lv_obj_t * label = lv_label_create(btn);
    lv_obj_center(label);
    lv_label_set_text(label, TEXT_BUTTON_OK);
}

MessageBox gui_box_message;

/*************************************************
 *              Screen Recievers List
 *************************************************/

void cb_micsList_btnRescan(lv_event_t * e)
{
    gui_box_message.Open("Title", "Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit, sed \nndo eiusmod tempor "
                                  "incididunt \nut labore et dolore magna aliqua. ");
    // updateColor(0, 0, 5);
}
void cb_micsList_btnAction(lv_event_t * e)
{
    gui_screen_Actions.Open();
    // updateColor(0, 5, 0);
    led_spinner_stop();
}
void cb_micsList_btnPresets(lv_event_t * e)
{
    gui_screen_Presets.Open();
    // updateColor(5, 0, 0);
    led_spinner_run();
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
 *                  Screen Presets
 *************************************************/

void cb_presets_btnBack(lv_event_t * e)
{
    gui_screen_MicsList.Open();
}

void cb_presets_BtnSave(lv_event_t * e)
{
    gui_box_message.Open("Title", "Lorem ipsum dolor sit amet, \nconsectetur adipiscing elit, sed \nndo eiusmod tempor "
                                  "incididunt \nut labore et dolore magna aliqua. ");
}
void cb_presets_BtnNewFolder(lv_event_t * e)
{}
void cb_presets_BtnDelete(lv_event_t * e)
{}

ScreenPresets::ScreenPresets() {};

void ScreenPresets::Open()
{
    lv_obj_t * currentScr = lv_scr_act();
    if(lv_obj_is_valid(currentScr)) {
        lv_obj_del(currentScr);
    }

    lv_obj_t * targetScr = lv_obj_create(NULL);

    // Creating a button "Back"
    lv_obj_t * btnBack = lv_btn_create(targetScr);
    lv_obj_add_event_cb(btnBack, cb_presets_btnBack, LV_EVENT_CLICKED, NULL);
    lv_obj_align(btnBack, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_add_style(btnBack, &style_header_buttons, 0);

    lv_obj_t * labelbtnBack = lv_label_create(btnBack);
    lv_label_set_text(labelbtnBack, LV_SYMBOL_LEFT);
    lv_obj_center(labelbtnBack);

    // Creating a header wrapper
    lv_obj_t * gui_headerWrap = lv_obj_create(targetScr);
    lv_obj_add_style(gui_headerWrap, &style_header_wrap, 0);
    lv_obj_set_width(gui_headerWrap, SCREEN_WIDTH - HEADER_BUTTONS_WIDTH - MAIN_BUTTONS_WIDTH - OBJECT_PADDING);
    lv_obj_align_to(gui_headerWrap, btnBack, LV_ALIGN_OUT_RIGHT_MID, OBJECT_PADDING / 2, 0);

    // label - Preset Name
    _LabelPresetName = lv_label_create(gui_headerWrap);
    lv_obj_align(_LabelPresetName, LV_ALIGN_CENTER, 0, 0);

    // Creating a list of presets
    _listOfFiles = lv_list_create(targetScr);
    lv_obj_set_size(_listOfFiles, SCREEN_WIDTH - MAIN_BUTTONS_WIDTH - OBJECT_PADDING,
                    SCREEN_HEIGHT - SCRN_HEADER_HEIGHT - FOOTER_HEIGHT - OBJECT_PADDING * 2);
    lv_obj_align_to(_listOfFiles, btnBack, LV_ALIGN_OUT_BOTTOM_LEFT, 0, OBJECT_PADDING);

    lv_obj_add_style(_listOfFiles, &style_list, 0);
    lv_obj_add_flag(_listOfFiles, LV_OBJ_FLAG_SCROLL_MOMENTUM);

    // Button "Save"
    lv_obj_t * btn_preset_new = lv_btn_create(targetScr);
    lv_obj_align(btn_preset_new, LV_ALIGN_TOP_RIGHT, 0, 0);
    lv_obj_add_event_cb(btn_preset_new, cb_presets_BtnSave, LV_EVENT_CLICKED, NULL);
    lv_obj_add_style(btn_preset_new, &style_main_btns, 0);

    lv_obj_t * label = lv_label_create(btn_preset_new);
    lv_obj_center(label);
    lv_label_set_text(label, LV_SYMBOL_SAVE TEXT_SCR_PRESETS_BTN_SAVE);

    // Button "New Folder"
    lv_obj_t * btn_preset_newFolder = lv_btn_create(targetScr);
    lv_obj_align_to(btn_preset_newFolder, btn_preset_new, LV_ALIGN_OUT_BOTTOM_LEFT, 0, OBJECT_PADDING);
    lv_obj_add_event_cb(btn_preset_newFolder, cb_presets_BtnNewFolder, LV_EVENT_CLICKED, NULL);
    lv_obj_add_style(btn_preset_newFolder, &style_main_btns, 0);

    label = lv_label_create(btn_preset_newFolder);
    lv_obj_center(label);
    lv_label_set_text(label, LV_SYMBOL_DIRECTORY TEXT_SCR_PRESETS_BTN_NEW_FOLDER);

    // Button "Delete"
    lv_obj_t * btn_preset_delete = lv_btn_create(targetScr);
    lv_obj_align_to(btn_preset_delete, btn_preset_newFolder, LV_ALIGN_OUT_BOTTOM_LEFT, 0, OBJECT_PADDING);
    lv_obj_add_event_cb(btn_preset_delete, cb_presets_BtnDelete, LV_EVENT_CLICKED, NULL);
    lv_obj_add_style(btn_preset_delete, &style_main_btns, 0);
    // lv_obj_add_state(btn_preset_delete, LV_STATE_DISABLED);

    label = lv_label_create(btn_preset_delete);
    lv_obj_center(label);
    lv_label_set_text(label, LV_SYMBOL_TRASH TEXT_SCR_PRESETS_BTN_DELETE);

    // Button "Reserved"
    lv_obj_t * btn_preset_Reserved = lv_btn_create(targetScr);
    lv_obj_align_to(btn_preset_Reserved, btn_preset_delete, LV_ALIGN_OUT_BOTTOM_LEFT, 0, OBJECT_PADDING);
    lv_obj_add_style(btn_preset_Reserved, &style_main_btns, 0);

    label = lv_label_create(btn_preset_Reserved);
    lv_obj_center(label);
    lv_label_set_text(label, LV_SYMBOL_SD_CARD TEXT_SCR_PRESETS_BTN_RESERVED);

    // Creating a footer wrapper
    lv_obj_t * gui_footerWrap = lv_obj_create(targetScr);
    lv_obj_add_style(gui_footerWrap, &style_footer_wrap, 0);
    lv_obj_set_width(gui_footerWrap, SCREEN_WIDTH - MAIN_BUTTONS_WIDTH - OBJECT_PADDING);
    lv_obj_align_to(gui_footerWrap, _listOfFiles, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 0);

    _LabelPath = lv_label_create(gui_footerWrap);
    lv_obj_add_style(_LabelPath, &font_18, 0);
    lv_obj_align(_LabelPath, LV_ALIGN_LEFT_MID, OBJECT_PADDING * 4, 0);
    lv_obj_center(_LabelPath);
    lv_label_set_text(_LabelPath, "File path");

    // Load target screen
    lv_scr_load(targetScr);
}

ScreenPresets gui_screen_Presets;

/*************************************************
 *                  Screen Settings
 *************************************************/

void cb_settings_btnBack(lv_event_t * e)
{
    gui_screen_MicsList.Open();
}

ScreenSettings::ScreenSettings()
{}
void ScreenSettings::Open()
{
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
    lv_obj_t * glset_siderBrightnes = lv_slider_create(targetScr);
    lv_slider_set_range(glset_siderBrightnes, 20, 254);
    lv_slider_set_value(glset_siderBrightnes, 254, LV_ANIM_OFF);
    lv_obj_set_width(glset_siderBrightnes, 580);
    // lv_obj_add_event_cb(glset_siderBrightnes, cb_SliderBrightnes, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_align(glset_siderBrightnes, LV_ALIGN_CENTER, 0, 20);

    // Load target screen
    lv_scr_load(targetScr);
}

ScreenSettings gui_screen_Settings;

//************************************************

#ifdef __cplusplus
}
#endif