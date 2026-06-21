#include "oled.h"
#include "iic.h"
#include <stdint.h>
#include <string.h>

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
    memset(zero, 0, (OLED_PAGES - 1) * (OLED_COLUMN_PER_PAGE - 1));
    oled_Flush(zero);
}
void oled_Test()
{

    static oled_gddram test = {{

    }};
    memset(test, 0xff, sizeof(uint8_t) * 1);
    oled_Flush(test);
}
void oled_ToggleDisplaySource(uint8_t source)
{
    int real = 0;
    uint8_t cmd[] = {OLED_ctrl_Send_CMD, OLED_cmd_Set_DisplaySource(source)};
    iic_Send(OLED_ADDRESS, cmd, 2, &real);
}