#ifndef SCR_PROJECTS_H
#define SCR_PROJECTS_H

#include "../main.h"

#ifdef __cplusplus
extern "C" {
#endif

/*************************************************
 *                  Screen Projects
 *************************************************/

class ScreenPresets {
  private:
    lv_obj_t * _LabelPresetName;

  public:
    ScreenPresets();
    void Open();
};

extern ScreenPresets gui_screen_Presets;

#ifdef __cplusplus
}
#endif

#endif /*SCR_PROJECTS_H*/