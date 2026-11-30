#ifndef _PE4302_2_H_
#define _PE4302_2_H_

#include "sys.h"
#include "delay.h"

/* PE4302 #2: LE=PB6, CLK=PB7, DAT=PB8 */
#define PE2_LE             PBout(6)
#define PE2_CLK            PBout(7)
#define PE2_DAT            PBout(8)

#define PE2_LE_EN          PE2_LE = 1
#define PE2_LE_DIS         PE2_LE = 0
#define PE2_CLK_0          PE2_CLK = 0
#define PE2_CLK_1          PE2_CLK = 1
#define PE2_DAT_0          PE2_DAT = 0
#define PE2_DAT_1          PE2_DAT = 1

void PE4302_2_GPIO_Init(void);
void PE4302_2_Set(uint8_t db);
void PE4302_2_Set_db(float db);

#endif
