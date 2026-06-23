#include "oled.h"
#include "iic.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
extern int oled_frame_interval;
int oled_frame_interval=1;
extern oled_gddram gddram;
uint8_t* __oled_map_str_to_display(char cha);
uint8_t ascii_display[][8] = {
    {/*!*/ 0},
    {/*"*/ 0},
    {/*#*/ 0},
    {/*$*/ 0},
    {/*%*/ 0},
    {/*&*/ 0},
    {/*,*/ 0},
    {/*(*/ 0},
    {/*)*/ 0},
    {/***/ 0},
    {/*+*/ 0},
    {/*,*/ 0},
    {/*-*/ 0},
    {/*.*/ 0},
    {/*/*/ 0},
    {/*0*/ 0x00, 0x3c, 0xc3, 0x81, 0x81, 0xc3, 0x3c, 0x00},
    {/*1*/ 0x00, 0x00, 0x82, 0x83, 0xff, 0x80, 0x00, 0x00},
    {/*2*/ 0x00, 0x84, 0xc6, 0xc3, 0xe1, 0xbf, 0x8e, 0x00},
    {/*3*/ 0x00, 0xc2, 0x83, 0x91, 0x99, 0xe7, 0x00, 0x00},
    {/*4*/ 0x00, 0x30, 0x2c, 0x22, 0xff, 0x20, 0x20, 0x20},
    {/*5*/ 0x00, 0x00, 0x9f, 0x92, 0x92, 0xd2, 0x30, 0x00},
    {/*6*/ 0x00, 0xfc, 0x92, 0x91, 0x91, 0x70, 0x00, 0x00},
    {/*7*/ 0x00, 0x01, 0x01, 0xe1, 0x19, 0x07, 0x01, 0x00},
    {/*8*/ 0x00, 0x00, 0x6e, 0x91, 0x91, 0x6e, 0x00, 0x00},
    {/*9*/ 0x00, 0x00, 0x0f, 0x09, 0x09, 0xff, 0x00, 0x00},
    {/*:*/ 0x00, 0x00, 0xd8, 0xd8, 0x00, 0x00, 0x00, 0x00},
    {/*;*/ 0x00, 0x00, 0x80, 0x80, 0xd8, 0xd8, 0x00, 0x00},
    {/*<*/ 0},
    {/*=*/0},
    {/*>*/ 0},
    {/*?*/ 0},
    {/*@*/ 0},
    {/*A*/ 0x80, 0xe0, 0x3e, 0x33, 0x33, 0x3e, 0xe0, 0x80},
    {/*B*/ 0x00, 0xff, 0x99, 0x99, 0xb9, 0xed, 0xc7, 0x00},
    {/*C*/ 0x3c, 0x7e, 0xc3, 0xc3, 0xc3, 0x81, 0x81, 0x00},
    {/*D*/ 0x00, 0xff, 0x81, 0xc1, 0x41, 0x33, 0x1c, 0x00},
    {/*E*/ 0x00, 0x00, 0xff, 0x99, 0x99, 0x99, 0x99, 0x00},
    {/*F*/ 0x00, 0x00, 0xff, 0x09, 0x09, 0x09, 0x01, 0x00},
    {/*G*/ 0x3c, 0x7e, 0xc3, 0x83, 0x93, 0x93, 0x92, 0x70},
    {/*H*/ 0x00, 0xff, 0x18, 0x18, 0x18, 0x18, 0xff, 0x00},
    {/*I*/ 0x00, 0x81, 0x81, 0xff, 0xff, 0x81, 0x81, 0x00},
    {/*J*/ 0x00, 0x00, 0x41, 0x81, 0x81, 0xff, 0x01, 0x00},
    {/*K*/ 0x00, 0x00, 0xff, 0x18, 0x24, 0x42, 0x81, 0x00},
    {/*L*/ 0x00, 0xff, 0x80, 0x80, 0x80, 0x80, 0x80, 0x00},
    {/*M*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*N*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*O*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*P*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*Q*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*R*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*S*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*T*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*U*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*V*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*W*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*X*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*Y*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*Z*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*[*/ 0},
    {/*\*/ 0},
    {/*]*/ 0},
    {/*^*/ 0},
    {/*_*/ 0},
    {/*`*/ 0},
    {/*a*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*b*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*c*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*d*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*e*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*f*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*g*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*h*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*i*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*j*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*k*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*l*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*m*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*n*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*o*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*p*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*q*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*r*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*s*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*t*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*u*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*v*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*w*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*x*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*y*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*z*/ 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {/*{*/ 0},
    {/*|*/ 0},
    {/*}*/ 0},
    {/*~*/ 0},
};

void oled_Init()
{
    // uint8_t cmdarray1[7] = {0x00, 0xae, 0x00, 0x10, 0x40, 0x81, 0xcf};
    // uint8_t cmdarray2[6] = {0x00, 0xa1, 0xc8, 0xa6, 0xa8, 0x3f};
    // uint8_t cmdarray3[7] = {0x00, 0xd3, 0x00, 0xd5, 0x80, 0xd9, 0xf1};
    // uint8_t cmdarray4[7] = {0x00, 0xda, 0x12, 0xdb, 0x30, 0x20, 0x02};
    // uint8_t cmdarray5[4] = {0x00, 0x8d, 0x14, 0xaf};
    // __iic_Send(OLED_ADDRESS, cmdarray1, 7);
    // __iic_Send(OLED_ADDRESS, cmdarray2, 6);
    // __iic_Send(OLED_ADDRESS, cmdarray3, 7);
    // __iic_Send(OLED_ADDRESS, cmdarray4, 7);
    // __iic_Send(OLED_ADDRESS, cmdarray5, 4);
    static int real_length = 0;
    uint8_t cmdlist[] = {
        OLED_ctrl_Send_CMD,
        OLED_cmd_Deactive_Screen,
        OLED_cmd_Set_DivideRatioAndOscillatorFreq(0, 8),
        OLED_cmd_Set_MultiplexRatio(63),
        OLED_cmd_Set_VerticalDisplayOffset(0),
        OLED_cmd_Deactive_ScrollScreen,
        OLED_cmd_Set_StartRow(0),
        OLED_cmd_Set_StartColumn(0),
        OLED_cmd_Set_StartPage(0),
        OLED_cmd_Set_DisplayPageArea(0, OLED_PAGES - 1),
        OLED_cmd_Set_DisplayColumnArea(0, OLED_COLUMN_PER_PAGE - 1),
        OLED_cmd_Set_SegmentRemap(OLED_SEGMENTREMAP_COLUMN0TOSEG0),
        OLED_cmd_Set_COMOutputDirection(OLED_COMOUTPUTDIRECTION_0TON),
        OLED_cmd_Set_COMPinsHardwareConfig(OLED_COMPINSHARDWARECONFIG_ALTERNATIVE,
                                           OLED_COMPINSHARDWARECONFIG_DISABLEREMAP),
        OLED_cmd_Set_Contrast(255),
        OLED_cmd_Set_RAMAddressMode(OLED_RAMADDRESSMODE_HORIZONTAL),
        OLED_cmd_Set_PreChargePeriod(1, 15),
        OLED_cmd_Set_DeselectLevel(OLED_DESELECTLEVEL_83),
        OLED_cmd_Set_DisplaySource(OLED_DISPLAYSOURCE_RAM),
        OLED_cmd_Set_LightBit(OLED_LIGHTBIT_1),
        OLED_cmd_TurnOn_ChargePump,
        OLED_cmd_Active_Screen,
    };
    // uint8_t cmdarray[27] = {0x00, 0xae, 0x00, 0x10, 0x40, 0x81, 0xcf, 0xa1, 0xc8,
    //                         0xa6, 0xa8, 0x3f, 0xd3, 0x00, 0xd5, 0x80, 0xd9, 0xf1,
    //                         0xda, 0x12, 0xdb, 0x30, 0x20, 0x02, 0x8d, 0x14, 0xaf};
    iic_Send(OLED_ADDRESS, cmdlist, sizeof(cmdlist) / sizeof(cmdlist[0]), &real_length);
}

void oled_Flush(oled_gddram data)
{
    int real_length = 0;
    uint8_t d = 0;
    iic_Start();
    iic_Call(OLED_ADDRESS, IIC_WRITE_MODE);
    iic_SendByte(OLED_ctrl_Send_DATA);
    for (int i = 0; i < OLED_PAGES; i++) {
        for (int j = 0; j < OLED_COLUMN_PER_PAGE; j++) {
            d = data[i][j];

            iic_SendByte(d);
        }
    }
    iic_Stop();
}

void oled_Clear()
{
    int real_length = 0;
    static oled_gddram zero = {0};
    memset(zero, 0, OLED_PAGES * OLED_COLUMN_PER_PAGE);
    oled_Flush(zero);
}

void oled_Clean() { memset(gddram, 0, OLED_PAGES * OLED_COLUMN_PER_PAGE); }

void oled_Test()
{

    static oled_gddram test = {{0xc3, 0x0f, 0xf0}};
    oled_Flush(test);
}
void oled_ToggleDisplaySource(uint8_t source)
{
    int real = 0;
    uint8_t cmd[] = {OLED_ctrl_Send_CMD, OLED_cmd_Set_DisplaySource(source)};
    iic_Send(OLED_ADDRESS, cmd, 2, &real);
}

void oled_Display(const char* str)
{
    // 暂时设定一个字占横向8位，纵向8位，那么每一页就是一行，每行可以有128/8=16个字
    oled_gddram data = {0};
    int len = strlen(str);
    if (len > OLED_MAX_CHARS) {
        len = OLED_MAX_CHARS;
    }
    int posY = 0;
    int posX = 0;
    char cha = '\0';
    for (int p = 0; p < len; p++) {
        posY = p / OLED_CHARS_PER_LINE;
        posX = p % OLED_CHARS_PER_LINE;
        for (int i = 0; i < OLED_CHAR_WIDTH; i++) {
            cha = str[p];
            uint8_t* table = __oled_map_str_to_display(cha);
            data[posY][posX * OLED_CHAR_WIDTH + i] = table[i];
        }
    }
    oled_Flush(data);
}

void oled_Draw_String(int start_line, const char* str)
{
    int len = strlen(str);
    if (len > OLED_MAX_CHARS) {
        len = OLED_MAX_CHARS;
    }
    int posY = 0;
    int posX = 0;
    char cha = '\0';
    for (int p = 0; p < len; p++) {
        posY = p / OLED_CHARS_PER_LINE + start_line;
        posX = p % OLED_CHARS_PER_LINE;
        for (int i = 0; i < OLED_CHAR_WIDTH; i++) {
            cha = str[p];
            uint8_t* table = __oled_map_str_to_display(cha);
            gddram[posY][posX * OLED_CHAR_WIDTH + i] = table[i];
        }
    }
}
void oled_Draw_Circle(int center_x, int center_y, int radius)
{
    if (radius <= 0)
        return;

    int x = 0;
    int y = radius;
    int d = 3 - 2 * radius; // 决策参数

    while (x <= y) {
        // 画8个对称点
        oled_Draw_Point(center_x + x, center_y - y);
        oled_Draw_Point(center_x - x, center_y - y);
        oled_Draw_Point(center_x + x, center_y + y);
        oled_Draw_Point(center_x - x, center_y + y);
        oled_Draw_Point(center_x + y, center_y - x);
        oled_Draw_Point(center_x - y, center_y - x);
        oled_Draw_Point(center_x + y, center_y + x);
        oled_Draw_Point(center_x - y, center_y + x);

        if (d < 0) {
            d = d + 4 * x + 6;
        } else {
            d = d + 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
}
void oled_Draw_Line(int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (1) {
        oled_Draw_Point(x1, y1);
        if (x1 == x2 && y1 == y2)
            break;

        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}
void oled_Draw_Rectangle(int topleft_x, int topleft_y, int height, int width)
{
    int left = topleft_x;
    int right = topleft_x + width;
    int top = topleft_y;
    int bottom = topleft_y + height;

    // 上边
    oled_Draw_Line(left, top, right, top);
    // 下边
    oled_Draw_Line(left, bottom, right, bottom);
    // 左边
    oled_Draw_Line(left, top, left, bottom);
    // 右边
    oled_Draw_Line(right, top, right, bottom);
}
void oled_Draw_Triangle(int x1, int y1, int x2, int y2, int x3, int y3)
{
    oled_Draw_Line(x1, y1, x2, y2);
    oled_Draw_Line(x2, y2, x3, y3);
    oled_Draw_Line(x3, y3, x1, y1);
}
void oled_Draw_Ellipse(int center_x, int center_y, int rx, int ry)
{
    if (rx <= 0 || ry <= 0)
        return;

    int x = 0;
    int y = ry;
    int rx2 = rx * rx;
    int ry2 = ry * ry;
    int fx2 = 4 * rx2;
    int fy2 = 4 * ry2;
    int sigma;

    // 区域1
    sigma = 2 * ry2 + rx2 * (1 - 2 * ry);
    while (ry2 * x <= rx2 * y) {
        oled_Draw_Point(center_x + x, center_y + y);
        oled_Draw_Point(center_x - x, center_y + y);
        oled_Draw_Point(center_x + x, center_y - y);
        oled_Draw_Point(center_x - x, center_y - y);

        if (sigma >= 0) {
            sigma += fx2 * (1 - y);
            y--;
        }
        sigma += ry2 * (4 * x + 6);
        x++;
    }

    // 区域2
    x = rx;
    y = 0;
    sigma = 2 * rx2 + ry2 * (1 - 2 * rx);
    while (rx2 * y <= ry2 * x) {
        oled_Draw_Point(center_x + x, center_y + y);
        oled_Draw_Point(center_x - x, center_y + y);
        oled_Draw_Point(center_x + x, center_y - y);
        oled_Draw_Point(center_x - x, center_y - y);

        if (sigma >= 0) {
            sigma += fy2 * (1 - x);
            x--;
        }
        sigma += rx2 * (4 * y + 6);
        y++;
    }
}
void oled_Draw_Point(int x, int y)
{
    if (x < 0 || x >= OLED_COLUMN_PER_PAGE || y < 0 || y >= OLED_ROWS) {
        return;
    }

    gddram[y / OLED_CHAR_HEIGHT][x] |= 1 << (y % OLED_CHAR_HEIGHT);
}
void oled_Draw_Filled_Circle(int center_x, int center_y, int radius)
{
    if (radius <= 0)
        return;

    int x = 0;
    int y = radius;
    int d = 3 - 2 * radius;

    while (x <= y) {
        // 画水平线填充
        // 从 (center_x - x, center_y - y) 到 (center_x + x, center_y - y)
        oled_Draw_Line(center_x - x, center_y - y, center_x + x, center_y - y);
        // 从 (center_x - x, center_y + y) 到 (center_x + x, center_y + y)
        oled_Draw_Line(center_x - x, center_y + y, center_x + x, center_y + y);
        // 从 (center_x - y, center_y - x) 到 (center_x + y, center_y - x)
        oled_Draw_Line(center_x - y, center_y - x, center_x + y, center_y - x);
        // 从 (center_x - y, center_y + x) 到 (center_x + y, center_y + x)
        oled_Draw_Line(center_x - y, center_y + x, center_x + y, center_y + x);

        if (d < 0) {
            d = d + 4 * x + 6;
        } else {
            d = d + 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
}

void oled_Draw_Filled_Rectangle(int topleft_x, int topleft_y, int height, int width)
{
    int left = topleft_x;
    int right = topleft_x + width;
    int top = topleft_y;
    int bottom = topleft_y + height;

    // 逐行填充
    for (int y = top; y <= bottom; y++) {
        oled_Draw_Line(left, y, right, y);
    }
}

void oled_Draw_Filled_Triangle(int x1, int y1, int x2, int y2, int x3, int y3)
{
    // 对顶点按y坐标排序（从下到上）
    int points[3][2] = {{x1, y1}, {x2, y2}, {x3, y3}};

    // 冒泡排序，按y从小到大
    for (int i = 0; i < 2; i++) {
        for (int j = i + 1; j < 3; j++) {
            if (points[i][1] > points[j][1]) {
                // 交换
                int temp_x = points[i][0];
                int temp_y = points[i][1];
                points[i][0] = points[j][0];
                points[i][1] = points[j][1];
                points[j][0] = temp_x;
                points[j][1] = temp_y;
            }
        }
    }

    int x1_s = points[0][0], y1_s = points[0][1];
    int x2_s = points[1][0], y2_s = points[1][1];
    int x3_s = points[2][0], y3_s = points[2][1];

    // 计算两条边上的x坐标
    for (int y = y1_s; y <= y3_s; y++) {
        int x_start, x_end;

        if (y < y2_s) {
            // 上半部分：从顶点到中间点
            if (y2_s - y1_s != 0) {
                x_start = x1_s + (x2_s - x1_s) * (y - y1_s) / (y2_s - y1_s);
            } else {
                x_start = x1_s;
            }
            if (y3_s - y1_s != 0) {
                x_end = x1_s + (x3_s - x1_s) * (y - y1_s) / (y3_s - y1_s);
            } else {
                x_end = x1_s;
            }
        } else {
            // 下半部分：从中间点到终点
            if (y3_s - y2_s != 0) {
                x_start = x2_s + (x3_s - x2_s) * (y - y2_s) / (y3_s - y2_s);
            } else {
                x_start = x2_s;
            }
            if (y3_s - y1_s != 0) {
                x_end = x1_s + (x3_s - x1_s) * (y - y1_s) / (y3_s - y1_s);
            } else {
                x_end = x1_s;
            }
        }

        // 确保 x_start <= x_end
        if (x_start > x_end) {
            int temp = x_start;
            x_start = x_end;
            x_end = temp;
        }

        // 绘制水平线
        oled_Draw_Line(x_start, y, x_end, y);
    }
}

void oled_Draw_Filled_Polygon(int points[][2], int num_points)
{
    if (num_points < 3)
        return;

    // 找到y的最小值和最大值
    int y_min = points[0][1];
    int y_max = points[0][1];
    for (int i = 1; i < num_points; i++) {
        if (points[i][1] < y_min)
            y_min = points[i][1];
        if (points[i][1] > y_max)
            y_max = points[i][1];
    }

    // 对每一行扫描
    for (int y = y_min; y <= y_max; y++) {
        int intersections[32]; // 最多32个交点
        int count = 0;

        // 计算与所有边的交点
        for (int i = 0; i < num_points; i++) {
            int j = (i + 1) % num_points;
            int y1 = points[i][1];
            int y2 = points[j][1];

            // 检查水平边
            if (y1 == y2)
                continue;

            // 检查当前y是否在边范围内
            if ((y >= y1 && y < y2) || (y >= y2 && y < y1)) {
                int x = points[i][0] + (y - y1) * (points[j][0] - points[i][0]) / (y2 - y1);
                intersections[count++] = x;
            }
        }

        // 排序交点
        for (int i = 0; i < count - 1; i++) {
            for (int j = i + 1; j < count; j++) {
                if (intersections[i] > intersections[j]) {
                    int temp = intersections[i];
                    intersections[i] = intersections[j];
                    intersections[j] = temp;
                }
            }
        }

        // 成对绘制线段
        for (int i = 0; i < count - 1; i += 2) {
            oled_Draw_Line(intersections[i], y, intersections[i + 1], y);
        }
    }
}

void oled_Draw_Filled_Ellipse(int center_x, int center_y, int rx, int ry)
{
    if (rx <= 0 || ry <= 0)
        return;

    int x = 0;
    int y = ry;
    int rx2 = rx * rx;
    int ry2 = ry * ry;
    int p1 = ry2 - rx2 * ry + rx2 / 4;
    int p2 = ry2 * (x + 1) * (x + 1) + rx2 * (y - 1) * (y - 1) - rx2 * ry2;

    // 区域1
    while (2 * ry2 * x <= 2 * rx2 * y) {
        // 画水平线
        oled_Draw_Line(center_x - x, center_y - y, center_x + x, center_y - y);
        oled_Draw_Line(center_x - x, center_y + y, center_x + x, center_y + y);

        x++;
        if (p1 < 0) {
            p1 += 2 * ry2 * x + ry2;
        } else {
            y--;
            p1 += 2 * ry2 * x - 2 * rx2 * y + ry2;
        }
    }

    // 区域2
    x = rx;
    y = 0;
    p2 = rx2 - ry2 * rx + ry2 / 4;
    while (2 * ry2 * x >= 2 * rx2 * y) {
        oled_Draw_Line(center_x - x, center_y - y, center_x + x, center_y - y);
        oled_Draw_Line(center_x - x, center_y + y, center_x + x, center_y + y);

        y++;
        if (p2 < 0) {
            p2 += 2 * rx2 * y + rx2;
        } else {
            x--;
            p2 += 2 * rx2 * y - 2 * ry2 * x + rx2;
        }
    }
}

void oled_SetIntervalBetweenFrame(int n_ms){
    oled_frame_interval=n_ms/10;
}
uint8_t* __oled_map_str_to_display(const char cha) { return ascii_display[cha - 33]; }