#include "tim.h"

/*n<60*/
void tim2_Init_PlusToNms(unsigned int n)
{
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
    TIM_TimeBaseInitTypeDef TIM2_InitStructure = {(uint16_t)(7200 - 1), TIM_CounterMode_Up,
                                                  (uint16_t)(1000 * n - 1), TIM_CKD_DIV1, 0};
    TIM_TimeBaseInit(TIM2, &TIM2_InitStructure);
    TIM_Cmd(TIM2, ENABLE);
}