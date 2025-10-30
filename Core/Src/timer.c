#include "main.h"
#include "input_reading.h"
#include "global.h"

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM2) {
        button_reading();
        fsm_run_flag = 1;
    }
}
