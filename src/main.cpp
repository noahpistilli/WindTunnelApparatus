#include <Arduino.h>
#include <lvgl.h>
#include <Arduino_H7_Video.h>
#include <Arduino_GigaDisplayTouch.h>

#include "calibration/calibration_widget.h"
#include "runtime/runtime_widget.h"
#include "gfx_helpers.h"

Arduino_H7_Video Display(800, 480, GigaDisplayShield);
Arduino_GigaDisplayTouch TouchDetector;

void setup() {
    delay(3000);
    Serial.begin(9600);
    Display.begin();
    TouchDetector.begin();

    lv_init();
    init_title_object();
    lv_obj_t * screen = lv_obj_create(lv_scr_act());
    lv_obj_set_size(screen, Display.width(), Display.height());

    lv_obj_t* tv = lv_tabview_create(screen);
    lv_tabview_set_tab_bar_size(tv, 75);

    lv_obj_t* t1 = lv_tabview_add_tab(tv, "Calibration");
    lv_obj_t* t2 = lv_tabview_add_tab(tv, "Run");

    init_calibration_widget(t1);
    init_runtime_widget(t2);
}

void loop() {
    lv_timer_handler();
    delay(5);
}