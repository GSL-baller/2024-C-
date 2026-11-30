#include "stm32_config.h"
#include "stdio.h"
#include "AD9959.h"
#include "PE4302.h"
#include "HMC470_2.h"
#include "HMC470_3.h"
#include "dac.h"
#include "usart.h"
#include <math.h>

const char* changed;

void AM_Start()    //输出AM信号
{
	AD9959_Init();								//初始化控制AD9959需要用到的IO口,及寄存器
	AD9959_Set_Fre(CH0, 2000000);	//设置通道0频率
	AD9959_Set_Fre(CH1, 30000000);	//设置通道1频率
	AD9959_Set_Fre(CH2, 30000000);	//设置通道2频率
	AD9959_Set_Fre(CH3, 2000000);	//设置通道3频率
		
	AD9959_Set_Amp(CH0, 1023); 		//设置通道0幅度
	AD9959_Set_Amp(CH1, 1023); 		//设置通道1幅度
	AD9959_Set_Amp(CH2, 1023); 		//设置通道2幅度
	AD9959_Set_Amp(CH3, 1023); 		//设置通道3幅度

	AD9959_Set_Phase(CH0, 0);			//设置通道0相位控制值0(0度)，范围0~16383
	AD9959_Set_Phase(CH1, 0);	//设置通道1相位控制值
	AD9959_Set_Phase(CH2, 0);	//设置通道2相位控制值
	AD9959_Set_Phase(CH3, 0);	//设置通道3相位控制值
	IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
}


void CW_Start()    //输出CW信号
{
	AD9959_Init();								//初始化控制AD9959需要用到的IO口,及寄存器
	AD9959_Set_Fre(CH0, 0);	//设置通道0频率
	AD9959_Set_Fre(CH1, 30000000);	//设置通道1频率
	AD9959_Set_Fre(CH2, 30000000);	//设置通道2频率
	AD9959_Set_Fre(CH3, 0);	//设置通道3频率
		
	AD9959_Set_Amp(CH0, 0); 		//设置通道0幅度控制值
	AD9959_Set_Amp(CH1, 1023); 		//设置通道1幅度控制值
	AD9959_Set_Amp(CH2, 1023); 		//设置通道2幅度控制值
	AD9959_Set_Amp(CH3, 0); 		//设置通道3幅度控制值

	AD9959_Set_Phase(CH0, 0);			//设置通道0相位
	AD9959_Set_Phase(CH1, 0);	//设置通道1相位
	AD9959_Set_Phase(CH2, 0);	//设置通道2相位
	AD9959_Set_Phase(CH3, 0);	//设置通道3相位
	IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
}


void CH1_set(uint32_t fre)   //直路载波设置
{
	AD9959_Set_Fre(CH1, fre);	//设置通道1频率
	IO_Update();
}

void CH2_set(uint32_t fre, uint16_t del, uint16_t pha)   //多径载波设置
{
	//计算相位控制值
	uint16_t phase_control;
    uint32_t base_val = (uint32_t)pha * 16384u / 360u;
    uint32_t delay_val = (uint32_t)((uint64_t)del * fre * 16384ull / 1000000000ull);
    phase_control = (uint16_t)((base_val + delay_val) % 16384u);  
	
	AD9959_Set_Fre(CH2, fre);
	AD9959_Set_Phase(CH2, phase_control);	//设置通道1相位
	IO_Update();
}


#define amp_max 500
uint16_t Amptitude(uint16_t amp)   //计算幅度控制值 
{
	return (uint16_t)((uint32_t)amp * 1023 / amp_max);
}


void Modulation_Index_set1(uint16_t x, uint16_t amp)  //调制度控制
{
    uint16_t bias_0_1mV = (uint16_t)(((uint32_t)amp * 500 + (uint32_t)x / 2) / (uint32_t)x);
    float dc_bias_mV = (float)bias_0_1mV / 10.0f;     

    DAC_SetVoltage_CH1(dc_bias_mV / 1000.0f);  //输出直流偏置
}

void Modulation_Index_set2(uint16_t x, uint16_t amp)  //调制度控制
{
    uint16_t bias_0_1mV = (uint16_t)(((uint32_t)amp * 500 + (uint32_t)x / 2) / (uint32_t)x);
    float dc_bias_mV = (float)bias_0_1mV / 10.0f;     

    DAC_SetVoltage_CH2(dc_bias_mV / 1000.0f);  //输出直流偏置
}

void Amplitude_set(uint16_t amp)
{
    float ideal_attenuation_db;
    float residual_db;
    float dds_scale;
    uint8_t attenuation_db;
    uint16_t dds_amp;

    /* amp范围100～1000 mV；AD9959满幅经后级放大后按1200 mV计算。 */
    if (amp < 100u)
    {
        amp = 100u;
    }
    else if (amp > 1000u)
    {
        amp = 1000u;
    }

    /* HMC470以1 dB为步进，向下选择档位以保证AD9959只需降低幅度。 */
    ideal_attenuation_db = 20.0f * log10f(1125.0f / (float)amp);
    attenuation_db = (uint8_t)floorf(ideal_attenuation_db);

    /* AD9959只补偿不足1 dB的余量，控制字保持在约912～1023。 */
    residual_db = ideal_attenuation_db - (float)attenuation_db;
    dds_scale = powf(10.0f, -residual_db / 20.0f);
    dds_amp = (uint16_t)(1023.0f * dds_scale + 0.5f);

    if (dds_amp > 1023u)
    {
        dds_amp = 1023u;
    }

    HMC470_2_Set(attenuation_db);
    HMC470_3_Set(attenuation_db);

    AD9959_Set_Amp(CH1, dds_amp);
    AD9959_Set_Amp(CH2, dds_amp);
    IO_Update();
}

#define VREF_VALUE  3225    // STM32F103的DAC基准电压，通常为3.3V (单位mV)
#define MIN_Voltage 100     // 最小可设幅值 (mVpp)
#define MAX_Voltage 5000    // 最大可设幅值 (mVpp)



void AGC_Set_Amplitude(uint16_t target_mVpp)
{
    float base_error_mV;
    float high_error_mV;
    float corrected_mVpp;
    float ctrl_voltage_mV;

    /* 输出范围限制为50～1000 mVpp */
    if (target_mVpp < 50u)
    {
        target_mVpp = 50u;
    }

    if (target_mVpp > 1000u)
    {
        target_mVpp = 1000u;
    }

    /*
     * 50～1000 mVpp整体可能偏小10 mV以内，
     * 统一增加10 mV补偿。
     */
    base_error_mV = 10.0f;

    /*
     * 高幅度区域的额外补偿：
     * 700以下：0
     * 800：10 mV
     * 900：30 mV
     * 1000：40 mV
     */
    if (target_mVpp <= 700u)
    {
        high_error_mV = 0.0f;
    }
    else if (target_mVpp <= 800u)
    {
        high_error_mV =
            ((float)target_mVpp - 700.0f) * 10.0f / 100.0f;
    }
    else if (target_mVpp <= 900u)
    {
        high_error_mV =
            10.0f +
            ((float)target_mVpp - 800.0f) * 20.0f / 100.0f;
    }
    else
    {
        high_error_mV =
            30.0f +
            ((float)target_mVpp - 900.0f) * 10.0f / 100.0f;
    }

    /*
     * 总补偿：
     * 1. 加上统一10 mV补偿
     * 2. 加上高幅度额外补偿
     * 3. 再补偿实际输出只有设置值0.9倍
     */
    corrected_mVpp =
        ((float)target_mVpp +
         base_error_mV +
         high_error_mV) / 0.9f;

    ctrl_voltage_mV =
        223.0f * logf(corrected_mVpp) + 502.3f;

    DAC_SetVoltage_CH2(ctrl_voltage_mV / 1000.0f);
}

int   test_num = 0;
float test_float = 0;
char  str[100];
char  temp_str_to_int[100];
char  change_flag;
int   mode_flag = 0;
int   temp_index;
int   temp_int;

int   freq_my = 30;         // MHz
float vpp_my = 0.1;         // V
float mod_rate_my = 0.3;    // 
int   latency_my = 50;      // ns
int   ampli_decay_my = 0;   // dB
int   init_phase_my = 0;    // degree


void HMI_send_string(char* name, char* showdata)
{
    // printf("t0.txt=\"%d\"\xff\xff\xff", num);
    printf("%s=\"%s\"\xff\xff\xff", name, showdata);
}
void HMI_send_number(char* name, int num)
{
    // printf("t0.txt=\"%d\"\xff\xff\xff", num);
  printf("%s=%d\xff\xff\xff", name, num);
}
void HMI_send_float(char* name, float num)
{
    // printf("t0.txt=\"%d\"\xff\xff\xff", num);
    printf("%s=%d\xff\xff\xff", name, (int)(num * 100));
}
void Screen_show(void)
{
  //u8 len;
  //int i = 0;
  
  HMI_send_number("n5.val", (int)(vpp_my*1000));
  HMI_send_float("x0.val",   mod_rate_my);
  HMI_send_number("n0.val", latency_my);
  HMI_send_number("n1.val", ampli_decay_my);
  HMI_send_number("n2.val", freq_my);
  HMI_send_number("n3.val", init_phase_my);
  if(mode_flag == 0)
  HMI_send_string("t0.txt","AM");
  else
  HMI_send_string("t0.txt","CW");
  
  temp_index = 0;
  temp_int = 0;
  if (USART_RX_STA & 0x8000) {
  //len = USART_RX_STA & 0x3fff; // 得到此次接收到的数据长度
  USART_RX_STA = 0;

    if (USART_RX_BUF[0] == '1') // 0x31
    {
      if(vpp_my >= 0.1 && vpp_my < 1)
        vpp_my += 0.1;
      else
        vpp_my = 0.1;
    }
    else if (USART_RX_BUF[0] == '2') // 0x32
    {
      if(mod_rate_my >= 0.3 && mod_rate_my < 0.9)
        mod_rate_my += 0.1;
      else
        mod_rate_my = 0.3;
    }
    else if (USART_RX_BUF[0] == '3') // 0x33
    {
      if(latency_my >= 50 && latency_my < 200)
        latency_my += 30;
      else
        latency_my = 50;
    }
    else if (USART_RX_BUF[0] == '4') // 0x34
    {
      if(ampli_decay_my >= 0 && ampli_decay_my < 20)
        ampli_decay_my += 2;
      else
        ampli_decay_my = 0;
    }
    else if (USART_RX_BUF[0] == '5') // 0x35
    {
      if(freq_my >= 30 && freq_my < 40)
        freq_my += 1;
      else
        freq_my = 30;
    }
    else if (USART_RX_BUF[0] == '6') // 0x36
    {
      if(init_phase_my >= 0 && init_phase_my < 180)
        init_phase_my += 30;
      else
        init_phase_my = 0;
    }
	else if (USART_RX_BUF[0] == '7') // 0x37
    {
      mode_flag = ~mode_flag;
    }
  }      
}

void Wave_Init()
{
	AD9959_Init();								//初始化控制AD9959需要用到的IO口,及寄存器
	AD9959_Set_Fre(CH0, 2000000);	//设置通道0频率
	AD9959_Set_Fre(CH1, 30000000);	//设置通道1频率
	AD9959_Set_Fre(CH2, 30000000);	//设置通道2频率
	AD9959_Set_Fre(CH3, 2000000);	//设置通道3频率
		
	AD9959_Set_Amp(CH0, 400); 		//设置通道0幅度
	AD9959_Set_Amp(CH1, 1023); 		//设置通道1幅度
	AD9959_Set_Amp(CH2, 1023); 		//设置通道2幅度
	AD9959_Set_Amp(CH3, 300); 		//设置通道3幅度

	AD9959_Set_Phase(CH0, 0);			//设置通道0相位控制值0(0度)，范围0~16383
	AD9959_Set_Phase(CH1, 0);	//设置通道1相位控制值
	AD9959_Set_Phase(CH2, 0);	//设置通道2相位控制值
	AD9959_Set_Phase(CH3, 0);	//设置通道3相位控制值
	IO_Update();	//AD9959更新数据,调用此函数后，上述操作生效！！！！
	
	CH1_set(30 * 1000000);
	CH2_set(30 * 1000000, 50, 0);
	PE4302_Set_db(0);
	Modulation_Index_set1(30, 1600);
	Modulation_Index_set2(30, 1600);
	Amplitude_set(100);
}

const char* get_changed_variable(void)
{
    // 存储上一次各变量的值（静态变量，函数内保持）
    static int     last_freq = 30;
    static float   last_vpp = 0.1f;
    static float   last_mod = 0.3f;
    static int     last_lat = 50;
    static int     last_amp = 0;
    static int     last_phase = 0;
    static uint8_t initialized = 0;
	static int     last_mode = 0;

    // 首次调用：初始化上次值，并返回 NULL（表示无变化）
    if (!initialized) {
        last_freq   = freq_my;
        last_vpp    = vpp_my;
        last_mod    = mod_rate_my;
        last_lat    = latency_my;
        last_amp    = ampli_decay_my;
        last_phase  = init_phase_my;
		last_mode   = mode_flag;
        initialized = 1;
        return NULL;
    }

    // 依次比较各个变量（按顺序，发现变化立即更新并返回）
	if (mode_flag != last_mode) {
		last_mode = mode_flag;
		return "mode_flag";
	}
    if (freq_my != last_freq) {
        last_freq = freq_my;
        return "freq_my";
    }
    if (fabsf(vpp_my - last_vpp) > 0.001f) {   // 浮点数比较，阈值0.001
        last_vpp = vpp_my;
        return "vpp_my";
    }
    if (fabsf(mod_rate_my - last_mod) > 0.001f) {
        last_mod = mod_rate_my;
        return "mod_rate_my";
    }
    if (latency_my != last_lat) {
        last_lat = latency_my;
        return "latency_my";
    }
    if (ampli_decay_my != last_amp) {
        last_amp = ampli_decay_my;
        return "ampli_decay_my";
    }
    if (init_phase_my != last_phase) {
        last_phase = init_phase_my;
        return "init_phase_my";
    }

    // 无变化
    return NULL;
}


int main(void)
{
	MY_NVIC_PriorityGroup_Config(NVIC_PriorityGroup_2);	//设置中断分组
	delay_init(72);	//初始化延时函数
	delay_ms(500);//延时一会儿，等待上电稳定,确保AD9959比控制板先上电。
	
	//初始化
    PE4302_GPIO_Init();
    HMC470_2_GPIO_Init();
    HMC470_3_GPIO_Init();	
	DAC_Voltage_Init();
	uart2_init(115200);

	Wave_Init();
	
	while (1)
    {
        Screen_show();   // 处理串口指令，可能修改全局变量

        // 检测是否有变量变化
        changed = get_changed_variable();
        if (changed != NULL) 
		{ 
            if (strcmp(changed, "freq_my") == 0) 
			{
                CH2_set(freq_my * 1000000, latency_my, init_phase_my);
				CH1_set(freq_my * 1000000);
            } 
			else if (strcmp(changed, "vpp_my") == 0) 
			{
                Amplitude_set((uint16_t)(vpp_my * 1000));
            } 
			else if (strcmp(changed, "mod_rate_my") == 0) 
			{
				Modulation_Index_set1((uint16_t)(mod_rate_my * 100), 1600);
                Modulation_Index_set2((uint16_t)(mod_rate_my * 100), 1600);
            } 
			else if (strcmp(changed, "latency_my") == 0) 
			{
                CH2_set(freq_my * 1000000, latency_my, init_phase_my);
            } 
			else if (strcmp(changed, "ampli_decay_my") == 0) 
			{
                PE4302_Set_db((float)ampli_decay_my);
            } 
			else if (strcmp(changed, "init_phase_my") == 0) 
			{
                CH2_set(freq_my * 1000000, latency_my, init_phase_my);
            }
        }
    }
}

//int main(void)
//{
//    AD9959_Init();

//    AD9959_Set_Fre(CH0, 2000000);
//    AD9959_Set_Fre(CH1, 2000000);
//    AD9959_Set_Fre(CH2, 30000000);
//    AD9959_Set_Fre(CH3, 2000000);

//    AD9959_Set_Amp(CH0, 1023);
//    AD9959_Set_Amp(CH1, 0);
//    AD9959_Set_Amp(CH2, 1023);
//    AD9959_Set_Amp(CH3, 0);

//    AD9959_Set_Phase(CH0, 0);
//    AD9959_Set_Phase(CH1, 0);
//    AD9959_Set_Phase(CH2, 0);
//    AD9959_Set_Phase(CH3, 0);

//    IO_Update();

//    while (1)
//    {
//    }
//}



///*
// * HMC470 standalone hardware test
// * Device: 2 selects HMC470_2; 3 selects HMC470_3.
// * Attenuation range: 0 to 31 dB, in 1 dB steps.
// */
//#define HMC470_TEST_DEVICE          2
//#define HMC470_TEST_ATTENUATION_DB  10

//int main(void)
//{
//    MY_NVIC_PriorityGroup_Config(NVIC_PriorityGroup_2);
//    delay_init(72);
//    delay_ms(500);

//    /* AD9959 CH1: 30 MHz, amplitude word 1023 (nominally about 480 mV). */
//    AD9959_Init();
//    AD9959_Set_Fre(CH2, 30000000u);
//    AD9959_Set_Phase(CH2, 0u);
//    AD9959_Set_Amp(CH0, 0u);
//    AD9959_Set_Amp(CH2, 1023u);
//    AD9959_Set_Amp(CH1, 0u);
//    AD9959_Set_Amp(CH3, 0u);
//    IO_Update();

//#if HMC470_TEST_DEVICE == 2
//    HMC470_3_GPIO_Init();
//    HMC470_3_Set(HMC470_TEST_ATTENUATION_DB);
//#elif HMC470_TEST_DEVICE == 3
//    HMC470_3_GPIO_Init();
//    HMC470_3_Set(HMC470_TEST_ATTENUATION_DB);
//#else
//#error "HMC470_TEST_DEVICE must be 2 or 3"
//#endif

//    while (1)
//    {
//        /* Fixed AD9959 output and fixed HMC470 attenuation for measurement. */
//    }
//}
