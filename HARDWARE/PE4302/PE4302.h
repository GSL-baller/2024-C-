#ifndef _PE4302_H_
#define _PE4302_H_

#include "sys.h"
#include "delay.h"
/*
	将更改成自己控制板的引脚。PE_LE_0脚改成PC2控制，则定义"#define PE_LE_0 PCout(2)"
	注意！！！
	更改完成后需在“void PE4302_GPIO_Init(void)”初始化对应的引脚
*/
#define PE_LE						PCout(9)
#define PE_CLK					PCout(10)
#define PE_DAT					PCout(11)

#define PE_LE_EN      PE_LE = 1
#define PE_LE_DIS     PE_LE = 0

#define PE_CLK_0        PE_CLK = 0
#define PE_CLK_1        PE_CLK = 1

#define PE_DAT_0        PE_DAT = 0
#define PE_DAT_1        PE_DAT = 1

void PE4302_GPIO_Init(void);//PE4302 I/O初始化
void PE4302_Set(uint8_t db);//设定PE4302的衰减值 范围：0~63，对应衰减值0~31.5dB
void PE4302_Set_db(float db);//设定PE4302的衰减值(db 范围（0~31.75）)
#endif
