#include <lvgl.h>

lv_obj_t* t_popup;

void text_btn_ok_event_cb(lv_event_t *e) {
    LV_UNUSED(e);
    lv_obj_del(t_popup);
    t_popup = nullptr;
}

void show_text_popup(const char* text) {
    t_popup = lv_obj_create(lv_scr_act());
    lv_obj_set_size(t_popup, 480, 800);  // full screen
    lv_obj_set_style_bg_color(t_popup, lv_color_hex(0x000000), 0);
    lv_obj_set_style_bg_opa(t_popup, LV_OPA_40, 0);  // semi-transparent
    lv_obj_center(t_popup);

    // Main popup container
    lv_obj_t * win = lv_obj_create(t_popup);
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

    lv_obj_t * btn_ok = lv_btn_create(win);
    lv_obj_set_size(btn_ok, lv_pct(50), LV_SIZE_CONTENT);
    lv_obj_t * lbl_ok = lv_label_create(btn_ok);
    lv_label_set_text(lbl_ok, "OK");
    lv_obj_center(lbl_ok);
    lv_obj_add_event_cb(btn_ok, text_btn_ok_event_cb, LV_EVENT_CLICKED, nullptr);
}