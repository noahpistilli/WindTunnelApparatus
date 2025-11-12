#pragma once

#include <HX711.h>
#include <Arduino.h>

class LoadCell;
extern LoadCell moment_cell;
extern LoadCell drag_cell;
extern LoadCell lift_cell;

class LoadCell final : public HX711 {
public:
    LoadCell(int clock_pin, int data_pin) {
        begin(data_pin, clock_pin);

        // Accurate enough scale for boot, you should calibrate it though using the feature.
        set_scale(17782/119.0f);
        tare();
    }

    float get_value() {
        const float value = get_units();
        power_down();
        delay(100);
        power_up();
        return value;
    }

    void calibrate(float mass) {
        set_scale();
        tare();
        float res = get_units(10);
        set_scale(res/mass);
    }
};