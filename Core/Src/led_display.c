#include "led_display.h"
#include "global.h"

void display_7seg(int num, int position) {
    if (num < 0 || num > 9) num = 0;

    uint8_t bit0 = num & 0x01;
    uint8_t bit1 = (num >> 1) & 0x01;
    uint8_t bit2 = (num >> 2) & 0x01;
    uint8_t bit3 = (num >> 3) & 0x01;

    GPIO_PinState state0 = bit0 ? GPIO_PIN_SET : GPIO_PIN_RESET;
    GPIO_PinState state1 = bit1 ? GPIO_PIN_SET : GPIO_PIN_RESET;
    GPIO_PinState state2 = bit2 ? GPIO_PIN_SET : GPIO_PIN_RESET;
    GPIO_PinState state3 = bit3 ? GPIO_PIN_SET : GPIO_PIN_RESET;

    switch(position) {
        case 0: // SEG0 - Road 1 Units (PB0-PB3)
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, state0);
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, state1);
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, state2);
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, state3);
            break;
        case 1: // SEG1 - Road 2 Units (PB4-PB7)
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, state0);
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, state1);
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, state2);
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, state3);
            break;
        case 2: // SEG2 - Road 2 Tens (PB8-PB11)
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8, state0);
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, state1);
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, state2);
            HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, state3);
            break;
        case 3: // SEG3 - Road 1 Tens (PA12-PA15)
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12, state0);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_13, state1);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_14, state2);
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, state3);
            break;
    }
}

void display_mode(int mode) {
    if (mode < 0 || mode > 9) mode = 0;

    uint8_t bit0 = mode & 0x01;
    uint8_t bit1 = (mode >> 1) & 0x01;
    uint8_t bit2 = (mode >> 2) & 0x01;
    uint8_t bit3 = (mode >> 3) & 0x01;

    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, bit0 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, bit1 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, bit2 ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, bit3 ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void update_7seg_display(void) {
    int road1_tens = road1_display / 10;
    int road1_units = road1_display % 10;
    display_7seg(road1_tens, 3);
    display_7seg(road1_units, 0);

    int road2_tens = road2_display / 10;
    int road2_units = road2_display % 10;
    display_7seg(road2_tens, 2);
    display_7seg(road2_units, 1);
}

void set_traffic_leds(int red1, int yellow1, int green1,
                      int red2, int yellow2, int green2) {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, red1 ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, yellow1 ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, green1 ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, red2 ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, yellow2 ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, green2 ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

void clear_all_leds(void) {
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
}

// ============================================================================
// FSM_AUTOMATIC.H
// ============================================================================
#ifndef INC_FSM_AUTOMATIC_H_
#define INC_FSM_AUTOMATIC_H_

void fsm_automatic_mode(void);

#endif
