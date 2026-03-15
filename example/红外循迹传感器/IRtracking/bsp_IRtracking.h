#ifndef _BSP_IRTRACKING_H_
#define _BSP_IRTRACKING_H_
 
#include <stdio.h>
#include <inttypes.h>
#include "sdkconfig.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_rom_sys.h"
#include "esp_timer.h"
#include "driver/uart.h"
#include "rom/ets_sys.h"
#include "esp_system.h"
#include "driver/gptimer.h"
#include "esp_log.h"
#include "freertos/queue.h"
#include "driver/spi_master.h"
#include "nvs_flash.h"
#include "esp_adc/adc_cali_scheme.h"
#include "esp_adc/adc_cali.h"
#include "driver/adc.h"
#include "esp_adc_cal.h"


#define DEFAULT_VREF    1100       //默认参考电压，单位mV

#define channel     ADC_CHANNEL_0               // ADC测量通道
#define width       ADC_WIDTH_BIT_12            // ADC分辨率
#define atten       ADC_ATTEN_DB_11             // ADC衰减
#define unit        ADC_UNIT_1                  // ADC1

#define AO_GPIO_PIN     1
#define DO_GPIO_PIN     2



#define IR_DO   gpio_get_level(DO_GPIO_PIN)

void delay_us(unsigned int us);
void delay_ms(unsigned int ms);
void IRtracking_GPIO_Init(void);//初始化
unsigned int Get_ADC_Value(unsigned int num);//读取AO值
unsigned char Get_DO_Num(void);//读取DO值
#endif

