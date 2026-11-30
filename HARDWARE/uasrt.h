#ifndef __USART_H
#define __USART_H

#include "stm32f10x.h"
#include <stdio.h>

// 串口接收使能开关（1：使能接收；0：禁用）
#define EN_USART1_RX         1

// 接收缓冲区大小（字节），必须小于 2^14（16384）
#define USART_REC_LEN        200

// 全局变量声明（正点原子风格，供其他文件引用）
extern u8  USART_RX_BUF[USART_REC_LEN];
extern u16 USART_RX_STA;

// 函数声明
void uart_init(u32 bound);

#endif
