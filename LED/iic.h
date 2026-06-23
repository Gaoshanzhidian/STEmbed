#ifndef __IIC_H
#define __IIC_H

#include "common.h"
#include "utils.h"
#include <stdint.h>
#define IIC_PORT GPIOA
#define IIC_SCL_PORT GPIOA
#define IIC_SDA_PORT GPIOA
#define IIC_SCL_PIN GPIO_Pin_11
#define IIC_SDA_PIN GPIO_Pin_12
#define IIC_COMMUNICATE_WRITE_DATA_LENGTH_MAX 7

#define IIC_SCL_HIGH() GPIO_SetBits(IIC_SCL_PORT, IIC_SCL_PIN)
#define IIC_SCL_LOW() GPIO_ResetBits(IIC_SCL_PORT, IIC_SCL_PIN)
#define IIC_SDA_HIGH() GPIO_SetBits(IIC_SDA_PORT, IIC_SDA_PIN)
#define IIC_SDA_LOW() GPIO_ResetBits(IIC_SDA_PORT, IIC_SDA_PIN)
#define IIC_SDA_Write(bit) GPIO_WriteBit(IIC_SDA_PORT, IIC_SDA_PIN, bit)
#define IIC_SDA_Read() GPIO_ReadInputDataBit(IIC_SDA_PORT, IIC_SDA_PIN)

typedef enum { IIC_WRITE_MODE, IIC_READ_MODE } IIC_MODE;

uint8_t __iic_Read(uint8_t address, uint8_t* data, int length);
uint8_t __iic_Send(uint8_t address, uint8_t* data, int length);
int __iic_Find(uint8_t* data, int length);
uint8_t iic_Read(uint8_t address, uint8_t* data, int length);
uint8_t iic_Send(uint8_t address, uint8_t* data, int length, int* real_length);
int iic_Find(uint8_t* data, int length);

uint8_t iic_WaitACK();
void iic_SendACK();
void iic_SendNACK();
void iic_Start();
uint8_t iic_Call(uint8_t address, IIC_MODE mod);
uint8_t iic_SendByte(uint8_t data);
uint8_t iic_ReadByte();
void iic_Stop();

#endif