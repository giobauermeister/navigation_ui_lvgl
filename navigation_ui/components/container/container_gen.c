/**
 * @file container_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "container_gen.h"
#include "../../navigation_ui.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * container_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_container;

    static bool style_inited = false;

    if (!style_inited) {
        lv_style_init(&style_container);
        lv_style_set_bg_opa(&style_container, 0);
        lv_style_set_border_width(&style_container, 0);
        lv_style_set_pad_all(&style_container, 0);
        lv_style_set_radius(&style_container, 0);

        style_inited = true;
    }

    lv_obj_t * lv_obj_0 = lv_obj_create(parent);
    lv_obj_set_name_static(lv_obj_0, "container_#");

    lv_obj_add_style(lv_obj_0, &style_container, 0);

    LV_TRACE_OBJ_CREATE("finished");

    return lv_obj_0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

