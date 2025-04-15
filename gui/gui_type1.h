#ifndef GUI_TYPE1_H
#define GUI_TYPE1_H

#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RCVR_MAX_DGR 180
#define RCVR_MIN_DGR -180

struct struct_objcts
    {
        lv_obj_t *obj_arc;
        lv_obj_t *labelValue;
    };

class Type1_gui_interface
    {
    private:
        struct_objcts _strct_classData;

        // void _set_arc_value(int val);

    public:
        // Type1_gui_interface();
        void Open();
        void _set_arc_value(int val);
    };

    extern Type1_gui_interface gui_T1_interface;


#ifdef __cplusplus
}
#endif

#endif /*GUI_TYPE1_H*/