#include "fsm_automatic.h"
#include "global.h"
#include "led_display.h"

void fsm_automatic_mode(void) {
    display_mode(current_mode);

    // Tăng counter TRƯỚC
    timer_counter++;

    // Tính elapsed (làm tròn lên)
    int elapsed_seconds = (timer_counter + ONE_SECOND - 1) / ONE_SECOND;

    switch(traffic_state) {
        case STATE_RED_GREEN:
            set_traffic_leds(1, 0, 0, 0, 0, 1);

            // Tính thời gian còn lại
            road1_display = red_duration - elapsed_seconds + 1;
            road2_display = green_duration - elapsed_seconds + 1;

            if (road1_display < 1) road1_display = 1;
            if (road2_display < 1) road2_display = 1;

            if (timer_counter >= green_duration * ONE_SECOND) {
                timer_counter = 0;
                traffic_state = STATE_RED_YELLOW;
            }
            break;

        case STATE_RED_YELLOW:
            set_traffic_leds(1, 0, 0, 0, 1, 0);

            road1_display = (red_duration - green_duration) - elapsed_seconds + 1;
            road2_display = yellow_duration - elapsed_seconds + 1;

            if (road1_display < 1) road1_display = 1;
            if (road2_display < 1) road2_display = 1;

            if (timer_counter >= yellow_duration * ONE_SECOND) {
                timer_counter = 0;
                traffic_state = STATE_GREEN_RED;
            }
            break;

        case STATE_GREEN_RED:
            set_traffic_leds(0, 0, 1, 1, 0, 0);

            road1_display = green_duration - elapsed_seconds + 1;
            road2_display = red_duration - elapsed_seconds + 1;

            if (road1_display < 1) road1_display = 1;
            if (road2_display < 1) road2_display = 1;

            if (timer_counter >= green_duration * ONE_SECOND) {
                timer_counter = 0;
                traffic_state = STATE_YELLOW_RED;
            }
            break;

        case STATE_YELLOW_RED:
            set_traffic_leds(0, 1, 0, 1, 0, 0);

            road1_display = yellow_duration - elapsed_seconds + 1;
            road2_display = (red_duration - green_duration) - elapsed_seconds + 1;

            if (road1_display < 1) road1_display = 1;
            if (road2_display < 1) road2_display = 1;

            if (timer_counter >= yellow_duration * ONE_SECOND) {
                timer_counter = 0;
                traffic_state = STATE_RED_GREEN;
            }
            break;
    }

    update_7seg_display();
}
