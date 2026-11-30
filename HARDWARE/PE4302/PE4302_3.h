#ifndef _PE4302_3_H_
#define _PE4302_3_H_

#include "sys.h"
#include "delay.h"

/* PE4302 #3: LE=PC1, CLK=PC2, DAT=PC3 */
#define PE3_LE             PCout(1)
#define PE3_CLK            PCout(2)
#define PE3_DAT            PCout(3)

#define PE3_LE_EN          PE3_LE = 1
#define PE3_LE_DIS         PE3_LE = 0
#define PE3_CLK_0          PE3_CLK = 0
#define PE3_CLK_1          PE3_CLK = 1
#define PE3_DAT_0          PE3_DAT = 0
#define PE3_DAT_1          PE3_DAT = 1

void PE4302_3_GPIO_Init(void);
void PE4302_3_Set(uint8_t db);
void PE4302_3_Set_db(float db);

#endif
