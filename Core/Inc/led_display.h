#ifndef INC_LED_DISPLAY_H_
#define INC_LED_DISPLAY_H_

#include "main.h"

void display_7seg(int num, int position);
void display_mode(int mode);
void update_7seg_display(void);
void set_traffic_leds(int red1, int yellow1, int green1,
                      int red2, int yellow2, int green2);
void clear_all_leds(void);

#endif
