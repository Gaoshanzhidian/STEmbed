#include "main.h"
#include "oled.h"

extern uint16_t GPIO_Used[4];
uint16_t GPIO_Used[4] = {GPIO_Pin_0, GPIO_Pin_2, GPIO_Pin_4, GPIO_Pin_6};
extern uint16_t GPIO_UsedAll;
uint16_t GPIO_UsedAll = GPIO_Pin_0 | GPIO_Pin_2 | GPIO_Pin_4 | GPIO_Pin_6;
int main()
{
#define LEN 10

    uint8_t iic_address[LEN] = {0};

    char iic_address_str[LEN * 2 + 1] = {0};
    gpioa_Init_OutPP(GPIO_UsedAll);
    gpioa_Init_IIC_OutOD(IIC_SCL_PIN | IIC_SDA_PIN);
    gpioa_Init_UsartAF();
    usart1_Init_8_1_NoCheck_RT(9600);
    tim2_Init_PlusToNms(10);
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    NVIC_InitTypeDef NVIC_InitStructure = {TIM2_IRQn, 1, 0, ENABLE};
    NVIC_Init(&NVIC_InitStructure);
    GPIO_SetBits(GPIOA, GPIO_UsedAll);

    iic_Find(iic_address, 10);
    hex_to_string(iic_address, LEN, iic_address_str);
    usart_SendString(USART1, iic_address_str);
    oled_Init();
    oled_Clear();
    oled_Test();
    while (1) {
    }
}
