#include "common.h"
#include "oled.h"
#include "usart.h"
extern uint16_t GPIO_UsedAll;
extern uint16_t GPIO_Used[4];
extern int frame_flag;
void TIM2_IRQHandler()
{
    static int i = 0;
    TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
    frame_flag=1;
    // GPIO_SetBits(GPIOA, GPIO_UsedAll);
    // GPIO_ResetBits(GPIOA, GPIO_Used[i]);
    // usart_SendString(USART1, "hello");
    // i = (i + 1) % 4;
    // if (i == 3) {
    //     oled_ToggleDisplaySource(OLED_DISPLAYSOURCE_AllPIXEL);
    // } else if (i == 2) {
    //     oled_ToggleDisplaySource(OLED_DISPLAYSOURCE_RAM);
    // }
}
