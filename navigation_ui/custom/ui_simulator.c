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
#define DISTANCE_ANIM_INTERVAL  1500
#define DISTANCE_STEP           50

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
static bool toast_distance_sim_enabled;

/**********************
 *   GLOBAL VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/
void ui_simulator_init(void)
{
    toast_distance_sim_enabled = true;
}

void ui_simulated_toast_distance_init(void)
{
#if ANIMATE_DISTANCE
    if(!toast_distance_sim_enabled) return;
    lv_subject_set_int(&subj_toast_distance, 250);
    if(distance_sim_timer) {
        lv_timer_delete(distance_sim_timer);
        distance_sim_timer = NULL;
    }
    distance_sim_timer = lv_timer_create(distance_sim_timer_cb, DISTANCE_ANIM_INTERVAL, NULL);
#endif
}

void ui_simulated_toast_distance_stop(void)
{
#if ANIMATE_DISTANCE
    if(!toast_distance_sim_enabled) return;
    if(distance_sim_timer) {
        lv_timer_delete(distance_sim_timer);
        distance_sim_timer = NULL;
    }
#endif
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void distance_sim_timer_cb(lv_timer_t * timer)
{
    LV_UNUSED(timer);

    int32_t distance = lv_subject_get_int(&subj_toast_distance);
    distance -= DISTANCE_STEP;
    if(distance <= 0) {
        distance = 0;
        lv_subject_set_int(&subj_toast_distance, distance);
        lv_timer_delete(distance_sim_timer);
        distance_sim_timer = NULL;
        return;
    }

    lv_subject_set_int(&subj_toast_distance, distance);
}
