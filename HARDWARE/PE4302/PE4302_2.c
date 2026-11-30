#include "PE4302_2.h"

void PE4302_2_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    GPIO_ResetBits(GPIOB, GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8);
}

void PE4302_2_Set(uint8_t db)
{
    uint8_t i;

    db &= 0x3F;
    PE2_CLK_0;
    delay_us(500);
    PE2_LE_EN;
    delay_us(500);

    for (i = 0; i < 6; i++)
    {
        if ((db >> 5) != 0)
        {
            PE2_DAT_1;
        }
        else
        {
            PE2_DAT_0;
        }
        delay_us(500);
        PE2_CLK_1;
        delay_us(500);
        db = (db << 1) & 0x3F;
        PE2_CLK_0;
        delay_us(500);
    }

    PE2_LE_DIS;
    delay_us(500);
    PE2_DAT_0;
}

void PE4302_2_Set_db(float db)
{
    uint16_t value;

    if (db < 0.0f) db = 0.0f;
    if (db > 31.5f) db = 31.5f;
    value = (uint16_t)(db * 2.0f + 0.5f);
    PE4302_2_Set((uint8_t)value);
}
