/**
 * @file row_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "row_gen.h"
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

lv_obj_t * row_create(lv_obj_t * parent, int32_t space)
{
    LV_TRACE_OBJ_CREATE("begin");

    lv_obj_t * container_0 = container_create(parent);
    lv_obj_set_name_static(container_0, "row_#");
    lv_obj_set_style_layout(container_0, LV_LAYOUT_FLEX, 0);
    lv_obj_set_flex_flow(container_0, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(container_0, space, 0);

    LV_TRACE_OBJ_CREATE("finished");

    return container_0;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

