/**
 * @file wd_toast_gen.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "wd_toast_private_gen.h"
#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
    #include "src/core/lv_obj_class_private.h"
#else
    #include "lvgl/lvgl.h"
    #include "lvgl/src/core/lv_obj_class_private.h"
#endif
#include "../../navigation_ui.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  GLOBAL PROTOTYPES
 **********************/

void wd_toast_constructor_hook(lv_obj_t * obj);
void wd_toast_destructor_hook(lv_obj_t * obj);
void wd_toast_event_hook(lv_event_t * e);

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void wd_toast_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void wd_toast_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void wd_toast_event(const lv_obj_class_t * class_p, lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t wd_toast_class = {
    .base_class = &lv_obj_class,
    .constructor_cb = wd_toast_constructor,
    .destructor_cb = wd_toast_destructor,
    .event_cb = wd_toast_event,
    .instance_size = sizeof(wd_toast_t),
    .editable = 1,
    .name = "wd_toast"
};

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * wd_toast_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(&wd_toast_class, parent);
    lv_obj_class_init_obj(obj);

    return obj;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void wd_toast_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    LV_TRACE_OBJ_CREATE("begin");

    wd_toast_t * widget = (wd_toast_t *)obj;
    static lv_style_t style_toast;
    static lv_style_t style_main_message_text;
    static lv_style_t style_distance_text;
    static lv_style_t style_bar_main;
    static lv_style_t style_bar_indicator;
    static bool style_inited = false;

    if (!style_inited) {
        lv_style_init(&style_toast);
        lv_style_set_bg_color(&style_toast, COLOR_BLUE_DARK);
        lv_style_set_bg_opa(&style_toast, 255);
        lv_style_set_radius(&style_toast, 70);

        lv_style_init(&style_main_message_text);
        lv_style_set_text_font(&style_main_message_text, font_inter_bold_42);
        lv_style_set_text_color(&style_main_message_text, COLOR_TEXT_WHITE);

        lv_style_init(&style_distance_text);
        lv_style_set_text_font(&style_distance_text, font_inter_medium_33);
        lv_style_set_text_color(&style_distance_text, COLOR_TEXT_GREY);

        lv_style_init(&style_bar_main);
        lv_style_set_bg_color(&style_bar_main, COLOR_BLUE);
        lv_style_set_bg_opa(&style_bar_main, 255);
        lv_style_set_radius(&style_bar_main, 43);
        lv_style_set_text_font(&style_bar_main, font_inter_medium_40);
        lv_style_set_text_color(&style_bar_main, COLOR_TEXT_WHITE);

        lv_style_init(&style_bar_indicator);
        lv_style_set_bg_color(&style_bar_indicator, COLOR_BLUE_LIGHT);
        lv_style_set_radius(&style_bar_indicator, 0);

        style_inited = true;
    }
    lv_obj_set_width(obj, 450);
    lv_obj_set_height(obj, 265);

    lv_obj_t * container_0 = container_create(obj);
    lv_obj_set_width(container_0, lv_pct(100));
    lv_obj_set_height(container_0, lv_pct(100));
    widget->container_0 = container_0;
    lv_obj_add_style(container_0, &style_toast, 0);
    lv_obj_t * obj_toast_icon = lv_image_create(container_0);
    lv_obj_set_name(obj_toast_icon, "obj_toast_icon");
    lv_image_set_src(obj_toast_icon, img_school_crossing);
    lv_obj_set_align(obj_toast_icon, LV_ALIGN_TOP_RIGHT);
    lv_obj_set_x(obj_toast_icon, -20);
    lv_obj_set_y(obj_toast_icon, 24);
    widget->obj_toast_icon = obj_toast_icon;
    
    lv_obj_t * row_0 = row_create(container_0, 15);
    lv_obj_set_width(row_0, LV_SIZE_CONTENT);
    lv_obj_set_height(row_0, LV_SIZE_CONTENT);
    lv_obj_set_x(row_0, 38);
    lv_obj_set_y(row_0, 24);
    widget->row_0 = row_0;
    lv_obj_t * lb_toast_message = lv_label_create(row_0);
    lv_obj_set_name(lb_toast_message, "lb_toast_message");
    lv_label_set_text(lb_toast_message, "School crossing");
    widget->lb_toast_message = lb_toast_message;
    lv_obj_add_style(lb_toast_message, &style_main_message_text, 0);
    
    lv_obj_t * lb_toast_distance = lv_label_create(row_0);
    lv_obj_set_name(lb_toast_distance, "lb_toast_distance");
    lv_label_bind_text(lb_toast_distance, &subj_toast_distance, "In %d m");
    widget->lb_toast_distance = lb_toast_distance;
    lv_obj_add_style(lb_toast_distance, &style_distance_text, 0);
    
    lv_obj_t * obj_toast_btn_bar = lv_bar_create(container_0);
    lv_obj_set_name(obj_toast_btn_bar, "obj_toast_btn_bar");
    lv_obj_set_width(obj_toast_btn_bar, 400);
    lv_obj_set_height(obj_toast_btn_bar, 87);
    lv_obj_set_align(obj_toast_btn_bar, LV_ALIGN_BOTTOM_MID);
    lv_obj_set_y(obj_toast_btn_bar, -24);
    lv_bar_set_min_value(obj_toast_btn_bar, 0);
    lv_bar_set_max_value(obj_toast_btn_bar, 1000);
    widget->obj_toast_btn_bar = obj_toast_btn_bar;
    lv_obj_add_style(obj_toast_btn_bar, &style_bar_main, 0);
    lv_obj_add_style(obj_toast_btn_bar, &style_bar_indicator, LV_PART_INDICATOR);
    lv_obj_t * lv_label_0 = lv_label_create(obj_toast_btn_bar);
    lv_label_set_text(lv_label_0, "Close");
    lv_obj_set_align(lv_label_0, LV_ALIGN_CENTER);
    widget->lv_label_0 = lv_label_0;
    
    lv_obj_add_event_cb(obj_toast_btn_bar, on_toast_close_click_cb, LV_EVENT_CLICKED, NULL);


    wd_toast_constructor_hook(obj);

    LV_TRACE_OBJ_CREATE("finished");
}

static void wd_toast_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);

    wd_toast_destructor_hook(obj);
}

static void wd_toast_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res;

    /* Call the ancestor's event handler */
    res = lv_obj_event_base(&wd_toast_class, e);
    if(res != LV_RESULT_OK) return;

    wd_toast_event_hook(e);
}

