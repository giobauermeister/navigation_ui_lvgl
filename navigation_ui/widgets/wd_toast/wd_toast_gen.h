/**
 * @file wd_toast_gen.h
 *
 */

#ifndef WD_TOAST_GEN_H
#define WD_TOAST_GEN_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
    #include "src/core/lv_obj_class_private.h"
#else
    #include "lvgl/lvgl.h"
    #include "lvgl/src/core/lv_obj_class_private.h"
#endif

#include "../../navigation_ui_gen.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
typedef enum {
    TOAST_TYPE_SPEED_CAMERA = 0,
    TOAST_TYPE_SPEED_BUMPS,
    TOAST_TYPE_REDUCED_SPEED,
    TOAST_TYPE_TRAFFIC_LIGHT,
    TOAST_TYPE_SCHOOL_CROSSING
}toast_type_t;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Create a wd_toast object
 * @param parent pointer to an object, it will be the parent of the new wd_toast
 * @return pointer to the created wd_toast
 */
lv_obj_t * wd_toast_create(lv_obj_t * parent);
/**
 * wd_toast message text
 * @param obj   pointer to a wd_toast
 * @param text  text
 */
void wd_toast_set_message_text(lv_obj_t * wd_toast, const char * text);

/**
 * wd_toast distance value
 * @param obj   pointer to a wd_toast
 * @param value  value
 */
void wd_toast_set_distance_value(lv_obj_t * wd_toast, int32_t value);

/**
 * wd_toast icon src
 * @param obj   pointer to a wd_toast
 * @param src  src
 */
void wd_toast_set_icon_src(lv_obj_t * wd_toast, const void * src);

/**
 * wd_toast trigger
 * @param obj   pointer to a wd_toast

 */
void wd_toast_trigger(lv_obj_t * wd_toast);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*WD_TOAST_GEN_H*/