#ifndef NAVIGATION_UI_LVGL_COMPAT_H
#define NAVIGATION_UI_LVGL_COMPAT_H

#include <stdint.h>

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
#include "lvgl.h"
#else
#include "lvgl/lvgl.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifndef LV_SCREEN_LOAD_ANIM_NONE
#define LV_SCREEN_LOAD_ANIM_NONE LV_SCR_LOAD_ANIM_NONE
#endif

static inline void navigation_ui_lv_obj_set_name(lv_obj_t * obj, const char * name)
{
    LV_UNUSED(obj);
    LV_UNUSED(name);
}

#ifndef lv_obj_set_name
#define lv_obj_set_name navigation_ui_lv_obj_set_name
#endif

#ifndef lv_obj_set_name_static
#define lv_obj_set_name_static navigation_ui_lv_obj_set_name
#endif

static inline void navigation_ui_lv_subject_set_min_value_int(lv_subject_t * subject, int32_t value)
{
    LV_UNUSED(subject);
    LV_UNUSED(value);
}

static inline void navigation_ui_lv_subject_set_max_value_int(lv_subject_t * subject, int32_t value)
{
    LV_UNUSED(subject);
    LV_UNUSED(value);
}

#ifndef lv_subject_set_min_value_int
#define lv_subject_set_min_value_int navigation_ui_lv_subject_set_min_value_int
#endif

#ifndef lv_subject_set_max_value_int
#define lv_subject_set_max_value_int navigation_ui_lv_subject_set_max_value_int
#endif

static inline void navigation_ui_lv_bar_set_min_value(lv_obj_t * obj, int32_t min_value)
{
    lv_bar_set_range(obj, min_value, lv_bar_get_max_value(obj));
}

static inline void navigation_ui_lv_bar_set_max_value(lv_obj_t * obj, int32_t max_value)
{
    lv_bar_set_range(obj, lv_bar_get_min_value(obj), max_value);
}

#ifndef lv_bar_set_min_value
#define lv_bar_set_min_value navigation_ui_lv_bar_set_min_value
#endif

#ifndef lv_bar_set_max_value
#define lv_bar_set_max_value navigation_ui_lv_bar_set_max_value
#endif

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*NAVIGATION_UI_LVGL_COMPAT_H*/
