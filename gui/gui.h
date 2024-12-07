#ifndef GUI_H
#define GUI_H

#include <stdio.h>

#include "../lvgl/lvgl.h"
#include "lang_en.h"
#include "main.h"

// #define SCREEN_WIDTH 800
// #define SCREEN_HEIGHT 480
// #define SCRN_HEADER_HEIGHT 56
// #define HEADER_BUTTONS_WIDTH 64
// #define OBJECT_PADDING 6
// #define FOOTER_HEIGHT 50
// #define HEADER_BG_GRAY 0x111111
// #define BUTTONS_OPA LV_OPA_40
// #define ALL_BUTTONS_WIDTH 160
// #define ALL_BUTTONS_HEIGHT 56
// #define MAIN_BUTTONS_WIDTH 134
// #define MAIN_BUTTONS_HEIGHT 115
// #define WIDGET_RADIUS 4
// #define BUTTONS_BG 0x2E51AE
// #define WARNING_COLOR 0xd10046

// #define MSG_WIN_PADDING 30
// #define WIDGET_BORDER_COLOR 0x343434
// #define WIN_KEYB_BG_COLOR 0x000000

#ifdef __cplusplus
extern "C" {
#endif

struct struct_messageSize
{
    std::size_t lineCount;
    std::size_t maxLineLength;
};

/*************************************************
 *                  Helpers
 *************************************************/

// Main GUI Styles
extern lv_style_t font_42;
extern lv_style_t font_18;
extern lv_style_t style_all_btns;
extern lv_style_t style_main_btns;
extern lv_style_t style_btn_list;
extern lv_style_t style_header_wrap;
extern lv_style_t style_footer_wrap;
extern lv_style_t style_list;
extern lv_style_t style_header_buttons;
extern lv_style_t style_box_wrapper;
extern lv_style_t style_msg_win;
extern lv_style_t style_input_win;

void gui_style_init();

/*************************************************
 *                  Screen Mics List
 *************************************************/

void cb_micsList_btnAction(lv_event_t * e);
void cb_micsList_btnPresets(lv_event_t * e);
void cb_micsList_btnSettingd(lv_event_t * e);
void cb_micsList_btnRcvrsList(lv_event_t * e);

class ScreenMicsList {
  private:
    void _Build();

  public:
    ScreenMicsList();
    void Open();
};

extern ScreenMicsList gui_screen_MicsList;

/*************************************************
 *                  Popup Box
 *************************************************/

class PopupBox {
  public:
    PopupBox();
    bool isOpen();
    void Close();

  protected:
    lv_obj_t * _boxContent;
    lv_obj_t * label_msg1;
    lv_obj_t * label_msg2;

    void _Build(const char * message1, const char * message2);

  private:
    bool _isOpen = false;
    lv_obj_t * _boxWrapper;
    struct_messageSize _GetMsgStringSize(const char * strMessage);
};

/*************************************************
 *                  Message Box
 *************************************************/

void cb_MsgBoxClose(lv_event_t * e);

class MessageBox : public PopupBox {
  private:
  public:
    MessageBox();
    void Open(const char * message1, const char * message2, bool wrn = false);
};

extern MessageBox gui_box_message;

/*************************************************
 *                  Dialog Box
 *************************************************/

class DialogBox : public PopupBox {
  private:
  public:
    DialogBox();
    // bool isOpen();
    void Open(const char * message1, const char * message2);
    bool getResult();
};

extern DialogBox gui_box_dialog;

/*************************************************
 *                  Input Box
 *************************************************/
#define INPUT_BOX_MAX_CHARS 16

void cb_InputBoxOk(lv_event_t * e);
void cb_InputBoxCancel(lv_event_t * e);

class InputBox {
  private:
    lv_obj_t * _inputWin;
    lv_obj_t * _inputWin_textArea;
    bool _isOpen = false;
    char _resultStr[INPUT_BOX_MAX_CHARS + 1];

  public:
    InputBox();
    void Open(const char * title, const char * defaultValue);
    void Close();
    bool isOpen();
    bool getResult();
    const char * GetText();
};

extern InputBox gui_box_input;

/*************************************************
 *                  Screen Actions
 *************************************************/

void cb_actions_btnCancel(lv_event_t * e);

class ScreenActions {
  private:
  public:
    ScreenActions();
    void Open();
};

extern ScreenActions gui_screen_Actions;

/*************************************************
 *                  Screen Projects
 *************************************************/

// void cb_presets_btnBack(lv_event_t * e);
// void cb_presets_BtnSave(lv_event_t * e);
// void cb_presets_BtnNewFolder(lv_event_t * e);
// void cb_presets_BtnDelete(lv_event_t * e);
// void cb_presets_FilesListBtn(lv_event_t * e);

// class ScreenPresets {
//   private:
//     // lv_obj_t * _listOfFiles;
//     lv_obj_t * _LabelPresetName;
//     lv_obj_t * _LabelPath;

//   public:
//     ScreenPresets();
//     void Open();
// };

// extern ScreenPresets gui_screen_Presets;

/*************************************************
 *                  Screen Settings
 *************************************************/

void cb_settings_btnBack(lv_event_t * e);

class ScreenSettings {
  private:
  public:
    ScreenSettings();
    void Open();
};

extern ScreenSettings gui_screen_Settings;

//*************************************************

static void btn_event_cb(lv_event_t * e);

void gui();

#ifdef __cplusplus
}
#endif

#endif /*GUI_H*/