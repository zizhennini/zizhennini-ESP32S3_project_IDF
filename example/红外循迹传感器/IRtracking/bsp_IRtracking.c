#include "bsp_IRtracking.h"
#include "stdio.h"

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
 * 函 数 名 称：IRtracking_GPIO_Init
 * 函 数 说 明：红外循迹模块引脚初始化
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：
******************************************************************/
void IRtracking_GPIO_Init(void)
{
    gpio_config_t DO_config = {
            .pin_bit_mask = (1ULL<<DO_GPIO_PIN),          //配置引脚
            .mode =GPIO_MODE_INPUT,                  //输出模式
            .pull_up_en = GPIO_PULLUP_ENABLE,        //不使能上拉
            .pull_down_en = GPIO_PULLDOWN_DISABLE,    //不使能下拉
            .intr_type = GPIO_INTR_DISABLE            //不使能引脚中断
    };
    gpio_config(&DO_config);


    adc1_config_width(width);// 12位分辨率
    
    //ADC_ATTEN_DB_0:表示参考电压为1.1V
    //ADC_ATTEN_DB_2_5:表示参考电压为1.5V
    //ADC_ATTEN_DB_6:表示参考电压为2.2V
    //ADC_ATTEN_DB_11:表示参考电压为3.3V
    adc1_config_channel_atten( channel,atten);// 设置通道0和3.3V参考电压

    // 分配内存
    adc_chars = calloc(1, sizeof(esp_adc_cal_characteristics_t));
    // 对 ADC 特性进行初始化，使其能够正确地计算转换结果和补偿因素
    esp_adc_cal_characterize(unit, atten, width, DEFAULT_VREF, adc_chars);
}                           

/******************************************************************
 * 函 数 名 称：Get_ADC_Value
 * 函 数 说 明：对ADC值进行平均值计算后输出
 * 函 数 形 参：num采集次数
 * 函 数 返 回：对应扫描的ADC值
 * 作       者：LC
 * 备       注：无
******************************************************************/
unsigned int Get_ADC_Value(unsigned int num)
{
    unsigned int Data=0;
    int i = 0;
    for( i = 0; i < num; i++ )
    {
        Data += adc1_get_raw(channel);
        delay_ms(1);
    }
    Data = Data/num;

    return Data;
}
/******************************************************************
 * 函 数 名 称：Get_DO_Num
 * 函 数 说 明：读取传感器识别状态
 * 函 数 形 参：无
 * 函 数 返 回：1=识别为黑色   0=识别的不是黑色
 * 作       者：LC
 * 备       注：可以通过模块上的可调电阻调整识别黑色的阈值
******************************************************************/
unsigned char Get_DO_Num(void)
{
    if( IR_DO == 1 )//灯灭识别为黑色
    {
        return 1;
    }
    else//灯亮识别的不是黑色
    {
        return 0;
    }
}

