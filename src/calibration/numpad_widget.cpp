#include "calibration/numpad_widget.h"

lv_obj_t* popup;
lv_obj_t* text_area;

static void btn_ok_event_cb(lv_event_t * e)
{
    // Spawn new popup telling
    LoadCell* load_cell = static_cast<LoadCell*>(lv_event_get_user_data(e));
    const char* value = lv_textarea_get_text(text_area);

    // Spawn new popup telling the user to place the mass on the scale.
    float mass = std::stof(value);

    load_cell->calibrate(mass);

    lv_obj_del(popup);
    popup = nullptr;
}

/* --- Cancel button callback --- */
static void btn_cancel_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_obj_del(popup);
    popup = nullptr;
}

void show_numpad(const char* text, LoadCell* load_cell) {
    popup = lv_obj_create(lv_scr_act());
    lv_obj_set_size(popup, 480, 800);  // full screen
    lv_obj_set_style_bg_color(popup, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(popup, LV_OPA_40, 0);  // semi-transparent
    lv_obj_center(popup);

    // Main popup container
    lv_obj_t * win = lv_obj_create(popup);
    lv_obj_set_size(win, 350, 400);
    lv_obj_set_style_radius(win, 12, 0);
    lv_obj_set_style_bg_color(win, lv_color_hex(0xFFFFFF), 0);
    lv_obj_center(win);
    lv_obj_set_flex_flow(win, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_all(win, 10, 0);
    lv_obj_set_style_pad_row(win, 10, 0);

    // Text label
    lv_obj_t * lbl = lv_label_create(win);
    lv_label_set_text(lbl, text);
    lv_obj_set_style_text_font(lbl, &lv_font_montserrat_14, 0);
    lv_obj_set_style_text_align(lbl, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(lbl, LV_ALIGN_TOP_MID, 0, 0);

    // Text area
    text_area = lv_textarea_create(win);
    lv_obj_set_width(text_area, 275);
    lv_textarea_set_placeholder_text(text_area, "Enter value...");
    lv_textarea_set_one_line(text_area, true);
    lv_textarea_set_accepted_chars(text_area, "0123456789.");
    lv_textarea_set_max_length(text_area, 8);

    // Numpad
    lv_obj_t* kb = lv_keyboard_create(win);
    lv_keyboard_set_mode(kb, LV_KEYBOARD_MODE_NUMBER);
    lv_keyboard_set_textarea(kb, text_area);
    lv_obj_set_size(kb, 275, 150);

    lv_obj_t * row = lv_obj_create(win);
    lv_obj_set_size(row, 275, 100);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_bg_opa(row, LV_OPA_TRANSP, 0);
    lv_obj_set_style_pad_gap(row, 10, 0);
    lv_obj_center(row);

    // OK button
    lv_obj_t * btn_ok = lv_btn_create(row);
    lv_obj_set_size(btn_ok, lv_pct(50), LV_SIZE_CONTENT);
    lv_obj_t * lbl_ok = lv_label_create(btn_ok);
    lv_label_set_text(lbl_ok, "OK");
    lv_obj_center(lbl_ok);
    lv_obj_add_event_cb(btn_ok, btn_ok_event_cb, LV_EVENT_CLICKED, load_cell);

    // Cancel button
    lv_obj_t * btn_cancel = lv_btn_create(row);
    lv_obj_set_size(btn_cancel, lv_pct(50), LV_SIZE_CONTENT);
    lv_obj_t * lbl_cancel = lv_label_create(btn_cancel);
    lv_label_set_text(lbl_cancel, "Cancel");
    lv_obj_center(lbl_cancel);
    lv_obj_add_event_cb(btn_cancel, btn_cancel_event_cb, LV_EVENT_CLICKED, nullptr);
}