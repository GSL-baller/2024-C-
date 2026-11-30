#include "HMC470_2.h"

void HMC470_2_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitStructure.GPIO_Pin =
        GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    /* HMC470 control is active low; all high selects the 0 dB state. */
    GPIO_SetBits(
        GPIOB,
        GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_11);
}

void HMC470_2_Set(uint8_t attenuation_db)
{
    if (attenuation_db > 31u)
    {
        attenuation_db = 31u;
    }

    HMC2_BIT_1DB  = (attenuation_db & 0x01u) ? 0 : 1;
    HMC2_BIT_2DB  = (attenuation_db & 0x02u) ? 0 : 1;
    HMC2_BIT_4DB  = (attenuation_db & 0x04u) ? 0 : 1;
    HMC2_BIT_8DB  = (attenuation_db & 0x08u) ? 0 : 1;
    HMC2_BIT_16DB = (attenuation_db & 0x10u) ? 0 : 1;
}

void HMC470_2_Set_db(float attenuation_db)
{
    uint8_t value;

    if (attenuation_db < 0.0f)
    {
        attenuation_db = 0.0f;
    }
    else if (attenuation_db > 31.0f)
    {
        attenuation_db = 31.0f;
    }

    value = (uint8_t)(attenuation_db + 0.5f);
    HMC470_2_Set(value);
}
