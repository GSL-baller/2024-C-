/************************************************************
                    AD9959 驱动程序
                    AD9959--单片机 
硬件连接:  CS          ——PA6;     
          SCLK        ——PB1;   
          UPDATE      ——PB0;    
          SP0         ——PA7;   
          SP1         ——PB12;    // 已从 PA2 改为 PB12
          SP2         ——PB10; 
          SP3         ——PC0;     
          SDIO0       ——PC5;      
          SDIO1       ——PC4;      
          SDIO2       ——PB13;     // 已从 PA3 改为 PB13
          SDIO3       ——PC8;      
   AD9959_PWR(PDC)   ——PA11;     
          RST         ——PA12;     
          GND         --GND(0V)  
**************************************************************/

#include "AD9959.h"

uint8_t FR1_DATA[3] = {0xD0,0x00,0x00}; // VCO gain control[23]=1, PLL[22:18]=10100(20倍频), Charge pump = 75uA
uint8_t FR2_DATA[2] = {0x00,0x00};      // 双方向扫描
double ACC_FRE_FACTOR = 8.589934592;    // 频率因子 = (2^32)/500000000
uint8_t CFR_DATA[3] = {0x00,0x03,0x02}; // 通道功能寄存器默认值

/************************************************************
** 函数名称 ：void AD9959_Init(void)  
** 函数功能 ：初始化控制AD9959需要用到的IO口,及寄存器
** 入口参数 ：无
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void AD9959_Init(void)  
{ 
    GPIO_InitTypeDef  GPIO_InitStructure;       
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB|RCC_APB2Periph_GPIOC, ENABLE);
    
    // GPIOA 初始化：移除 PA2、PA3，保留 PA6、PA7、PA11、PA12
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_6 | GPIO_Pin_11 | GPIO_Pin_12;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    // GPIOB 初始化：原有 PB0、PB1、PB10，新增 PB12、PB13
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_10 | GPIO_Pin_12 | GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    // GPIOC 初始化保持不变
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_8 | GPIO_Pin_4 | GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOC, &GPIO_InitStructure);
        
    Intserve();  // IO口电平状态初始化
    IntReset();  // AD9959复位  
    
    // 初始化功能寄存器
    AD9959_WriteData(FR1_ADD,3,FR1_DATA); // 写功能寄存器1
    AD9959_WriteData(FR2_ADD,2,FR2_DATA); // 写功能寄存器2
} 

// 延时函数
void delay1 (uint32_t length)
{
    length = length*12;
    while(length--);
}

/************************************************************
** 函数名称 ：void Intserve(void)		   
** 函数功能 ：IO口电平状态初始化
**************************************************************/
void Intserve(void)		   
{   
    AD9959_PWR = 0;
    CS = 1;
    SCLK = 0;
    UPDATE = 0;
    PS0 = 0;
    PS1 = 0;
    PS2 = 0;
    PS3 = 0;
    SDIO0 = 0;
    SDIO1 = 0;
    SDIO2 = 0;
    SDIO3 = 0;
}

/************************************************************
** 函数名称 ：void IntReset(void)		   
** 函数功能 ：AD9959复位
**************************************************************/
void IntReset(void)	  
{
    Reset = 0;
    delay1(1);
    Reset = 1;
    delay1(30);
    Reset = 0;
}

/************************************************************
** 函数名称 void IO_Update(void)  
** 函数功能 ： AD9959更新数据
**************************************************************/
void IO_Update(void)  
{
    UPDATE = 0;
    delay1(2);
    UPDATE = 1;
    delay1(4);
    UPDATE = 0;
}

/************************************************************
** 函数名称 ：void AD9959_WriteData(u8 RegisterAddress, u8 NumberofRegisters, u8 *RegisterData)
** 函数功能 ：使用模拟SPI向AD9959写数据
** 入口参数 ：RegisterAddress: 寄存器地址
                        NumberofRegisters: 要写入的字节数
                        *RegisterData: 数据起始地址
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void AD9959_WriteData(uint8_t RegisterAddress, uint8_t NumberofRegisters, uint8_t *RegisterData)
{
    uint8_t ControlValue = 0;
    uint8_t ValueToWrite = 0;
    uint8_t RegisterIndex = 0;
    uint8_t i = 0;

    ControlValue = RegisterAddress;
    // 写入地址
    SCLK = 0;
    CS = 0;	 
    for(i=0; i<8; i++)
    {
        SCLK = 0;
        if(0x80 == (ControlValue & 0x80))
            SDIO0 = 1;	  
        else
            SDIO0 = 0;	  
        SCLK = 1;
        ControlValue <<= 1;
    }
    SCLK = 0;
    // 写入数据
    for (RegisterIndex=0; RegisterIndex<NumberofRegisters; RegisterIndex++)
    {
        ValueToWrite = RegisterData[RegisterIndex];
        for (i=0; i<8; i++)
        {
            SCLK = 0;
            if(0x80 == (ValueToWrite & 0x80))
                SDIO0 = 1;	  
            else
                SDIO0 = 0;	  
            SCLK = 1;
            ValueToWrite <<= 1;
        }
        SCLK = 0;		
    }	
    CS = 1;
} 

/************************************************************
** 函数名称 ：void Write_CFTW0(uint32_t fre)
** 函数功能 ：写CFTW0通道频率转换字寄存器
** 入口参数 ： Freq:	写入频率，范围0~200 000 000 Hz
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void Write_CFTW0(uint32_t fre)
{
    uint8_t CFTW0_DATA[4] ={0x00,0x00,0x00,0x00};
    uint32_t Temp;            
    Temp = (uint32_t)fre * ACC_FRE_FACTOR;	 
    CFTW0_DATA[3] = (uint8_t)Temp;
    CFTW0_DATA[2] = (uint8_t)(Temp>>8);
    CFTW0_DATA[1] = (uint8_t)(Temp>>16);
    CFTW0_DATA[0] = (uint8_t)(Temp>>24);		
    AD9959_WriteData(CFTW0_ADD,4,CFTW0_DATA);
}

/************************************************************
** 函数名称 ：void Write_ACR(uint16_t Ampli)
** 函数功能 ：写ACR通道幅度转换字寄存器
** 入口参数 ：Ampli:    输出幅度,范围0~1023，对应输出幅度0~500mVpp左右
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void Write_ACR(uint16_t Ampli)
{ 
    uint32_t A_temp = 0;
    uint8_t ACR_DATA[3] = {0x00,0x00,0x00};
    A_temp = Ampli | 0x1000;
    
    ACR_DATA[1] = (uint8_t)(A_temp>>8);
    ACR_DATA[2] = (uint8_t)A_temp;
    AD9959_WriteData(ACR_ADD,3,ACR_DATA);
}

/************************************************************
** 函数名称 ：void Write_CPOW0(uint16_t Phase)
** 函数功能 ：写CPOW0通道相位转换字寄存器
** 入口参数 ：Phase:		输出相位,范围：0~16383(对应角度：0°~360°)
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void Write_CPOW0(uint16_t Phase)
{
    uint8_t CPOW0_data[2] = {0x00,0x00};
    CPOW0_data[1] = (uint8_t)Phase;
    CPOW0_data[0] = (uint8_t)(Phase>>8);
    AD9959_WriteData(CPOW0_ADD,2,CPOW0_data);
}

/************************************************************
** 函数名称 ：void Write_LSRR(uint8_t rsrr,uint8_t fsrr)
** 函数功能 ：写LSRR线性扫描斜率寄存器
** 入口参数 ：	rsrr:	上升斜率,范围：0~255
                            fsrr:	下降斜率,范围：0~255
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void Write_LSRR(uint8_t rsrr,uint8_t fsrr)
{
    uint8_t LSRR_data[2] = {0x00,0x00};
    LSRR_data[1] = rsrr;	
    LSRR_data[0] = fsrr;
    AD9959_WriteData(LSRR_ADD,2,LSRR_data);
}

/************************************************************
** 函数名称 ：void Write_RDW(uint32_t r_delta)
** 函数功能 ：写RDW上升增量寄存器
** 入口参数 ：r_delta:上升增量,0-4294967295
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void Write_RDW(uint32_t r_delta)
{
    uint8_t RDW_data[4] = {0x00,0x00,0x00,0x00};          
    RDW_data[3] = (uint8_t)r_delta;
    RDW_data[2] = (uint8_t)(r_delta>>8);
    RDW_data[1] = (uint8_t)(r_delta>>16);
    RDW_data[0] = (uint8_t)(r_delta>>24);		
    AD9959_WriteData(RDW_ADD,4,RDW_data);
}

/************************************************************
** 函数名称 ：void Write_FDW(uint32_t f_delta)
** 函数功能 ：写FDW下降增量寄存器
** 入口参数 ：f_delta:下降增量,0-4294967295
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void Write_FDW(uint32_t f_delta)
{
    uint8_t FDW_data[4] = {0x00,0x00,0x00,0x00};          
    FDW_data[3] = (uint8_t)f_delta;
    FDW_data[2] = (uint8_t)(f_delta>>8);
    FDW_data[1] = (uint8_t)(f_delta>>16);
    FDW_data[0] = (uint8_t)(f_delta>>24);		
    AD9959_WriteData(FDW_ADD,4,FDW_data);
}

/************************************************************
** 函数名称 ：void Write_Profile_Fre(uint8_t profile,uint32_t data)
** 函数功能 ：写Profile寄存器（频率）
** 入口参数 ：profile:	profile号(0~14)
                            data:	写入频率，范围0~200 000 000 Hz
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void Write_Profile_Fre(uint8_t profile,uint32_t data)
{
    uint8_t profileAddr;
    uint8_t Profile_data[4] = {0x00,0x00,0x00,0x00};
    uint32_t Temp;            
    Temp = (uint32_t)data * ACC_FRE_FACTOR;
    Profile_data[3] = (uint8_t)Temp;
    Profile_data[2] = (uint8_t)(Temp>>8);
    Profile_data[1] = (uint8_t)(Temp>>16);
    Profile_data[0] = (uint8_t)(Temp>>24);
    profileAddr = PROFILE_ADDR_BASE + profile;
    
    AD9959_WriteData(profileAddr,4,Profile_data);
}

/************************************************************
** 函数名称 ：void Write_Profile_Ampli(uint8_t profile,uint16_t data)
** 函数功能 ：写Profile寄存器（幅度）
** 入口参数 ：profile:	profile号(0~14)
                            data:	写入幅度,范围0~1023
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void Write_Profile_Ampli(uint8_t profile,uint16_t data)
{
    uint8_t profileAddr;
    uint8_t Profile_data[4] = {0x00,0x00,0x00,0x00};
    Profile_data[1] = (uint8_t)(data<<6);
    Profile_data[0] = (uint8_t)(data>>2);
    profileAddr = PROFILE_ADDR_BASE + profile;
    AD9959_WriteData(profileAddr,4,Profile_data);
}

/************************************************************
** 函数名称 ：void Write_Profile_Phase(uint8_t profile,uint16_t data)
** 函数功能 ：写Profile寄存器（相位）
** 入口参数 ：profile:	profile号(0~14)
                            data:	写入相位,范围：0~16383
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void Write_Profile_Phase(uint8_t profile,uint16_t data)
{
    uint8_t profileAddr;
    uint8_t Profile_data[4] = {0x00,0x00,0x00,0x00};
    Profile_data[1] = (uint8_t)(data<<2);
    Profile_data[0] = (uint8_t)(data>>6);
    profileAddr = PROFILE_ADDR_BASE + profile;
    AD9959_WriteData(profileAddr,4,Profile_data);
}

/************************************************************
** 函数名称 ：void AD9959_Set_Fre(uint8_t Channel,uint32_t Freq)
** 函数功能 ：设置通道的输出频率
** 入口参数 ：Channel:  输出通道  CH0-CH3
                         Freq:     输出频率，范围0~200 000 000 Hz
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void AD9959_Set_Fre(uint8_t Channel,uint32_t Freq)
{	 
    uint8_t CHANNEL[1] = {0x00};
    CHANNEL[0] = Channel;
    AD9959_WriteData(CSR_ADD,1,CHANNEL);
    Write_CFTW0(Freq);
} 

/************************************************************
** 函数名称 ：void AD9959_Set_Amp(uint8_t Channel, uint16_t Ampli)
** 函数功能 ：设置通道的输出幅度
** 入口参数 ：Channel:  输出通道 CH0-CH3
                            Ampli:    输出幅度,范围0~1023，对应输出幅度0~500mVpp左右
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void AD9959_Set_Amp(uint8_t Channel, uint16_t Ampli)
{ 
    uint8_t CHANNEL[1] = {0x00};
    CHANNEL[0] = Channel;
    AD9959_WriteData(CSR_ADD,1,CHANNEL);
    Write_ACR(Ampli);
}

/************************************************************
** 函数名称 ：void AD9959_Set_Phase(uint8_t Channel,uint16_t Phase)
** 函数功能 ：设置通道的输出相位
** 入口参数 ：Channel:  输出通道 CH0-CH3
                            Phase:		输出相位,范围：0~16383(对应角度：0°~360°)
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void AD9959_Set_Phase(uint8_t Channel,uint16_t Phase)
{
    uint8_t CHANNEL[1] = {0x00};
    CHANNEL[0] = Channel;
    AD9959_WriteData(CSR_ADD,1,CHANNEL);
    Write_CPOW0(Phase);
}

/************************************************************
** 函数名称 ：void AD9959_Modulation_Init(uint8_t Channel,uint8_t Modulation,uint8_t Sweep_en,uint8_t Nlevel)
** 函数功能 ：设置各个通道的调制模式。
** 入口参数 ： Channel:  	输出通道 CH0-CH3
                            Modulation:	调制模式 DISABLE_Mod，ASK，FSK，PSK
                            Sweep_en:		线性扫描模式 SWEEP_ENABLE / SWEEP_DISABLE
                            Nlevel：		调制电平选择 LEVEL_MOD_2、4、8、16
** 出口参数 ：无
** 函数说明 ：请参考芯片手册
**************************************************************/
void AD9959_Modulation_Init(uint8_t Channel,uint8_t Modulation,uint8_t Sweep_en,uint8_t Nlevel)
{
    uint8_t i=0;
    uint8_t CHANNEL[1] = {0x00};
    uint8_t FR1_data[3];
    uint8_t FR2_data[2];
    uint8_t CFR_data[3];
    for(i=0;i<3;i++)
    {
        FR1_data[i] = FR1_DATA[i];
        CFR_data[i] = CFR_DATA[i];
    }
    FR2_data[0] = FR2_DATA[0];
    FR2_data[1] = FR2_DATA[1];
        
    CHANNEL[0] = Channel;
    AD9959_WriteData(CSR_ADD,1,CHANNEL);
    
    FR1_data[1] = Nlevel;
    CFR_data[0] = Modulation;
    CFR_data[1] |= Sweep_en;
    CFR_data[2] = 0x00;

    if(Channel != 0)
    {
        AD9959_WriteData(FR1_ADD,3,FR1_data);
        AD9959_WriteData(FR2_ADD,2,FR2_data);
        AD9959_WriteData(CFR_ADD,3,CFR_data);
    }
}

/************************************************************
** 函数名称 ：void AD9959_SetFSK(uint8_t Channel, uint32_t *data,uint16_t Phase)
** 函数功能 ：设置FSK调制的参数
** 入口参数 ：Channel:  输出通道 CH0-CH3
                            *data:	调整频率数据的起始地址
                            Phase:	输出相位,范围：0~16383
** 出口参数 ：无
** 函数说明 ：FSK时幅度默认为最大
**************************************************************/
void AD9959_SetFSK(uint8_t Channel, uint32_t *data,uint16_t Phase)
{
    uint8_t i=0;
    uint8_t CHANNEL[1] = {0x00};	
	
    CHANNEL[0] = Channel;
    AD9959_WriteData(CSR_ADD,1,CHANNEL);
    Write_CPOW0(Phase);
    
    Write_CFTW0(data[0]);
    for(i=0;i<15;i++)
        Write_Profile_Fre(i, data[i+1]);	
}

/************************************************************
** 函数名称 ：void AD9959_SetASK(uint8_t Channel, uint16_t *data,uint32_t fre,uint16_t Phase)
** 函数功能 ：设置ASK调制的参数
** 入口参数 ：Channel:  输出通道 CH0-CH3
                            *data: 调整幅度数据的起始地址
                            Freq:		输出频率，范围0~200 000 000 Hz
                            Phase:	输出相位,范围：0~16383
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void AD9959_SetASK(uint8_t Channel, uint16_t *data,uint32_t fre,uint16_t Phase)
{
    uint8_t i=0;
    uint8_t CHANNEL[1] = {0x00};	
	
    CHANNEL[0] = Channel;
    AD9959_WriteData(CSR_ADD,1,CHANNEL);
    Write_CFTW0(fre);
    Write_CPOW0(Phase);
    
    Write_ACR(data[0]);
    for(i=0;i<15;i++)
        Write_Profile_Ampli(i, data[i+1]);	
}

/************************************************************
** 函数名称 ：void AD9959_SetPSK(uint8_t Channel, uint16_t *data,uint32_t fre,uint16_t Phase)
** 函数功能 ：设置PSK调制的参数
** 入口参数 ：Channel:  输出通道 CH0-CH3
                            *data:	调整相位数据的起始地址
                            Freq:		输出频率，范围0~200 000 000 Hz
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void AD9959_SetPSK(uint8_t Channel, uint16_t *data,uint32_t Freq)
{
    uint8_t i=0;
    uint8_t CHANNEL[1] = {0x00};	
	
    CHANNEL[0] = Channel;
    AD9959_WriteData(CSR_ADD,1,CHANNEL);
    Write_CFTW0(Freq);
    
    Write_CPOW0(data[0]);
    for(i=0;i<15;i++)
        Write_Profile_Phase(i, data[i+1]);	
}

/************************************************************
** 函数名称 ：void AD9959_SetFre_Sweep(uint8_t Channel, uint32_t s_data,uint32_t e_data,uint8_t fsrr,uint8_t rsrr,uint32_t r_delta,uint32_t f_delta,uint16_t Phase)
** 函数功能 ：设置线性扫频的参数
** 入口参数 ：Channel:  输出通道 CH0-CH3
                            s_data:	起始频率，范围0~200 000 000 Hz
                            e_data:	结束频率，范围0~200 000 000 Hz
                            r_delta:上升步长频率,0~200 000 000Hz
                            f_delta:下降步长频率,0~200 000 000Hz
                            rsrr:		上升斜率,范围：1~255
                            fsrr:		下降斜率,范围：1~255
                            Ampli:	输出幅度,范围0~1023
                            Phase:	输出相位,范围：0~16383
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void AD9959_SetFre_Sweep(uint8_t Channel, uint32_t s_data,uint32_t e_data,uint32_t r_delta,uint32_t f_delta,uint8_t rsrr,uint8_t fsrr,uint16_t Ampli,uint16_t Phase)
{
    uint8_t CHANNEL[1] = {0x00};
    uint32_t Fer_data = 0;            
    
    CHANNEL[0] = Channel;
    AD9959_WriteData(CSR_ADD,1,CHANNEL);
    
    Write_CPOW0(Phase);
    Write_ACR(Ampli);
    
    Write_LSRR(rsrr,fsrr);
    
    Fer_data = (uint32_t)r_delta * ACC_FRE_FACTOR;
    Write_RDW(Fer_data);
    
    Fer_data = (uint32_t)f_delta * ACC_FRE_FACTOR;
    Write_FDW(Fer_data);
    
    Write_CFTW0(s_data);
    Write_Profile_Fre(0, e_data);
}

/************************************************************
** 函数名称 ：void AD9959_SetAmp_Sweep(uint8_t Channel, uint32_t s_Ampli,uint16_t e_Ampli,uint32_t r_delta,uint32_t f_delta,uint8_t rsrr,uint8_t fsrr,uint32_t fre,uint16_t Phase)
** 函数功能 ：设置线性扫幅的参数
** 入口参数 ：Channel:  输出通道 CH0-CH3
                            s_Ampli:	起始幅度，控制值0~1023
                            e_Ampli:	结束幅度
                            r_delta:	上升步长幅度,0~1023
                            f_delta:	下降步长幅度,0~1023
                            rsrr:			上升斜率,范围：1~255
                            fsrr:			下降斜率,范围：1~255
                            fre:			输出频率，范围0~200 000 000 Hz
                            Phase:		输出相位,范围：0~16383
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void AD9959_SetAmp_Sweep(uint8_t Channel, uint32_t s_Ampli,uint16_t e_Ampli,uint32_t r_delta,uint32_t f_delta,uint8_t rsrr,uint8_t fsrr,uint32_t fre,uint16_t Phase)
{
    uint8_t CHANNEL[1] = {0x00};
    uint8_t ACR_data[3] = {0x00,0x00,0x00};
        
    CHANNEL[0] = Channel;
    AD9959_WriteData(CSR_ADD,1,CHANNEL);
    
    Write_CFTW0(fre);
    Write_CPOW0(Phase);
    
    Write_LSRR(rsrr,fsrr);
    
    Write_RDW(r_delta << 22);  // 上升步长
    Write_FDW(f_delta << 22);  // 下降步长

    ACR_data[1] = (uint8_t)(s_Ampli >> 8);
    ACR_data[2] = (uint8_t)s_Ampli;
    AD9959_WriteData(ACR_ADD,3,ACR_data); // 起始幅度
                    
    Write_Profile_Ampli(0, e_Ampli); // 结束幅度
}

/************************************************************
** 函数名称 ：void AD9959_SetPhase_Sweep(uint8_t Channel, uint16_t s_data,uint16_t e_data,uint16_t r_delta,uint16_t f_delta,uint8_t rsrr,uint8_t fsrr,uint32_t fre,uint16_t Ampli)
** 函数功能 ：设置线性扫相的参数
** 入口参数 ：Channel:  输出通道 CH0-CH3
                            s_data:	起始相位，范围：0~16383
                            e_data:	结束相位
                            r_delta:上升步长,范围：0~16383
                            f_delta:下降步长
                            rsrr:		上升斜率,范围：1~255
                            fsrr:		下降斜率,范围：1~255
                            fre:		输出频率，范围0~200 000 000 Hz
                            Ampli:	输出幅度,范围0~1023
** 出口参数 ：无
** 函数说明 ：无
**************************************************************/
void AD9959_SetPhase_Sweep(uint8_t Channel, uint16_t s_data,uint16_t e_data,uint16_t r_delta,uint16_t f_delta,uint8_t rsrr,uint8_t fsrr,uint32_t fre,uint16_t Ampli)
{
    uint8_t CHANNEL[1] = {0x00};
    
    CHANNEL[0] = Channel;
    AD9959_WriteData(CSR_ADD,1,CHANNEL);
    
    Write_CFTW0(fre);
    Write_ACR(Ampli);
    
    Write_LSRR(rsrr,fsrr);
    
    Write_RDW(r_delta << 18); // 上升步长
    Write_FDW(f_delta << 18); // 下降步长
    
    Write_CPOW0(s_data);        // 起始相位
    Write_Profile_Phase(0, e_data); // 结束相位
}
