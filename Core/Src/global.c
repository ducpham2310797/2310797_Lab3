#include "global.h"

// LED durations
int red_duration = DEFAULT_RED;      // 5
int yellow_duration = DEFAULT_YELLOW; // 2
int green_duration = DEFAULT_GREEN;   // 3

// Temporary durations
int temp_red_duration = DEFAULT_RED;
int temp_yellow_duration = DEFAULT_YELLOW;
int temp_green_duration = DEFAULT_GREEN;

// System state
SystemMode current_mode = MODE_NORMAL;  // = 1
TrafficState traffic_state = STATE_RED_GREEN; // = 0

// Timers
int timer_counter = 0;
int blink_counter = 0;

// Display values
int road1_display = 0;
int road2_display = 0;

// FSM run flag
int fsm_run_flag = 0;
void validate_durations(void) {
    // Kiểm tra: red_duration == green_duration + yellow_duration
    if (red_duration + 1 != (green_duration + yellow_duration)) {
        // Nếu không đúng, reset về giá trị mặc định
        red_duration = DEFAULT_RED+1;
        yellow_duration = DEFAULT_YELLOW;
        green_duration = DEFAULT_GREEN;

        // Đồng bộ temp values
        temp_red_duration = DEFAULT_RED+1;
        temp_yellow_duration = DEFAULT_YELLOW;
        temp_green_duration = DEFAULT_GREEN;
    }
}
