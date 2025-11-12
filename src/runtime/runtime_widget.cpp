#include <lvgl.h>
#include "load_cell.h"

struct LoadCellCallback {
    LoadCellCallback(LoadCell* load_cell, lv_obj_t* force_label, lv_obj_t*  grams_label) : load_cell(load_cell), force_label(force_label), grams_label(grams_label) {}

    LoadCell* load_cell;
    lv_obj_t* force_label;
    lv_obj_t* grams_label;
};

static void update_load_cell_cb(lv_timer_t *timer) {
    LV_UNUSED(timer);
    const LoadCellCallback* cell = static_cast<LoadCellCallback*>(lv_timer_get_user_data(timer));
    float sensor_val = cell->load_cell->get_value();

    char force_buf[32];
    snprintf(force_buf, sizeof(force_buf), "Force: %.2f N", (sensor_val/1000)*9.81);
    lv_label_set_text(cell->force_label, force_buf);

    char grams_buf[32];
    snprintf(grams_buf, sizeof(grams_buf), "Grams: %.2f g", sensor_val);
    lv_label_set_text(cell->grams_label, grams_buf);
}

static void tare_button_cb(lv_event_t *e) {
    LoadCell* cell = static_cast<LoadCell*>(lv_event_get_user_data(e));
    cell->tare();
}

void _create_load_cell_widget(lv_obj_t* parent, const char* title, LoadCell& load_cell) {
    lv_obj_t *cont_right = lv_obj_create(parent);
    lv_obj_set_size(cont_right, 200, 200);
    lv_obj_set_style_bg_color(cont_right, lv_color_hex(0xEEEEEE), 0);
    lv_obj_set_style_radius(cont_right, 12, 0);
    lv_obj_set_style_pad_all(cont_right, 10, 0);
    lv_obj_set_style_pad_row(cont_right, 20, 0);
    lv_obj_set_flex_flow(cont_right, LV_FLEX_FLOW_COLUMN);

    /* --- Row 1: Angle Label --- */
    lv_obj_t* angle_label = lv_label_create(cont_right);
    lv_label_set_text(angle_label, title);
    lv_obj_set_style_text_font(angle_label, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_color(angle_label, lv_color_hex(0x0044AA), 0);

    /* --- Row 2: Placeholder Label --- */
    lv_obj_t *row2 = lv_label_create(cont_right);
    lv_label_set_text(row2, "Force: 0 N");

    /* --- Row 3: Placeholder Label --- */
    lv_obj_t *row3 = lv_label_create(cont_right);
    lv_label_set_text(row3, "Mass: 0 g");

    LoadCellCallback* cb = new LoadCellCallback(&load_cell, row2, row3);
    lv_timer_create(update_load_cell_cb, 1000, cb);

    lv_obj_t* tare_button = lv_btn_create(cont_right);
    lv_obj_set_size(tare_button, 150, 50);
    lv_obj_t* button_text = lv_label_create(tare_button);
    lv_label_set_text(button_text, "Tare");
    lv_obj_center(button_text);
    lv_obj_add_event_cb(tare_button, tare_button_cb, LV_EVENT_PRESSED, &load_cell);

    /* Optional: adjust all text alignment */
    lv_obj_set_style_text_align(cont_right, LV_TEXT_ALIGN_LEFT, 0);
}

void init_runtime_widget(lv_obj_t *parent) {
    static lv_style_t style;
    lv_style_init(&style);
    lv_style_set_flex_flow(&style, LV_FLEX_FLOW_ROW_WRAP);
    lv_style_set_flex_main_place(&style, LV_FLEX_ALIGN_SPACE_EVENLY);
    lv_style_set_layout(&style, LV_LAYOUT_FLEX);

    lv_obj_center(parent);
    lv_obj_add_style(parent, &style, 0);

    _create_load_cell_widget(parent, "Moment", moment_cell);
    _create_load_cell_widget(parent, "Drag" ,drag_cell);
    _create_load_cell_widget(parent, "Lift", lift_cell);
}