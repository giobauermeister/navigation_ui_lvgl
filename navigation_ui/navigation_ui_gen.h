/**
 * @file navigation_ui_gen.h
 */

#ifndef NAVIGATION_UI_GEN_H
#define NAVIGATION_UI_GEN_H

#ifndef UI_SUBJECT_STRING_LENGTH
#define UI_SUBJECT_STRING_LENGTH 256
#endif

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



/*********************
 *      DEFINES
 *********************/

#define COLOR_BLUE lv_color_hex(0x3178C2)

#define COLOR_BLUE_DARK lv_color_hex(0x1F2C3C)

#define COLOR_BLUE_LIGHT lv_color_hex(0x57A7FA)

#define COLOR_TEXT_WHITE lv_color_hex(0xFFFFFF)

#define COLOR_TEXT_GREY lv_color_hex(0x9C9C9C)

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/*-------------------
 * Permanent screens
 *------------------*/

/*----------------
 * Global styles
 *----------------*/

/*----------------
 * Fonts
 *----------------*/

extern lv_font_t * font_inter_medium_23;

extern lv_font_t * font_inter_medium_30;

extern lv_font_t * font_inter_bold_32;

/*----------------
 * Images
 *----------------*/

extern const void * img_background;
extern const void * img_speed_camera;
extern const void * img_speed_bump;
extern const void * img_reduced_speed;
extern const void * img_traffic_light;
extern const void * img_school_crossing;

/*----------------
 * Subjects
 *----------------*/

extern lv_subject_t subj_toast_distance;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/*----------------
 * Event Callbacks
 *----------------*/

void on_toast_close_click_cb(lv_event_t * e);
void on_screen_main_click_cb(lv_event_t * e);

/**
 * Initialize the component library
 */

void navigation_ui_init_gen(const char * asset_path);

/**********************
 *      MACROS
 **********************/

/**********************
 *   POST INCLUDES
 **********************/

/*Include all the widgets, components and screens of this library*/
#include "components/container/container_gen.h"
#include "components/row/row_gen.h"
#include "screens/screen_main/screen_main_gen.h"
#include "widgets/wd_toast/wd_toast_gen.h"

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*NAVIGATION_UI_GEN_H*/