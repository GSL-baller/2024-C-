/**********************************************************
                       康威电子
本程序只供学习使用，未经作者许可，不得用于其它任何用途											 
功能：PE4302模块固定衰减值
时间：2024/11/6
版本：1.5
作者：康威电子
其他：程序仅供功能验证，如需更精确测量或更复杂功能请自行编写程序。
			更多电子需求，请到淘宝店，康威电子竭诚为您服务 ^_^
			https://kvdz.taobao.com/
**********************************************************/
#include "PE4302.h"

/****************************************************************
函数名称: PE4302_GPIO_Init 
功    能: 管脚初始化 
参    数: 无
返回值  : 无 
*****************************************************************/ 
void PE4302_GPIO_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);	 //使能PC端口时钟

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9|GPIO_Pin_10|GPIO_Pin_11;		
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 //推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		 //IO口速度为50MHz
	GPIO_Init(GPIOC, &GPIO_InitStructure);					 //根据设定参数初始化GPIOC
	GPIO_SetBits(GPIOC,GPIO_Pin_9|GPIO_Pin_10|GPIO_Pin_11);					 //PBC 输出高
}
/**************************************************************** 
函数名称: PE4302_0_Set 
功    能: 衰减值设置 
参    数: db:衰减值 范围：0~63，对应衰减值0~31.5dB
返回值  : 无 
*****************************************************************/ 
void PE4302_Set(uint8_t db)
{
  uint8_t i;
  uint8_t W_DB;
  db = db&0X3F;
	
  PE_CLK_0;
	delay_us(500);
  PE_LE_EN;
	delay_us(500);
  for(i = 0; i < 6;i++)
  {
    W_DB = (db>>5);
    if(W_DB == 1)
    {
      PE_DAT_1;
    }
    else
    {
      PE_DAT_0;
    }
		delay_us(500);
    PE_CLK_1;
		delay_us(500);
    db = (db << 1)&0X3F;
    PE_CLK_0;
		delay_us(500);
  }
  PE_LE_DIS;
	delay_us(500);
	PE_DAT_0;
}
/**********************************************************
* 函数功能：PE4302设置 衰减值
* 入口参数：db：衰减值		范围：0~31.5db
* 返回数值：无
* 其他：
**********************************************************/
void PE4302_Set_db(float db)
{
	uint16_t temp=0;
	db=db/31.5;
	temp=(uint16_t)(db*63);
	PE4302_Set(temp);
}

