#include "dac.h"

/**
  * @brief  DAC 初始化（禁用输出缓冲器，支持0V输出）
  */
void DAC_Voltage_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    DAC_InitTypeDef  DAC_InitStruct;

    // 1. 使能 DAC 和 GPIOA 时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_DAC, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    // 2. 配置 PA4 (DAC1) 和 PA5 (DAC2) 为模拟输入模式
    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_4 | GPIO_Pin_5;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_AIN;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    // 3. 配置 DAC 通道 1（禁用缓冲器）
    DAC_InitStruct.DAC_Trigger          = DAC_Trigger_None;
    DAC_InitStruct.DAC_WaveGeneration   = DAC_WaveGeneration_None;
    DAC_InitStruct.DAC_LFSRUnmask_TriangleAmplitude = DAC_LFSRUnmask_Bit0;
    DAC_InitStruct.DAC_OutputBuffer     = DAC_OutputBuffer_Disable;
    DAC_Init(DAC_Channel_1, &DAC_InitStruct);

    // 4. 配置 DAC 通道 2（同样禁用）
    DAC_Init(DAC_Channel_2, &DAC_InitStruct);

    // 5. 使能 DAC 通道 1 和 2
    DAC_Cmd(DAC_Channel_1, ENABLE);
    DAC_Cmd(DAC_Channel_2, ENABLE);

    // 6. 初始输出电压为 0V
    DAC_SetVoltage_CH1(0.0f);
    DAC_SetVoltage_CH2(0.0f);
}

/**
  * @brief  内部辅助函数：将电压转换为数字量（带通道参考电压）
  */
static uint16_t DAC_VoltageToDigital(float voltage, float ref_voltage)
{
    uint16_t digital_value;

    if (voltage <= 0.0f) {
        digital_value = 0;
    } else if (voltage >= ref_voltage) {
        digital_value = DAC_RESOLUTION - 1;
    } else {
        digital_value = (uint16_t)((voltage / ref_voltage) * DAC_RESOLUTION);
    }
    return digital_value;
}

/**
  * @brief  设置 DAC 通道 1（PA4）输出电压
  */
void DAC_SetVoltage_CH1(float voltage)
{
    uint16_t digital_value = DAC_VoltageToDigital(voltage, DAC_CH1_REF_VOLTAGE);
    DAC_SetChannel1Data(DAC_Align_12b_R, digital_value);
}

/**
  * @brief  设置 DAC 通道 2（PA5）输出电压
  */
void DAC_SetVoltage_CH2(float voltage)
{
    uint16_t digital_value = DAC_VoltageToDigital(voltage, DAC_CH2_REF_VOLTAGE);
    DAC_SetChannel2Data(DAC_Align_12b_R, digital_value);
}
