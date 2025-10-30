#include "input_processing.h"
#include "global.h"
#include "input_reading.h"
#include "fsm_automatic.h"
#include "fsm_manual.h"

static int button0_flag = 0;

void fsm_for_input_processing(void) {
    // Only run every 10ms when flag is set
    if (fsm_run_flag == 0) return;
    fsm_run_flag = 0;

    // Button 0: Mode selection (with edge detection)
    if (is_button_pressed(0)) {
        if (!button0_flag) {
            button0_flag = 1;

            // Cycle through modes 1 -> 2 -> 3 -> 4 -> 1
            current_mode++;
            if (current_mode > MODE_MODIFY_GREEN) {
                current_mode = MODE_NORMAL;
            }

            // Reset counters when changing mode
            timer_counter = 0;
            blink_counter = 0;

            // Sync temp values with current values
            temp_red_duration = red_duration;
            temp_yellow_duration = yellow_duration;
            temp_green_duration = green_duration;

            // Reset traffic state when entering normal mode
            if (current_mode == MODE_NORMAL) {
            	 validate_durations();
            	 temp_red_duration = red_duration;
            	 temp_yellow_duration = yellow_duration;
            	 temp_green_duration = green_duration;
                traffic_state = STATE_RED_GREEN;
                clear_all_leds();
            }
        }
    } else {
        button0_flag = 0;
    }

    // Execute appropriate FSM based on mode
    if (current_mode == MODE_NORMAL) {
        fsm_automatic_mode();
    } else {
        fsm_manual_mode();
    }
}
