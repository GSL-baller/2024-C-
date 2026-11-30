#ifndef _HMC470_3_H_
#define _HMC470_3_H_

#include "sys.h"

/*
 * HMC470 #3 parallel control pins (active low):
 * 1 dB=PC1, 2 dB=PC2, 4 dB=PC3, 8 dB=PC6, 16 dB=PC7
 */
#define HMC3_BIT_1DB        PCout(1)
#define HMC3_BIT_2DB        PCout(2)
#define HMC3_BIT_4DB        PCout(3)
#define HMC3_BIT_8DB        PCout(6)
#define HMC3_BIT_16DB       PCout(7)

void HMC470_3_GPIO_Init(void);
void HMC470_3_Set(uint8_t attenuation_db);
void HMC470_3_Set_db(float attenuation_db);

#endif
