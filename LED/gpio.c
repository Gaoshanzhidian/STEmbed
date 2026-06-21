#include "gpio.h"
#include "stm32f10x_gpio.h"

void gpioa_Init_OutPP(uint16_t pins)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure = {pins, GPIO_Speed_50MHz, GPIO_Mode_Out_PP};
    GPIO_Init(GPIOA, &GPIO_InitStructure);
}

void gpioa_Init_UsartAF()
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure1 = {GPIO_Pin_9, GPIO_Speed_50MHz, GPIO_Mode_AF_PP};
    GPIO_InitTypeDef GPIO_InitStructure2 = {GPIO_Pin_10, GPIO_Speed_50MHz, GPIO_Mode_IN_FLOATING};
    GPIO_Init(GPIOA, &GPIO_InitStructure1);
    GPIO_Init(GPIOA, &GPIO_InitStructure2);
}

void gpioa_Init_IIC_OutOD(uint16_t pin_SCL_pin_SDA)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    GPIO_InitTypeDef GPIO_InitStructure = {pin_SCL_pin_SDA, GPIO_Speed_50MHz, GPIO_Mode_Out_OD};
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    GPIO_SetBits(GPIOA, pin_SCL_pin_SDA);
}