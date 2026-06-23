#ifndef __UTILS_H
#define __UTILS_H

#include <stdio.h>
void hex_to_string(const unsigned char* input, int input_len, char* output);
void delay_nus(unsigned int n);
void delay_nms(unsigned int n);

#endif