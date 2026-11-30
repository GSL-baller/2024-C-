#ifndef __USART_H
#define __USART_H

#include "stdio.h"	
#include "sys.h" 

#define USART_REC_LEN  			200  	// 最大接收字节数
#define EN_USART2_RX 			1		// 使能接收

extern u8  USART_RX_BUF[USART_REC_LEN];
extern u16 USART_RX_STA;

void uart2_init(u32 bound);   // USART2 初始化

#endif
