#include "fsm_manual.h"
#include "global.h"
#include "input_reading.h"
#include "led_display.h"

static int button1_flag = 0;
static int button2_flag = 0;
static int blink_led_state = 0;

void fsm_manual_mode(void) {
    // Xử lý nhấp nháy LED 2Hz (250ms)
    blink_counter++;
    if (blink_counter >= BLINK_INTERVAL) {
        blink_counter = 0;
        blink_led_state = !blink_led_state;

        if (current_mode == MODE_MODIFY_RED) {
            set_traffic_leds(blink_led_state, 0, 0, blink_led_state, 0, 0);
        } else if (current_mode == MODE_MODIFY_YELLOW) {
            set_traffic_leds(0, blink_led_state, 0, 0, blink_led_state, 0);
        } else if (current_mode == MODE_MODIFY_GREEN) {
            set_traffic_leds(0, 0, blink_led_state, 0, 0, blink_led_state);
        }
    }

    // Hiển thị mode và giá trị
    display_mode(current_mode);
    road2_display = current_mode;

    if (current_mode == MODE_MODIFY_RED) {
        road1_display = temp_red_duration;
    } else if (current_mode == MODE_MODIFY_YELLOW) {
        road1_display = temp_yellow_duration;
    } else if (current_mode == MODE_MODIFY_GREEN) {
        road1_display = temp_green_duration;
    }

    update_7seg_display();

    // Button 1: Tăng giá trị
    if (is_button_pressed(1)) {
        if (!button1_flag) {
            button1_flag = 1;

            if (current_mode == MODE_MODIFY_RED) {
                temp_red_duration++;
                if (temp_red_duration > MAX_DURATION) temp_red_duration = MIN_DURATION;
            } else if (current_mode == MODE_MODIFY_YELLOW) {
                temp_yellow_duration++;
                if (temp_yellow_duration > MAX_DURATION) temp_yellow_duration = MIN_DURATION;
            } else if (current_mode == MODE_MODIFY_GREEN) {
                temp_green_duration++;
                if (temp_green_duration > MAX_DURATION) temp_green_duration = MIN_DURATION;
            }
        }
    } else {
        button1_flag = 0;
    }

    // Button 2: Set giá trị
    if (is_button_pressed(2)) {
        if (!button2_flag) {
            button2_flag = 1;

            if (current_mode == MODE_MODIFY_RED) {
                red_duration = temp_red_duration;
            } else if (current_mode == MODE_MODIFY_YELLOW) {
                yellow_duration = temp_yellow_duration;
            } else if (current_mode == MODE_MODIFY_GREEN) {
                green_duration = temp_green_duration;
            }

        }
    } else {
        button2_flag = 0;
    }

}
