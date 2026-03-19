/**
 * @file wd_toast.h
 *
 */

#ifndef WD_TOAST_H
#define WD_TOAST_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "wd_toast_gen.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/
/**
 * Trigger a toast on the top layer from a toast type preset.
 * A previous runtime toast is deleted before a new one is created.
 * @param toast_type toast type preset
 */
void wd_toast_trigger_type(toast_type_t toast_type);

/**********************
 *      MACROS
 **********************/

#define WD_TOAST_USER_DATA        \
    toast_type_t toast_type;      \
    int32_t distance_value;       \
    uint32_t timeout_ms;          \
    uint32_t started_tick;        \
    lv_observer_t * distance_observer; \
    lv_timer_t * timer;           \
    lv_coord_t visible_y;         \
    uint8_t auto_delete;          \
    uint8_t timeout_started;      \
    uint8_t distance_zero_reached; \
    uint8_t is_visible;           \
    uint8_t is_closing;

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*WD_TOAST_H*/
