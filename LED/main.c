#include "main.h"
#include "oled.h"
#include <stdio.h>
#include <string.h>

extern uint16_t GPIO_Used[4];
uint16_t GPIO_Used[4] = {GPIO_Pin_0, GPIO_Pin_2, GPIO_Pin_4, GPIO_Pin_6};
extern uint16_t GPIO_UsedAll;
uint16_t GPIO_UsedAll = GPIO_Pin_0 | GPIO_Pin_2 | GPIO_Pin_4 | GPIO_Pin_6;
extern oled_gddram gddram;
extern int frame_flag;
int frame_flag = 1;
oled_gddram gddram = {0};
void render();
void render_callback();
int main()
{
#define LEN 10

    uint8_t iic_address[LEN] = {0};

    char iic_address_str[LEN * 2 + 1] = {0};
    gpioa_Init_OutPP(GPIO_UsedAll);
    gpioa_Init_IIC_OutOD(IIC_SCL_PIN | IIC_SDA_PIN);
    gpioa_Init_UsartAF();
    usart1_Init_8_1_NoCheck_RT(9600);
    tim2_Init_PlusToNms(50);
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
    while (1) {
        render();
    }
}

void render()
{
    if (frame_flag) {
        frame_flag=0;
        oled_Clean();
        render_callback();
        oled_Flush(gddram);
    }
}

void render_callback()
{
    static int count = 1234;
    static int radius = 1;
    static int flag = 1;
    static char buffer[7] = "";
    sprintf(buffer, "%d", count);
    oled_Draw_String(1, buffer);
    oled_Draw_Filled_Circle(20, 33, radius);
    count++;
    if (flag && radius <= 10) {
        radius++;
        if (radius == 10) {
            flag = !flag;
        }
    } else if (!flag && radius >= 1) {
        radius--;
        if (radius == 1) {
            flag = !flag;
        }
    }
}