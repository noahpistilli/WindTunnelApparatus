#include "calibration/calibration_widget.h"
#include "calibration/numpad_widget.h"
#include <gfx_helpers.h>
#include "step_motor.h"

static lv_obj_t *angle_label;
static lv_obj_t *arc;
static lv_obj_t *arc_label;
static int angle_of_attack = 0;
static StepMotor step_motor{};


static void update_angle_label() {
    lv_label_set_text_fmt(arc_label, "%" LV_PRId32 "%°", angle_of_attack);
    lv_arc_set_value(arc, angle_of_attack);
}

static void btn_up_event_cb(lv_event_t * e) {
    LV_UNUSED(e);
    if (angle_of_attack <= 20) {
        update_angle_label();
        angle_of_attack += 1;
        step_motor.rotate(1);
    }
}

static void btn_down_event_cb(lv_event_t * e) {
    LV_UNUSED(e);
    if (angle_of_attack >= -20) {
        angle_of_attack -= 1;
        update_angle_label();
        step_motor.rotate(-1);
    }
}

static void btn_calibration_cb(lv_event_t * e) {
    LoadCell* cell = static_cast<LoadCell*>(lv_event_get_user_data(e));
    show_numpad("Place known weight on scale and enter mass (g)", cell);
}

lv_obj_t* create_angle_arc(lv_obj_t *parent, lv_obj_t* cont_left) {
    lv_obj_t * cont_arc = lv_obj_create(parent);
    lv_obj_set_size(cont_arc, 180, 180);
    lv_obj_align_to(cont_arc, cont_left, LV_ALIGN_OUT_RIGHT_MID, 10, 0);
    lv_obj_set_style_bg_color(cont_arc, lv_color_hex(0xF5F5F5), 0);
    lv_obj_set_style_radius(cont_arc, 12, 0);
    lv_obj_center(cont_arc);

    // Actual arc
    arc = lv_arc_create(cont_arc);
    lv_obj_set_size(arc, 150, 150);
    lv_arc_set_rotation(arc, 135);
    lv_arc_set_bg_angles(arc, 0, 270);
    lv_arc_set_range(arc, -20, 20);
    lv_arc_set_value(arc, 0);
    lv_obj_center(arc);

    arc_label = lv_label_create(arc);
    lv_label_set_text(arc_label, "0°");
    lv_obj_center(arc_label);

    return cont_arc;
}

void create_load_cell_widget(lv_obj_t* parent, lv_obj_t* cont_left) {
    lv_obj_t *cont_right = lv_obj_create(parent);
    lv_obj_set_size(cont_right, 250, 260);
    lv_obj_align_to(cont_right, cont_left, LV_ALIGN_OUT_RIGHT_MID, 60, 0);
    lv_obj_set_style_bg_color(cont_right, lv_color_hex(0xF5F5F5), 0);
    lv_obj_set_style_radius(cont_right, 12, 0);
    lv_obj_set_style_pad_all(cont_right, 15, 0);
    lv_obj_set_style_pad_row(cont_right, 20, 0);
    lv_obj_set_flex_flow(cont_right, LV_FLEX_FLOW_COLUMN);

    lv_obj_t* calib_moment = lv_btn_create(cont_right);
    lv_obj_set_size(calib_moment, 200, 50);
    lv_obj_t* button_text_moment = lv_label_create(calib_moment);
    lv_label_set_text(button_text_moment, "Calibrate Moment");
    lv_obj_center(button_text_moment);
    lv_obj_add_event_cb(calib_moment, btn_calibration_cb, LV_EVENT_PRESSED, &moment_cell);

    lv_obj_t* calib_lift = lv_btn_create(cont_right);
    lv_obj_set_size(calib_lift, 200, 50);
    lv_obj_t* button_text_lift = lv_label_create(calib_lift);
    lv_label_set_text(button_text_lift, "Calibrate Lift");
    lv_obj_center(button_text_lift);
    // lv_obj_add_event_cb(tare_button, tare_button_cb, LV_EVENT_PRESSED, &load_cell);

    lv_obj_t* calib_drag = lv_btn_create(cont_right);
    lv_obj_set_size(calib_drag, 200, 50);
    lv_obj_t* button_text_drag = lv_label_create(calib_drag);
    lv_label_set_text(button_text_drag, "Calibrate Drag");
    lv_obj_center(button_text_drag);
    // lv_obj_add_event_cb(tare_button, tare_button_cb, LV_EVENT_PRESSED, &load_cell);


    /* Optional: adjust all text alignment */
    lv_obj_set_style_text_align(cont_right, LV_TEXT_ALIGN_LEFT, 0);
}

void create_angle_section(lv_obj_t *parent) {
    lv_obj_t *cont_left = lv_obj_create(parent);
    lv_obj_set_size(cont_left, 140, 280);

    // Title
    lv_obj_t* title = create_title(cont_left, "Angle of Attack");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 30);

    lv_obj_set_style_bg_color(cont_left, lv_color_hex(0xEEEEEE), 0);
    lv_obj_set_style_radius(cont_left, 12, 0);
    lv_obj_set_style_pad_all(cont_left, 10, 0);
    lv_obj_set_style_pad_row(cont_left, 20, 0);
    lv_obj_set_flex_flow(cont_left, LV_FLEX_FLOW_COLUMN);

    // Up Button
    lv_obj_t *btn_up = lv_btn_create(cont_left);
    lv_obj_set_size(btn_up, 100, 100);
    lv_obj_add_event_cb(btn_up, btn_up_event_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *label_up = lv_label_create(btn_up);
    lv_label_set_text(label_up, LV_SYMBOL_UP);
    lv_obj_center(label_up);

    // Down Button
    lv_obj_t *btn_down = lv_btn_create(cont_left);
    lv_obj_set_size(btn_down, 100, 100);
    lv_obj_add_event_cb(btn_down, btn_down_event_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *label_down = lv_label_create(btn_down);
    lv_label_set_text(label_down, LV_SYMBOL_DOWN);
    lv_obj_center(label_down);

    lv_obj_t *cont_arc = create_angle_arc(parent, cont_left);
    create_load_cell_widget(parent, cont_arc);
}


void init_calibration_widget(lv_obj_t *parent) {
    static lv_style_t style;
    lv_style_init(&style);
    lv_style_set_flex_flow(&style, LV_FLEX_FLOW_ROW_WRAP);
    lv_style_set_flex_main_place(&style, LV_FLEX_ALIGN_SPACE_EVENLY);
    lv_style_set_layout(&style, LV_LAYOUT_FLEX);

    lv_obj_center(parent);
    lv_obj_add_style(parent, &style, 0);

    create_angle_section(parent);
}

