#include "iic.h"
#include <stdint.h>

void delay_nus(unsigned int n);
void delay_nus(unsigned int n)
{
    unsigned int m = n * 72;
    while (m--) {
    }
}

/**
 * @param address 从机设备地址
 * @param data 数据起始地址
 * @param length 数据长度
 * @return ACK 最低位发送地址的应答情况，0表示失败
 */
uint8_t __iic_Read(uint8_t address, uint8_t* data, int length)
{
    if (length == 0) {
        return 0;
    }

    uint8_t ACK = 0xFF;
    uint8_t res = 0x00;
    // 合并地址与R标志
    address = (address << 1) | 0x01;

    // SCL的高低电平保持10us，SDA在SCL低电平5us时改变
    IIC_SCL_HIGH();
    IIC_SDA_HIGH();
    delay_nus(5);
    IIC_SDA_LOW(); // SDA拉低，开始传输
    delay_nus(5);
    for (int i = 7; i >= 0; i--) {
        IIC_SCL_LOW();
        delay_nus(5);
        IIC_SDA_Write((address >> i) & 0x01);
        delay_nus(5);
        IIC_SCL_HIGH();
        delay_nus(10);
    } // 按照 SCL低-设置SDA-SCL高 的顺序发送bit7-bit0，最后SCL为高

    // 等待应答
    IIC_SCL_LOW();
    IIC_SDA_HIGH(); // 避免竞争，尽快释放
    delay_nus(10);
    IIC_SCL_HIGH();
    delay_nus(1); // 保证读取到稳定ACK信号
    ACK &= ~IIC_SDA_Read();
    delay_nus(9);

    // 检查ACK
    if (ACK != 0xFF) {
        return ACK;
    }

    // 接收数据
    for (int j = 0; j <= length - 1; j++) {
        res = 0x00;
        for (int i = 7; i >= 0; i--) {
            IIC_SCL_LOW();
            delay_nus(10);
            IIC_SCL_HIGH();
            delay_nus(1);
            res = res | (IIC_SDA_Read() << i);
            delay_nus(9);
        } // 按照 SCL低-SCL高-读取SDA 的顺序接收bit7-bit0，最后SCL为高
        *(data + j) = res;

        // 发送应答
        IIC_SCL_LOW();
        delay_nus(7);
        if (j < length - 1) {
            IIC_SDA_LOW(); // 发送低电平ACK
        } else {
            IIC_SDA_HIGH(); // 最后一个希望的字节接收结束，发送高电平NACK
        }
        delay_nus(3);
        IIC_SCL_HIGH();
        delay_nus(10);
    }

    // 全部接收完毕，发送STOP信号
    IIC_SCL_LOW();
    delay_nus(5);
    IIC_SDA_LOW(); // 强制拉低SDA
    delay_nus(5);
    IIC_SCL_HIGH(); // 拉高SCL准备停止
    delay_nus(5);
    IIC_SDA_HIGH(); // 将SDA从低->高，停止通信

    return ACK;
}

/**
 * @param address 从机设备地址
 * @param data 数据起始地址
 * @param length 数据长度<=7
 * @return ACKs 应答情况，最低位为设备地址的应答，其余为数据应答，0为失败
 */
uint8_t __iic_Send(uint8_t address, uint8_t* data, int length)
{
    if (length == 0) {
        return 0;
    }

    uint8_t ACK = 0xFF; // 最低位为设备地址的应答，其余为数据应答
    length = length > IIC_COMMUNICATE_WRITE_DATA_LENGTH_MAX ? IIC_COMMUNICATE_WRITE_DATA_LENGTH_MAX
                                                            : length;
    // 合并地址与W标志
    address <<= 1;

    // SCL的高低电平保持10us，SDA在SCL低电平5us时改变
    IIC_SCL_HIGH();
    IIC_SDA_HIGH();
    delay_nus(5);
    IIC_SDA_LOW(); // SDA拉低，开始传输
    delay_nus(5);
    for (int i = 7; i >= 0; i--) {
        IIC_SCL_LOW();
        delay_nus(5);
        IIC_SDA_Write((address >> i) & 0x01);
        delay_nus(5);
        IIC_SCL_HIGH();
        delay_nus(10);
    } // 按照 SCL低-设置SDA-SCL高 的顺序发送bit7-bit0，最后SCL为高

    // 等待应答
    IIC_SCL_LOW();
    IIC_SDA_HIGH(); // 避免竞争，尽快释放
    delay_nus(10);
    IIC_SCL_HIGH();
    delay_nus(1); // 保证读取到稳定ACK信号
    ACK &= ~IIC_SDA_Read();
    delay_nus(9);

    // 检查ACK
    if (ACK != 0xFF) {
        return ACK;
    }
    for (int j = 0; j <= length - 1; j++) {

        // 传输数据
        for (int i = 7; i >= 0; i--) {
            IIC_SCL_LOW();
            delay_nus(5);
            IIC_SDA_Write((*(data + j) >> i) & 0x01);
            delay_nus(5);
            IIC_SCL_HIGH();
            delay_nus(10);
        } // 按照 SCL低-设置SDA-SCL高 的顺序发送bit7-bit0，最后SCL为高

        // 等待应答
        IIC_SCL_LOW();
        IIC_SDA_HIGH(); // 避免竞争，尽快释放
        delay_nus(10);
        IIC_SCL_HIGH();
        delay_nus(1); // 保证读取到稳定ACK信号
        ACK &= ~(IIC_SDA_Read() << (j + 1));
        delay_nus(9);

        // 检查ACK
        if (ACK != 0xFF) {
            return ACK;
        }
    }

    // 停止通信
    IIC_SCL_LOW();
    delay_nus(5);
    IIC_SDA_LOW(); // 强制拉低SDA
    delay_nus(5);
    IIC_SCL_HIGH(); // 拉高SCL准备停止
    delay_nus(5);
    IIC_SDA_HIGH(); // 将SDA从低->高，停止通信

    return ACK;
}

int __iic_Find(uint8_t* data, int length)
{
    if (length == 0) {
        return 0;
    }
    int counts = 0;
    uint8_t _address = 0;
    uint8_t ACK = 0;
    uint8_t log_address = 0;
    uint8_t log_bit = 0;
    uint8_t guess_address[2] = {0x3c, 0x68};
    uint8_t ga = 0;
    for (uint8_t i = 0; i <= 1; i++) {
        ga = guess_address[i];
        // 合并地址与W标志
        _address = ga << 1;
        log_address = ga;
        // SCL的高低电平保持10us，SDA在SCL低电平5us时改变
        IIC_SCL_HIGH();
        IIC_SDA_HIGH();
        delay_nus(5);
        IIC_SDA_LOW(); // SDA拉低，开始传输
        delay_nus(5);
        for (int i = 7; i >= 0; i--) {
            log_bit = i;
            IIC_SCL_LOW();
            delay_nus(5);
            IIC_SDA_Write((_address >> i) & 0x01);
            delay_nus(5);
            IIC_SCL_HIGH();
            delay_nus(10);
        } // 按照 SCL低-设置SDA-SCL高 的顺序发送bit7-bit0，最后SCL为高

        // 等待应答
        IIC_SCL_LOW();
        IIC_SDA_HIGH(); // 避免竞争，尽快释放
        delay_nus(10);
        IIC_SCL_HIGH();
        delay_nus(1); // 保证读取到稳定ACK信号
        ACK = IIC_SDA_Read();
        if (!ACK) {
            *(data + counts) = ga;
            counts++;
            if (counts == length) {
                return counts;
            }
        };
        delay_nus(9);
        // 停止通信
        IIC_SCL_LOW();
        delay_nus(5);
        IIC_SDA_LOW(); // 强制拉低SDA
        delay_nus(5);
        IIC_SCL_HIGH(); // 拉高SCL准备停止
        delay_nus(5);
        IIC_SDA_HIGH(); // 将SDA从低->高，停止通信
    }

    for (uint8_t address = 0x01; address < 0x7f; address++) {
        for (int i = 0; i <= 1; i++) {
            if (address == guess_address[i]) {
                goto next;
            }
        }
        goto call;
    next:
        continue;
    call:
        // 合并地址与W标志
        _address = address << 1;
        log_address = address;
        // SCL的高低电平保持10us，SDA在SCL低电平5us时改变
        IIC_SCL_HIGH();
        IIC_SDA_HIGH();
        delay_nus(5);
        IIC_SDA_LOW(); // SDA拉低，开始传输
        delay_nus(5);
        for (int i = 7; i >= 0; i--) {
            log_bit = i;
            IIC_SCL_LOW();
            delay_nus(5);
            IIC_SDA_Write((_address >> i) & 0x01);
            delay_nus(5);
            IIC_SCL_HIGH();
            delay_nus(10);
        } // 按照 SCL低-设置SDA-SCL高 的顺序发送bit7-bit0，最后SCL为高

        // 等待应答
        IIC_SCL_LOW();
        IIC_SDA_HIGH(); // 避免竞争，尽快释放
        delay_nus(10);
        IIC_SCL_HIGH();
        delay_nus(1); // 保证读取到稳定ACK信号
        ACK = IIC_SDA_Read();
        if (!ACK) {
            *(data + counts) = address;
            counts++;
            if (counts == length) {
                return counts;
            }
        };
        delay_nus(9);
        // 停止通信
        IIC_SCL_LOW();
        delay_nus(5);
        IIC_SDA_LOW(); // 强制拉低SDA
        delay_nus(5);
        IIC_SCL_HIGH(); // 拉高SCL准备停止
        delay_nus(5);
        IIC_SDA_HIGH(); // 将SDA从低->高，停止通信
    }
    return counts;
}
uint8_t iic_WaitACK()
{
    uint8_t ACK = 0;
    // 等待应答
    IIC_SCL_LOW();
    IIC_SDA_HIGH(); // 避免竞争，尽快释放
    delay_nus(10);
    IIC_SCL_HIGH();
    delay_nus(1); // 保证读取到稳定ACK信号
    ACK = IIC_SDA_Read();
    delay_nus(9);
    return ACK;
}

void iic_SendACK()
{
    // 发送应答
    IIC_SCL_LOW();
    delay_nus(7);
    IIC_SDA_LOW(); // 发送低电平ACK
    delay_nus(3);
    IIC_SCL_HIGH();
    delay_nus(10);
}
void iic_SendNACK()
{
    // 发送应答
    IIC_SCL_LOW();
    delay_nus(7);
    IIC_SDA_HIGH(); // 发送高电平NACK
    delay_nus(3);
    IIC_SCL_HIGH();
    delay_nus(10);
}

void iic_Start()
{
    // SCL的高低电平保持10us，SDA在SCL低电平5us时改变
    IIC_SCL_HIGH();
    IIC_SDA_HIGH();
    delay_nus(5);
    IIC_SDA_LOW(); // SDA拉低，开始传输
    delay_nus(5);
}

uint8_t iic_Call(uint8_t address, IIC_MODE mod)
{
    if (mod == IIC_READ_MODE) {
        // 合并地址与R标志
        address = (address << 1) | 0x01;

    } else {
        address = address << 1;
    }
    uint8_t ACK = 0;
    for (int i = 7; i >= 0; i--) {
        IIC_SCL_LOW();
        delay_nus(5);
        IIC_SDA_Write((address >> i) & 0x01);
        delay_nus(5);
        IIC_SCL_HIGH();
        delay_nus(10);
    } // 按照 SCL低-设置SDA-SCL高 的顺序发送bit7-bit0，最后SCL为高
    ACK = iic_WaitACK();
    return ACK;
}

uint8_t iic_SendByte(uint8_t data)
{
    uint8_t ACK = 0;
    // 传输数据
    for (int i = 7; i >= 0; i--) {
        IIC_SCL_LOW();
        delay_nus(5);
        IIC_SDA_Write((data >> i) & 0x01);
        delay_nus(5);
        IIC_SCL_HIGH();
        delay_nus(10);
    } // 按照 SCL低-设置SDA-SCL高 的顺序发送bit7-bit0，最后SCL为高
    ACK = iic_WaitACK();
    return ACK;
}

uint8_t iic_ReadByte()
{
    uint8_t res = 0x00;

    for (int i = 7; i >= 0; i--) {
        IIC_SCL_LOW();
        delay_nus(10);
        IIC_SCL_HIGH();
        delay_nus(1);
        res = res | (IIC_SDA_Read() << i);
        delay_nus(9);
    } // 按照 SCL低-SCL高-读取SDA 的顺序接收bit7-bit0，最后SCL为高
    return res;
}

void iic_Stop()
{

    // 停止通信
    IIC_SCL_LOW();
    delay_nus(5);
    IIC_SDA_LOW(); // 强制拉低SDA
    delay_nus(5);
    IIC_SCL_HIGH(); // 拉高SCL准备停止
    delay_nus(5);
    IIC_SDA_HIGH(); // 将SDA从低->高，停止通信
}

uint8_t iic_Read(uint8_t address, uint8_t* data, int length)
{
    if (length == 0) {
        return 0;
    }

    uint8_t ACK = 1;
    uint8_t res = 0x00;
    iic_Start();
    ACK = iic_Call(address, IIC_READ_MODE);
    if (ACK != 0) {
        return ACK;
    }

    // 接收数据
    for (int j = 0; j <= length - 1; j++) {

        *(data + j) = iic_ReadByte();

        // 发送应答
        if (j < length - 1) {
            iic_SendACK();
        } else {
            iic_SendNACK();
        }
    }

    iic_Stop();
    return ACK;
}

uint8_t iic_Send(uint8_t address, uint8_t* data, int length, int* real_length)
{
    if (length == 0) {
        return 0;
    }
    uint8_t ACK = 1;
    iic_Start();

    ACK = iic_Call(address, IIC_WRITE_MODE);
    // 检查ACK
    if (ACK != 0) {
        return ACK;
    }
    for (int j = 0; j <= length - 1; j++) {

        ACK = iic_SendByte(*(data + j));
        // 检查ACK
        if (ACK != 0) {
            return ACK;
        }
        (*real_length)++;
    }

    iic_Stop();
    return ACK;
}

int iic_Find(uint8_t* data, int length)
{
    if (length == 0) {
        return 0;
    }
    int counts = 0;
    uint8_t ACK = 0;
    uint8_t guess_address[2] = {0x3c, 0x68};
    uint8_t ga = 0;
    for (uint8_t i = 0; i <= 1; i++) {
        ga = guess_address[i];
        iic_Start();
        ACK = iic_Call(ga, IIC_WRITE_MODE);
        if (!ACK) {
            *(data + counts) = ga;
            counts++;
            if (counts == length) {
                return counts;
            }
        };
        iic_Stop();
    }

    for (uint8_t address = 0x01; address < 0x7f; address++) {
        for (int i = 0; i <= 1; i++) {
            if (address == guess_address[i]) {
                goto next;
            }
        }
        goto call;
    next:
        continue;
    call:
        iic_Start();
        ACK = iic_Call(address, IIC_WRITE_MODE);
        if (!ACK) {
            *(data + counts) = address;
            counts++;
            if (counts == length) {
                return counts;
            }
        };
        iic_Stop();
    }
    return counts;
}
