#include "utils.h"
#include "stm32f10x.h"

void hex_to_string(const unsigned char* input, int input_len, char* output)
{
    int i;
    for (i = 0; i < input_len; i++) {
        // sprintf 将每个字节格式化为两位大写的十六进制数
        sprintf(output + (i * 2), "%02X", input[i]);
    }
    // 添加字符串结束符
    output[input_len * 2] = '\0';
}

void delay_nus(unsigned int n)
{
        uint32_t temp;
    // 1us需要计数 9 次 (因为 9MHz = 9次/us)
    SysTick->LOAD = 9 * n;
    SysTick->VAL = 0x00; // 清空当前值
    SysTick->CTRL = 0x01; // 使能SysTick，使用内部时钟源
    
    do {
        temp = SysTick->CTRL;
    } while((temp & 0x01) && !(temp & (1 << 16))); // 等待COUNTFLAG标志位置位
    
    SysTick->CTRL = 0x00; // 关闭定时器
    SysTick->VAL = 0x00; // 清空当前值

}

void delay_nms(unsigned int n){
    delay_nus(1000);
}
