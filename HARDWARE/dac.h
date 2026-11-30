#ifndef __DAC_H
#define __DAC_H

#include "stm32f10x.h"

// ★★★ 每个通道独立配置基准电压（单位：V）★★★
#define DAC_CH1_REF_VOLTAGE     3.09f   // DAC通道1（PA4）的参考电压
#define DAC_CH2_REF_VOLTAGE     3.11f   // DAC通道2（PA5）的参考电压

// DAC 分辨率 12 位
#define DAC_RESOLUTION      4096

/**
  * @brief  DAC 初始化（PA4、PA5 作为 DAC 输出）
  */
void DAC_Voltage_Init(void);

/**
  * @brief  设置 DAC 通道 1（PA4）输出电压
  * @param  voltage：目标电压值（单位：V），范围 0 ~ DAC_CH1_REF_VOLTAGE
  */
void DAC_SetVoltage_CH1(float voltage);

/**
  * @brief  设置 DAC 通道 2（PA5）输出电压
  * @param  voltage：目标电压值（单位：V），范围 0 ~ DAC_CH2_REF_VOLTAGE
  */
void DAC_SetVoltage_CH2(float voltage);

#endif /* __DAC_H */
