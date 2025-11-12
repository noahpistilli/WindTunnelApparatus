#include "gfx_helpers.h"

static lv_style_t style_title;

void init_title_object() {
    lv_style_init(&style_title);
    lv_style_set_text_font(&style_title, &lv_font_montserrat_14);
    lv_style_set_text_color(&style_title, lv_color_black());
}

lv_obj_t* create_title(lv_obj_t * parent, const char * text)
{
    lv_obj_t *title = lv_label_create(parent);
    lv_label_set_text(title, text);
    static lv_style_t style_title;
    lv_style_init(&style_title);
    lv_style_set_text_font(&style_title, &lv_font_montserrat_14);
    lv_style_set_text_color(&style_title, lv_color_hex(0x222222));
    lv_obj_add_style(title, &style_title, 0);

    return title;
}