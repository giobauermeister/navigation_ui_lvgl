/**
 * @file navigation_ui.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "navigation_ui.h"
#include "custom/ui_simulator.h"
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
static void delete_screen_on_unload_cb(lv_event_t *e);

/**********************
 *  STATIC VARIABLES
 **********************/
static uint32_t s_next_toast_type_idx = 0;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void navigation_ui_init(const char * asset_path)
{
    navigation_ui_init_gen(asset_path);
    ui_simulator_init();

    /* Add your own custom code here if needed */
#if defined(LV_EDITOR_PREVIEW)
    ui_simulator_init();
#endif

#if !defined(LV_EDITOR_PREVIEW)
    load_screen(screen_main_create);
#endif
}

void load_screen(screen_create_cb_t create_cb)
{
    if (create_cb == NULL)
        return;

    lv_obj_t *new_screen = create_cb();
    if (new_screen == NULL)
    {
        LV_LOG_ERROR("load_screen: create_cb returned NULL");
        return;
    }

    lv_obj_add_event_cb(new_screen, delete_screen_on_unload_cb, LV_EVENT_SCREEN_UNLOADED, NULL);
    lv_screen_load_anim(new_screen, LV_SCREEN_LOAD_ANIM_NONE, 0, 0, false);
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
    const uint32_t toast_type_count = (uint32_t)(sizeof(toast_types) / sizeof(toast_types[0]));
    toast_type_t toast_type = toast_types[s_next_toast_type_idx];

    s_next_toast_type_idx = (s_next_toast_type_idx + 1U) % toast_type_count;

    ui_simulated_toast_distance_init();
    wd_toast_trigger_type(toast_type);
}

void on_toast_close_click_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    ui_simulated_toast_distance_stop();
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void delete_screen_on_unload_cb(lv_event_t *e)
{
    lv_obj_delete(lv_event_get_target_obj(e));
}
