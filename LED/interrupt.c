#include "common.h"
extern uint16_t GPIO_UsedAll;
extern uint16_t GPIO_Used[4];
extern int oled_frame_interval;
extern int frame_flag;
int frame_interval_count = 1;
void TIM2_IRQHandler()
{
    TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    if (frame_interval_count == oled_frame_interval) {
        frame_flag = 1;
        frame_interval_count = 0;
    }
    frame_interval_count++;
}
