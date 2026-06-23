#ifndef __OLED_H
#define __OLED_H

#include "common.h"
#include "iic.h"
#include <stdint.h>
#include <stdio.h>

#define OLED_ADDRESS 0x3c
#define OLED_PAGES 8
#define OLED_ROWS 64
#define OLED_COLUMNS 128
#define OLED_COLUMN_PER_PAGE 128
#define OLED_BIT_PER_COLUMN 8
#define OLED_GDDRAM (OLED_COLUMNS * OLED_ROWS)
#define OLED_CHAR_HEIGHT 8
#define OLED_CHAR_WIDTH 8
#define OLED_LINES (OLED_ROWS / OLED_CHAR_HEIGHT)
#define OLED_CHARS_PER_LINE (OLED_COLUMNS / OLED_CHAR_WIDTH)
#define OLED_MAX_CHARS (OLED_LINES * OLED_CHARS_PER_LINE)

#define OLED_DISPLAYSOURCE_RAM 0x00
#define OLED_DISPLAYSOURCE_AllPIXEL 0x01
#define OLED_LIGHTBIT_1 0x00
#define OLED_LIGHTBIT_0 0x01
#define OLED_SCROLL_LEFT 0x01
#define OLED_SCROLL_RIGHT 0x00
#define OLED_SCROLL_VLEFT 0x02
#define OLED_SCROLL_VRIGHT 0x01
#define OLED_SCROLL_INTERVAL_5Frame 0x00
#define OLED_SCROLL_INTERVAL_64Frame 0x01
#define OLED_SCROLL_INTERVAL_128Frame 0x02
#define OLED_SCROLL_INTERVAL_256Frame 0x03
#define OLED_SCROLL_INTERVAL_3Frame 0x04
#define OLED_SCROLL_INTERVAL_4Frame 0x05
#define OLED_SCROLL_INTERVAL_25Frame 0x06
#define OLED_SCROLL_INTERVAL_2Frame 0x07
#define OLED_RAMADDRESSMODE_HORIZONTAL 0x00
#define OLED_RAMADDRESSMODE_VERTICAL 0x01
#define OLED_RAMADDRESSMODE_PAGE 0x02
#define OLED_RAMADDRESSMODE_INVALID 0x03
#define OLED_SEGMENTREMAP_COLUMN0TOSEG0 0x00
#define OLED_SEGMENTREMAP_COLUMN127TOSEG0 0x01
#define OLED_COMOUTPUTDIRECTION_0TON 0x00
#define OLED_COMOUTPUTDIRECTION_NTO0 0x80
#define OLED_COMPINSHARDWARECONFIG_SEQUENTIAL 0x00
#define OLED_COMPINSHARDWARECONFIG_ALTERNATIVE 0x10
#define OLED_COMPINSHARDWARECONFIG_DISABLEREMAP 0x00
#define OLED_COMPINSHARDWARECONFIG_ENABLEREMAP 0x20
#define OLED_DESELECTLEVEL_65 0x00
#define OLED_DESELECTLEVEL_77 0x20
#define OLED_DESELECTLEVEL_83 0x30

#define OLED_ctrl_Send_DATA 0x40 // 01 000000
#define OLED_ctrl_Send_CMD 0x00  // 00 000000

#define OLED_cmd_Set_Contrast(contrast) 0x81, (contrast)     // reset contast=0x7f
#define OLED_cmd_Set_DisplaySource(source) (0xa4 | (source)) //
#define OLED_cmd_Set_LightBit(lightbit) (0xa6 | (lightbit))
#define OLED_cmd_Set_ScrollScreenHorizontally(direction, start_page, interval, end_page)           \
    (0x26 | (direction)), 0x00, (0x00 | (start_page)), (0x00 | (interval)), (0x00 | (end_page))
#define OLED_cmd_Set_ScrollScreenVerticallyAndHorizontally(vdirection, start_page, interval,       \
                                                           end_page, vertical_scroll_offset)       \
    (0x28 | (vdirection)), 0x00, (0x00 | (start_page)), (0x00 | (interval)), (0x00 | (end_page)),  \
        (vertical_scroll_offset)
#define OLED_cmd_Set_ScrollScreenVerticalArea(fixed_rows, scroll_rows)                             \
    0xa3, (0x00 | (fixed_rows)), (0x00 | (scroll_rows))
#define OLED_cmd_Set_StartColumn(column)                                                           \
    (0x00 | ((column) & 0x0f)), (0x10 | (((column) & 0x70) >> 4))
#define OLED_cmd_Set_RAMAddressMode(mode) 0x20, (0x00 | (mode))
#define OLED_cmd_Set_DisplayColumnArea(start_column, end_column)                                   \
    0x21, (0x00 | (start_column)), (0x00 | (end_column))
#define OLED_cmd_Set_DisplayPageArea(start_page, end_page)                                         \
    0x22, (0x00 | (start_page)), (0x00 | (end_page))
#define OLED_cmd_Set_StartPage(page) (0xb0 | ((page) & 0x07))
#define OLED_cmd_Set_StartRow(row) (0x40 | ((row) & 0x3f))
#define OLED_cmd_Set_SegmentRemap(remap) (0xa0 | (remap))
#define OLED_cmd_Set_MultiplexRatio(mux) 0xa8, (0x00 | ((mux) & 0x3f))
#define OLED_cmd_Set_COMOutputDirection(direction) (0xc0 | (direction))
#define OLED_cmd_Set_VerticalDisplayOffset(offset) 0xd3, (0x00 | ((offset) & 0x3f))
#define OLED_cmd_Set_COMPinsHardwareConfig(config, able) 0xda, (0x02 | ((config) | (able)))
#define OLED_cmd_Set_DivideRatioAndOscillatorFreq(ratio, freq)                                     \
    0xd5, (((ratio) & 0x0f) | (((freq) & 0x0f) << 4))
#define OLED_cmd_Set_PreChargePeriod(phase1, phase2)                                               \
    0xd9, (((phase1) & 0x0f) | (((phase2) & 0x0f) << 4))
#define OLED_cmd_Set_DeselectLevel(level) 0xdb, (level)

#define OLED_cmd_TurnOn_ChargePump 0x8d, 0x14
#define OLED_cmd_TurnOff_ChargePump 0x8d, 0x10
#define OLED_cmd_Active_ScrollScreen 0x2f
#define OLED_cmd_Active_Screen 0xaf
#define OLED_cmd_Deactive_Screen 0xae
#define OLED_cmd_Deactive_ScrollScreen 0x2e
#define OLED_cmd_NOP 0xe3
typedef uint8_t oled_gddram[OLED_PAGES][OLED_COLUMN_PER_PAGE];
void oled_Init();
void oled_Flush(oled_gddram data);
void oled_Clear();
void oled_Clean();
void oled_Test();
void oled_Display(const char* str);
void oled_Draw_String(int start_line, const char* str);
void oled_Draw_Line(int x1, int y1, int x2, int y2);
void oled_Draw_Circle(int center_x, int center_y, int radius);
void oled_Draw_Rectangle(int topleft_x, int topleft_y, int height, int width);
void oled_Draw_Triangle(int x1, int y1, int x2, int y2, int x3, int y3);
void oled_Draw_Ellipse(int center_x, int center_y, int rx, int ry);

void oled_Draw_Filled_Circle(int center_x, int center_y, int radius);
void oled_Draw_Filled_Rectangle(int topleft_x, int topleft_y, int height, int width);
void oled_Draw_Filled_Triangle(int x1, int y1, int x2, int y2, int x3, int y3);
void oled_Draw_Filled_Ellipse(int center_x, int center_y, int rx, int ry);
void oled_Draw_Filled_Polygon(int points[][2], int num_points);
void oled_Draw_Point(int x, int y);

void oled_SetIntervalBetweenFrame(int n_ms);
#endif