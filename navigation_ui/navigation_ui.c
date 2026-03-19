/**
 * @file navigation_ui.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "navigation_ui.h"
#include "widgets/wd_toast/wd_toast.h"

#if defined(LV_EDITOR_PREVIEW)
// The Editor preview only compiles generated sources, so pull in custom sources here.
#include "custom/custom_preview_includes.h"
#endif

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void navigation_ui_init(const char * asset_path)
{
    navigation_ui_init_gen(asset_path);

    /* Add your own custom code here if needed */
}

void on_screen_main_click_cb(lv_event_t * e)
{
    LV_UNUSED(e);

    static const toast_type_t toast_types[] = {
        TOAST_TYPE_SPEED_CAMERA,
        TOAST_TYPE_SPEED_BUMPS,
        TOAST_TYPE_REDUCED_SPEED,
        TOAST_TYPE_TRAFFIC_LIGHT,
        TOAST_TYPE_SCHOOL_CROSSING
    };

    uint32_t idx = lv_rand(0, (uint32_t)(sizeof(toast_types) / sizeof(toast_types[0]) - 1U));
    wd_toast_trigger_type(toast_types[idx]);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
