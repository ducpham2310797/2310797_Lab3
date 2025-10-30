#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"

#define TIMER_CYCLE 10          // 10ms timer interrupt
#define ONE_SECOND 100          // 100 * 10ms = 1 second
#define BLINK_INTERVAL 25       // 25 * 10ms = 250ms (2Hz)

#define DEFAULT_RED 4
#define DEFAULT_YELLOW 2
#define DEFAULT_GREEN 3

#define MIN_DURATION 1
#define MAX_DURATION 99

typedef enum {
    MODE_NORMAL = 1,
    MODE_MODIFY_RED = 2,
    MODE_MODIFY_YELLOW = 3,
    MODE_MODIFY_GREEN = 4
} SystemMode;

typedef enum {
    STATE_RED_GREEN = 0,
    STATE_RED_YELLOW = 1,
    STATE_GREEN_RED = 2,
    STATE_YELLOW_RED = 3
} TrafficState;

extern int red_duration;
extern int yellow_duration;
extern int green_duration;

extern int temp_red_duration;
extern int temp_yellow_duration;
extern int temp_green_duration;

extern SystemMode current_mode;
extern TrafficState traffic_state;

extern int timer_counter;
extern int blink_counter;

extern int road1_display;
extern int road2_display;

extern int fsm_run_flag;
void validate_durations(void);
#endif
