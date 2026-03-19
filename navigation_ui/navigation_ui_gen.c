/**
 * @file navigation_ui_gen.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "navigation_ui_gen.h"

#if LV_USE_XML
#include "widgets/wd_toast/wd_toast_private_gen.h"
#endif /* LV_USE_XML */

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

/*----------------
 * Translations
 *----------------*/

/**********************
 *  GLOBAL VARIABLES
 **********************/

/*--------------------
 *  Permanent screens
 *-------------------*/

/*----------------
 * Fonts
 *----------------*/

lv_font_t * font_inter_medium_23;
extern lv_font_t font_inter_medium_23_data;
lv_font_t * font_inter_medium_30;
extern lv_font_t font_inter_medium_30_data;
lv_font_t * font_inter_bold_32;
extern lv_font_t font_inter_bold_32_data;

/*----------------
 * Images
 *----------------*/

const void * img_background;
extern const void * img_background_data;
const void * img_speed_camera;
extern const void * img_speed_camera_data;
const void * img_speed_bump;
extern const void * img_speed_bump_data;
const void * img_reduced_speed;
extern const void * img_reduced_speed_data;
const void * img_traffic_light;
extern const void * img_traffic_light_data;
const void * img_school_crossing;
extern const void * img_school_crossing_data;

/*----------------
 * Global styles
 *----------------*/

/*----------------
 * Subjects
 *----------------*/

lv_subject_t subj_toast_distance;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void navigation_ui_init_gen(const char * asset_path)
{
    char buf[256];


    /*----------------
     * Fonts
     *----------------*/

    /* get font 'font_inter_medium_23' from a C array */
    font_inter_medium_23 = &font_inter_medium_23_data;
    /* get font 'font_inter_medium_30' from a C array */
    font_inter_medium_30 = &font_inter_medium_30_data;
    /* get font 'font_inter_bold_32' from a C array */
    font_inter_bold_32 = &font_inter_bold_32_data;


    /*----------------
     * Images
     *----------------*/
    img_background = &img_background_data;
    img_speed_camera = &img_speed_camera_data;
    img_speed_bump = &img_speed_bump_data;
    img_reduced_speed = &img_reduced_speed_data;
    img_traffic_light = &img_traffic_light_data;
    img_school_crossing = &img_school_crossing_data;

    /*----------------
     * Global styles
     *----------------*/

    /*----------------
     * Subjects
     *----------------*/
    lv_subject_init_int(&subj_toast_distance, 250);
    lv_subject_set_min_value_int(&subj_toast_distance, 0);
    lv_subject_set_max_value_int(&subj_toast_distance, 250);

    /*----------------
     * Translations
     *----------------*/

#if LV_USE_XML
    /* Register widgets */
    wd_toast_register();

    /* Register fonts */
    lv_xml_register_font(NULL, "font_inter_medium_23", font_inter_medium_23);
    lv_xml_register_font(NULL, "font_inter_medium_30", font_inter_medium_30);
    lv_xml_register_font(NULL, "font_inter_bold_32", font_inter_bold_32);

    /* Register subjects */
    lv_xml_register_subject(NULL, "subj_toast_distance", &subj_toast_distance);

    /* Register callbacks */
    lv_xml_register_event_cb(NULL, "on_toast_close_click_cb", on_toast_close_click_cb);
    lv_xml_register_event_cb(NULL, "on_screen_main_click_cb", on_screen_main_click_cb);
#endif

    /* Register all the global assets so that they won't be created again when globals.xml is parsed.
     * While running in the editor skip this step to update the preview when the XML changes */
#if LV_USE_XML && !defined(LV_EDITOR_PREVIEW)
    /* Register images */
    lv_xml_register_image(NULL, "img_background", img_background);
    lv_xml_register_image(NULL, "img_speed_camera", img_speed_camera);
    lv_xml_register_image(NULL, "img_speed_bump", img_speed_bump);
    lv_xml_register_image(NULL, "img_reduced_speed", img_reduced_speed);
    lv_xml_register_image(NULL, "img_traffic_light", img_traffic_light);
    lv_xml_register_image(NULL, "img_school_crossing", img_school_crossing);
#endif

#if LV_USE_XML == 0
    /*--------------------
     *  Permanent screens
     *-------------------*/
    /* If XML is enabled it's assumed that the permanent screens are created
     * manaully from XML using lv_xml_create() */
#endif
}

/* Callbacks */
#if defined(LV_EDITOR_PREVIEW)
void __attribute__((weak)) on_toast_close_click_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("on_toast_close_click_cb was called\n");
}
void __attribute__((weak)) on_screen_main_click_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("on_screen_main_click_cb was called\n");
}
#endif

/**********************
 *   STATIC FUNCTIONS
 **********************/