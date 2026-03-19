/**
 * @file wd_toast_private_gen.h
 *
 */

#ifndef WD_TOAST_PRIVATE_H
#define WD_TOAST_PRIVATE_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl_private.h"
#else
    #include "lvgl/lvgl_private.h"
#endif
#include "wd_toast.h"

/*********************
 *      DEFINES
 *********************/

#ifndef WD_TOAST_USER_DATA
#define WD_TOAST_USER_DATA
#endif

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_obj_t obj;  /* Base widget to extend */
    lv_obj_t * container_0;
    lv_obj_t * obj_toast_icon;
    lv_obj_t * row_0;
    lv_obj_t * lb_toast_message;
    lv_obj_t * lb_toast_distance;
    lv_obj_t * obj_toast_btn_bar;
    lv_obj_t * lv_label_0;
    WD_TOAST_USER_DATA
} wd_toast_t;

extern const lv_obj_class_t wd_toast_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

#if LV_USE_XML
    void wd_toast_register(void);
#endif

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*WD_TOAST_PRIVATE_H*/