/**
 * @file ui_simulator.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "navigation_ui.h"
#include "ui_simulator.h"

/*********************
 *      DEFINES
 *********************/

#define ANIMATE_DISTANCE        1
#define DISTANCE_ANIM_INTERVAL  1000

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void distance_sim_timer_cb(lv_timer_t * timer);

/**********************
 *  STATIC VARIABLES
 **********************/
static lv_timer_t * distance_sim_timer;

/**********************
 *   GLOBAL VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/
void app_simulator_init(void)
{
#if ANIMATE_DISTANCE
    // create timer to animate distance value
    lv_subject_set_int(&subj_toast_distance, 250);
    if(distance_sim_timer) {
        lv_timer_delete(distance_sim_timer);
        distance_sim_timer = NULL;
    }
    distance_sim_timer = lv_timer_create(distance_sim_timer_cb, DISTANCE_ANIM_INTERVAL, NULL);
#endif

}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void distance_sim_timer_cb(lv_timer_t * timer)
{
    LV_UNUSED(timer);

    lv_subject_set_int(&subj_toast_distance, );
}
