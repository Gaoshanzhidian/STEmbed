#include "utils.h"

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
