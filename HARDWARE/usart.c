#include "usart.h"
#include "sys.h"        // 正点原子系统头文件，包含 u8/u16 等类型定义

// 定义全局接收缓冲区及状态变量（与正点原子完全一致）
u8  USART_RX_BUF[USART_REC_LEN];
u16 USART_RX_STA = 0;

/**
  * @brief  串口1初始化函数
  * @param  bound: 波特率，如 115200
  */
void uart_init(u32 bound)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 1. 使能 USART1 和 GPIOA 时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA, ENABLE);

    // 2. PA9 (TX) 复用推挽输出
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 3. PA10 (RX) 浮空输入
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 4. USART1 参数配置
    USART_InitStructure.USART_BaudRate = bound;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_Init(USART1, &USART_InitStructure);

    // 5. 使能接收中断
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);

    // 6. 中断优先级配置（抢占优先级3，子优先级3）
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // 7. 使能 USART1
    USART_Cmd(USART1, ENABLE);
}

/**
  * @brief  USART1 中断服务函数（正点原子风格）
  * @note   接收数据以 0x0d 0x0a 结尾，USART_RX_STA 标记完成
  *         bit15: 接收完成标志
  *         bit14: 已收到 0x0d（回车）
  *         bit13~0: 已接收字节数
  */
void USART1_IRQHandler(void)
{
    u8 Res;
    if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
    {
        Res = USART_ReceiveData(USART1);
        if ((USART_RX_STA & 0x8000) == 0) // 接收未完成
        {
            if (USART_RX_STA & 0x4000) // 已收到 0x0d（回车）
            {
                if (Res != 0x0a)          // 如果不是 0x0a（换行），接收错误重置
                    USART_RX_STA = 0;
                else
                    USART_RX_STA |= 0x8000; // 接收完成
            }
            else // 未收到 0x0d
            {
                if (Res == 0x0d)          // 收到回车
                    USART_RX_STA |= 0x4000;
                else
                {
                    USART_RX_BUF[USART_RX_STA & 0x3FFF] = Res;
                    USART_RX_STA++;
                    if (USART_RX_STA > (USART_REC_LEN - 1))
                        USART_RX_STA = 0; // 缓冲区溢出，重置
                }
            }
        }
    }
}

/**
  * @brief  重定向 printf 到串口1（需在 Keil 中勾选 "Use MicroLIB"）
  * @note   若不想用 MicroLIB，可取消注释下方 _write 函数
  */
int fputc(int ch, FILE *f)
{
    USART_SendData(USART1, (uint8_t)ch);
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    return ch;
}

/* 若未勾选 "Use MicroLIB"，则取消下方注释，替代 fputc 方案
int _write(int file, char *ptr, int len)
{
    int i;
    for (i = 0; i < len; i++)
    {
        USART_SendData(USART1, (uint8_t)ptr[i]);
        while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
    }
    return len;
}
*/
