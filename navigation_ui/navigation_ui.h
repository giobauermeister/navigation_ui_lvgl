/**
 * @file navigation_ui.h
 */

#ifndef NAVIGATION_UI_H
#define NAVIGATION_UI_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "navigation_ui_gen.h"
#include "custom/ui_simulator.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/
typedef lv_obj_t *(*screen_create_cb_t)(void);

/**********************
 * GLOBAL VARIABLES
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Initialize the component library
 */
void navigation_ui_init(const char * asset_path);

void load_screen(screen_create_cb_t create_cb);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*NAVIGATION_UI_H*/