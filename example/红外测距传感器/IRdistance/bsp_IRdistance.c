/********************************************************************************
  * 文 件 名: bsp_IRdistance.c
  * 版 本 号: 初版
  * 修改作者: LC
  * 修改日期: 2023年04月06日
  * 功能介绍:          
  ******************************************************************************
  * 注意事项: 
*********************************************************************************/
#include "bsp_IRdistance.h"
#include "stdio.h"
#include "math.h"

esp_adc_cal_characteristics_t *adc_chars;

void delay_ms(unsigned int ms)
{
    vTaskDelay(ms / portTICK_PERIOD_MS);
}
void delay_us(unsigned int us)
{
    ets_delay_us(us);
}
/******************************************************************
 * 函 数 名 称：ADC_DMA_Init
 * 函 数 说 明：初始化ADC+DMA功能
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：无
******************************************************************/
void ADC_IRdistance_Init(void)
{
   
    adc1_config_width(width);// 12位分辨率
    
    //ADC_ATTEN_DB_0:表示参考电压为1.1V
    //ADC_ATTEN_DB_2_5:表示参考电压为1.5V
    //ADC_ATTEN_DB_6:表示参考电压为2.2V
    //ADC_ATTEN_DB_11:表示参考电压为3.3V
    //adc1_config_channel_atten( channel,atten);// 设置通道0和3.3V参考电压

    // 分配内存
    adc_chars = calloc(1, sizeof(esp_adc_cal_characteristics_t));
    // 对 ADC 特性进行初始化，使其能够正确地计算转换结果和补偿因素
    esp_adc_cal_characterize(unit, atten, width, DEFAULT_VREF, adc_chars);
}
 

/******************************************************************
 * 函 数 名 称：Get_Adc_Dma_Value
 * 函 数 说 明：对DMA保存的数据进行平均值计算后输出电压值
 * 函 数 形 参：CHx 第几个扫描的数据
 * 函 数 返 回：对应扫描的电压值
 * 作       者：LC
 * 备       注：返回值最低0  最高4095
******************************************************************/
float Get_Adc_Value(char CHx)
{   
    unsigned char i = 0;
    unsigned int AdcValue = 0;
    double ret = 0;
    /* 因为采集 SAMPLES 次，故循环 SAMPLES 次 */
    for(i=0; i< SAMPLES; i++)
    {
    /*    累加    */
        AdcValue += adc1_get_raw(channel);
    }
    /* 求平均值 */
    ret = (double)AdcValue / SAMPLES;
    //手动减去电压误差 0.64
    ret = (((double)ret / 4095) * 3.3);
    return ret;
}

/******************************************************************
 * 函 数 名 称：Get_illume_Percentage_value
 * 函 数 说 明：计算红外测距的测量距离 
 * 函 数 形 参：无
 * 函 数 返 回：返回测量距离
 * 作       者：LC
 * 备       注：无
******************************************************************/
double Get_IRdistance_Distance(void)
{
    double adc_new = 0;
    double Distance = 0;
    adc_new = Get_Adc_Value(channel);
    
//    根据官方代码库链接：https://github.com/zoubworldArduino/ZSharpIR
//    得到距离换算公式：
//    【GP2Y0A02YK0F：Using MS Excel, we can calculate function (For distance > 15cm) :
//    Distance = 60.374 X POW(Volt , -1.16)】
    Distance = 60.374 * pow(adc_new,-1.16) -4.8;

    return Distance;
}
