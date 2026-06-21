#ifndef __GPIO_H
#define __GPIO_H

#include "common.h"

void gpioa_Init_OutPP(uint16_t pins);
void gpioa_Init_UsartAF();
void gpioa_Init_IIC_OutOD(uint16_t pin_SCL_pin_SCA);

#endif