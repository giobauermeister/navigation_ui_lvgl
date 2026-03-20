/**
 * @file ui_simulator.h
 */

#ifndef UI_SIMULATOR_H
#define UI_SIMULATOR_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "navigation_ui_gen.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/
void ui_simulator_init(void);
void ui_simulated_toast_distance_init(void);
void ui_simulated_toast_distance_stop(void);

/**********************
 *      MACROS
 **********************/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*UI_SIMULATOR_H*/
