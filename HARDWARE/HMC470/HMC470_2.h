#ifndef _HMC470_2_H_
#define _HMC470_2_H_

#include "sys.h"

/*
 * HMC470 #2 parallel control pins (active low):
 * 1 dB=PB6, 2 dB=PB7, 4 dB=PB8, 8 dB=PB9, 16 dB=PB11
 */
#define HMC2_BIT_1DB        PBout(6)
#define HMC2_BIT_2DB        PBout(7)
#define HMC2_BIT_4DB        PBout(8)
#define HMC2_BIT_8DB        PBout(9)
#define HMC2_BIT_16DB       PBout(11)

void HMC470_2_GPIO_Init(void);
void HMC470_2_Set(uint8_t attenuation_db);
void HMC470_2_Set_db(float attenuation_db);

#endif
