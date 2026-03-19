/**
 * @file wd_toast.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "wd_toast_private_gen.h"
#include "../../navigation_ui.h"

/*********************
 *      DEFINES
 *********************/
#define WD_TOAST_BAR_UPDATE_INTERVAL_MS     20U
#define WD_TOAST_BAR_MAX_VALUE              100
#define WD_TOAST_DEFAULT_TIMEOUT_MS         10000U
#define WD_TOAST_ENTER_ANIM_DURATION_MS     300U
#define WD_TOAST_EXIT_ANIM_DURATION_MS      200U
#define WD_TOAST_EXPANDED_HEIGHT            202
#define WD_TOAST_COMPACT_HEIGHT             160
#define WD_TOAST_OFFSCREEN_MARGIN_Y         24
#define WD_TOAST_RUNTIME_NAME               "obj_wd_toast_runtime"
#define WD_TOAST_RUNTIME_VISIBLE_X          30
#define WD_TOAST_RUNTIME_VISIBLE_Y          (-15)

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    const char * message;
    const void * icon;
    int32_t distance;
} wd_toast_preset_t;

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void wd_toast_timer_cb(lv_timer_t * timer);
static void wd_toast_timer_stop(wd_toast_t * toast);
static lv_coord_t wd_toast_get_hidden_y(lv_obj_t * obj, lv_coord_t visible_y);
static void wd_toast_set_y_anim(void * obj, int32_t value);
static void wd_toast_start_enter_anim(wd_toast_t * toast);
static void wd_toast_start_exit_anim(wd_toast_t * toast);
static void wd_toast_enter_anim_completed_cb(lv_anim_t * anim);
static void wd_toast_exit_anim_completed_cb(lv_anim_t * anim);
static void wd_toast_close_btn_cb(lv_event_t * e);
static void wd_toast_close(wd_toast_t * toast);
static void wd_toast_set_bar_value(wd_toast_t * toast, int32_t value);
static void wd_toast_distance_observer_cb(lv_observer_t * observer, lv_subject_t * subject);
static void wd_toast_apply_distance_layout(wd_toast_t * toast, bool compact);
static int32_t wd_toast_get_subject_max_int(const lv_subject_t * subject);
static void wd_toast_sync_distance_state(wd_toast_t * toast, int32_t distance);
static void wd_toast_start_timeout_if_ready(wd_toast_t * toast);
static lv_obj_t * wd_toast_find_runtime(void);
static wd_toast_preset_t wd_toast_get_preset(toast_type_t toast_type);

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void wd_toast_constructor_hook(lv_obj_t * obj)
{
    wd_toast_t * toast = (wd_toast_t *)obj;

    toast->distance_value = 0;
    toast->timeout_ms = WD_TOAST_DEFAULT_TIMEOUT_MS;
    toast->started_tick = 0;
    toast->distance_observer = NULL;
    toast->timer = NULL;
    toast->visible_y = 0;
    toast->auto_delete = 0;
    toast->timeout_started = 0;
    toast->distance_zero_reached = 0;
    toast->is_visible = 0;
    toast->is_closing = 0;

    if(toast->obj_toast_btn_bar) {
        lv_bar_set_range(toast->obj_toast_btn_bar, 0, WD_TOAST_BAR_MAX_VALUE);
        lv_obj_add_event_cb(toast->obj_toast_btn_bar, wd_toast_close_btn_cb, LV_EVENT_CLICKED, obj);
    }

    toast->distance_observer = lv_subject_add_observer_obj(&subj_toast_distance, wd_toast_distance_observer_cb,
                                                           obj, toast);

    wd_toast_set_message_text(obj, "");
    wd_toast_set_distance_value(obj, toast->distance_value);
    wd_toast_apply_distance_layout(toast, false);
    wd_toast_set_bar_value(toast, 0);
    lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
}

void wd_toast_destructor_hook(lv_obj_t * obj)
{
    wd_toast_t * toast = (wd_toast_t *)obj;
    wd_toast_timer_stop(toast);
    lv_anim_delete(obj, wd_toast_set_y_anim);
}

void wd_toast_event_hook(lv_event_t * e)
{
    LV_UNUSED(e);
}

void wd_toast_set_message_text(lv_obj_t * wd_toast, const char * text)
{
    wd_toast_t * toast = (wd_toast_t *)wd_toast;
    if(toast == NULL || toast->lb_toast_message == NULL) return;

    lv_label_set_text(toast->lb_toast_message, text != NULL ? text : "");
}

void wd_toast_set_distance_value(lv_obj_t * wd_toast, int32_t value)
{
    wd_toast_t * toast = (wd_toast_t *)wd_toast;
    if(toast == NULL) return;

    toast->distance_value = value;
    if(toast->lb_toast_distance == NULL) return;

    lv_label_set_text_fmt(toast->lb_toast_distance, "In %d m", (int)value);
}

void wd_toast_set_icon_src(lv_obj_t * wd_toast, const void * src)
{
    wd_toast_t * toast = (wd_toast_t *)wd_toast;
    if(toast == NULL || toast->obj_toast_icon == NULL || src == NULL) return;

    lv_image_set_src(toast->obj_toast_icon, src);
}

void wd_toast_trigger(lv_obj_t * wd_toast)
{
    wd_toast_t * toast = (wd_toast_t *)wd_toast;
    if(toast == NULL) return;

    wd_toast_timer_stop(toast);
    lv_anim_delete(wd_toast, wd_toast_set_y_anim);

    toast->timeout_started = 0;
    toast->distance_zero_reached = 0;
    toast->is_closing = 0;
    wd_toast_apply_distance_layout(toast, false);

    lv_subject_set_int(&subj_toast_distance, wd_toast_get_subject_max_int(&subj_toast_distance));
    wd_toast_sync_distance_state(toast, lv_subject_get_int(&subj_toast_distance));

    if(lv_obj_has_flag(wd_toast, LV_OBJ_FLAG_HIDDEN) || !toast->is_visible) {
        lv_obj_t * parent = lv_obj_get_parent(wd_toast);
        if(parent) lv_obj_update_layout(parent);
        toast->visible_y = lv_obj_get_y_aligned(wd_toast);
    }

    wd_toast_set_bar_value(toast, 0);
    lv_obj_remove_flag(wd_toast, LV_OBJ_FLAG_HIDDEN);
    wd_toast_start_enter_anim(toast);
}

void wd_toast_trigger_type(toast_type_t toast_type)
{
    lv_obj_t * existing = wd_toast_find_runtime();
    if(existing != NULL) {
        lv_obj_delete(existing);
    }

    wd_toast_preset_t preset = wd_toast_get_preset(toast_type);
    lv_obj_t * wd_toast = wd_toast_create(lv_layer_top());
    if(wd_toast == NULL) return;

    lv_obj_set_name(wd_toast, WD_TOAST_RUNTIME_NAME);
    lv_obj_align(wd_toast, LV_ALIGN_BOTTOM_LEFT, WD_TOAST_RUNTIME_VISIBLE_X, WD_TOAST_RUNTIME_VISIBLE_Y);

    wd_toast_t * toast = (wd_toast_t *)wd_toast;
    toast->auto_delete = 1;

    wd_toast_set_message_text(wd_toast, preset.message);
    wd_toast_set_distance_value(wd_toast, preset.distance);
    wd_toast_set_icon_src(wd_toast, preset.icon);

    wd_toast_trigger(wd_toast);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/
static void wd_toast_timer_cb(lv_timer_t * timer)
{
    wd_toast_t * toast = (wd_toast_t *)timer->user_data;
    if(toast == NULL || !lv_obj_is_valid((lv_obj_t *)toast)) return;

    uint32_t elapsed = lv_tick_elaps(toast->started_tick);
    if(elapsed >= toast->timeout_ms) {
        wd_toast_set_bar_value(toast, WD_TOAST_BAR_MAX_VALUE);
        wd_toast_close(toast);
        return;
    }

    int32_t value = (int32_t)((elapsed * WD_TOAST_BAR_MAX_VALUE + (toast->timeout_ms - 1U)) / toast->timeout_ms);
    wd_toast_set_bar_value(toast, value);
}

static void wd_toast_timer_stop(wd_toast_t * toast)
{
    if(toast == NULL || toast->timer == NULL) return;

    lv_timer_delete(toast->timer);
    toast->timer = NULL;
}

static lv_coord_t wd_toast_get_hidden_y(lv_obj_t * obj, lv_coord_t visible_y)
{
    lv_obj_t * parent = lv_obj_get_parent(obj);
    if(parent) lv_obj_update_layout(parent);

    return (lv_coord_t)(visible_y + lv_obj_get_height(obj) + WD_TOAST_OFFSCREEN_MARGIN_Y);
}

static void wd_toast_set_y_anim(void * obj, int32_t value)
{
    lv_obj_set_y((lv_obj_t *)obj, (lv_coord_t)value);
}

static void wd_toast_start_enter_anim(wd_toast_t * toast)
{
    lv_obj_t * obj = (lv_obj_t *)toast;
    lv_coord_t hidden_y = wd_toast_get_hidden_y(obj, toast->visible_y);

    toast->is_visible = 1;
    toast->is_closing = 0;

    lv_obj_set_y(obj, hidden_y);

    lv_anim_t anim;
    lv_anim_init(&anim);
    lv_anim_set_var(&anim, obj);
    lv_anim_set_exec_cb(&anim, wd_toast_set_y_anim);
    lv_anim_set_values(&anim, hidden_y, toast->visible_y);
    lv_anim_set_duration(&anim, WD_TOAST_ENTER_ANIM_DURATION_MS);
    lv_anim_set_path_cb(&anim, lv_anim_path_overshoot);
    lv_anim_set_completed_cb(&anim, wd_toast_enter_anim_completed_cb);
    lv_anim_start(&anim);
}

static void wd_toast_start_exit_anim(wd_toast_t * toast)
{
    lv_obj_t * obj = (lv_obj_t *)toast;

    toast->is_closing = 1;

    lv_anim_t anim;
    lv_anim_init(&anim);
    lv_anim_set_var(&anim, obj);
    lv_anim_set_exec_cb(&anim, wd_toast_set_y_anim);
    lv_anim_set_values(&anim, lv_obj_get_y_aligned(obj), wd_toast_get_hidden_y(obj, toast->visible_y));
    lv_anim_set_duration(&anim, WD_TOAST_EXIT_ANIM_DURATION_MS);
    lv_anim_set_path_cb(&anim, lv_anim_path_ease_in);
    lv_anim_set_completed_cb(&anim, wd_toast_exit_anim_completed_cb);
    lv_anim_start(&anim);
}

static void wd_toast_enter_anim_completed_cb(lv_anim_t * anim)
{
    wd_toast_t * toast = (wd_toast_t *)anim->var;
    if(toast == NULL || !lv_obj_is_valid((lv_obj_t *)toast) || toast->is_closing) return;

    wd_toast_start_timeout_if_ready(toast);
}

static void wd_toast_exit_anim_completed_cb(lv_anim_t * anim)
{
    wd_toast_t * toast = (wd_toast_t *)anim->var;
    lv_obj_t * obj = (lv_obj_t *)toast;
    if(toast == NULL || !lv_obj_is_valid(obj)) return;

    if(toast->auto_delete) {
        lv_obj_delete_async(obj);
        return;
    }

    lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_y(obj, toast->visible_y);
    toast->timeout_started = 0;
    toast->distance_zero_reached = 0;
    wd_toast_apply_distance_layout(toast, false);
    wd_toast_set_bar_value(toast, 0);

    toast->is_visible = 0;
    toast->is_closing = 0;
}

static void wd_toast_close_btn_cb(lv_event_t * e)
{
    wd_toast_t * toast = (wd_toast_t *)lv_event_get_user_data(e);
    wd_toast_close(toast);
}

static void wd_toast_close(wd_toast_t * toast)
{
    if(toast == NULL) return;

    wd_toast_timer_stop(toast);
    if(!toast->is_visible || toast->is_closing) {
        wd_toast_set_bar_value(toast, 0);
        return;
    }

    wd_toast_set_bar_value(toast, 0);
    lv_anim_delete((lv_obj_t *)toast, wd_toast_set_y_anim);
    wd_toast_start_exit_anim(toast);
}

static void wd_toast_set_bar_value(wd_toast_t * toast, int32_t value)
{
    if(toast == NULL || toast->obj_toast_btn_bar == NULL) return;

    lv_bar_set_value(toast->obj_toast_btn_bar, value, LV_ANIM_OFF);
}

static void wd_toast_distance_observer_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    wd_toast_t * toast = (wd_toast_t *)lv_observer_get_user_data(observer);
    if(toast == NULL || !lv_obj_is_valid((lv_obj_t *)toast)) return;

    wd_toast_sync_distance_state(toast, lv_subject_get_int(subject));
}

static void wd_toast_apply_distance_layout(wd_toast_t * toast, bool compact)
{
    lv_obj_t * obj = (lv_obj_t *)toast;
    if(toast == NULL || !lv_obj_is_valid(obj)) return;

    if(toast->lb_toast_distance) {
        if(compact) lv_obj_add_flag(toast->lb_toast_distance, LV_OBJ_FLAG_HIDDEN);
        else lv_obj_remove_flag(toast->lb_toast_distance, LV_OBJ_FLAG_HIDDEN);
    }

    lv_obj_set_height(obj, compact ? WD_TOAST_COMPACT_HEIGHT : WD_TOAST_EXPANDED_HEIGHT);

    lv_obj_t * parent = lv_obj_get_parent(obj);
    if(parent) lv_obj_update_layout(parent);
}

static int32_t wd_toast_get_subject_max_int(const lv_subject_t * subject)
{
    if(subject == NULL || subject->type != LV_SUBJECT_TYPE_INT) return 0;

    return subject->max_value.num;
}

static void wd_toast_sync_distance_state(wd_toast_t * toast, int32_t distance)
{
    if(toast == NULL) return;

    toast->distance_value = distance;

    if(distance == 0) {
        toast->distance_zero_reached = 1;
        wd_toast_apply_distance_layout(toast, true);
        wd_toast_start_timeout_if_ready(toast);
        return;
    }

    if(!toast->distance_zero_reached) {
        wd_toast_apply_distance_layout(toast, false);
    }
}

static void wd_toast_start_timeout_if_ready(wd_toast_t * toast)
{
    if(toast == NULL) return;
    if(!toast->distance_zero_reached || toast->timeout_started) return;
    if(!toast->is_visible || toast->is_closing) return;

    toast->started_tick = lv_tick_get();
    toast->timer = lv_timer_create(wd_toast_timer_cb, WD_TOAST_BAR_UPDATE_INTERVAL_MS, toast);
    toast->timeout_started = 1;
}

static lv_obj_t * wd_toast_find_runtime(void)
{
    return lv_obj_find_by_name(lv_layer_top(), WD_TOAST_RUNTIME_NAME);
}

static wd_toast_preset_t wd_toast_get_preset(toast_type_t toast_type)
{
    wd_toast_preset_t preset = {
        .message = "Speed camera",
        .icon = img_speed_camera,
        .distance = 250
    };

    switch(toast_type) {
    case TOAST_TYPE_SPEED_CAMERA:
        break;
    case TOAST_TYPE_SPEED_BUMPS:
        preset.message = "Speed bumps";
        preset.icon = img_speed_bump;
        break;
    case TOAST_TYPE_REDUCED_SPEED:
        preset.message = "Reduced speed";
        preset.icon = img_reduced_speed;
        break;
    case TOAST_TYPE_TRAFFIC_LIGHT:
        preset.message = "Traffic light";
        preset.icon = img_traffic_light;
        break;
    case TOAST_TYPE_SCHOOL_CROSSING:
        preset.message = "School crossing";
        preset.icon = img_school_crossing;
        break;
    default:
        break;
    }

    return preset;
}
