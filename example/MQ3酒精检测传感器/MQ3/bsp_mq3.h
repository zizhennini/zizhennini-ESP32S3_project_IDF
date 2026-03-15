/*
 * 立创开发板软硬件资料与相关扩展板软硬件资料官网全部开源
 * 开发板官网：www.lckfb.com
 * 技术支持常驻论坛，任何技术问题欢迎随时交流学习
 * 立创论坛：club.szlcsc.com
 * 关注bilibili账号：【立创开发板】，掌握我们的最新动态！
 * 不靠卖板赚钱，以培养中国工程师为己任
 * Change Logs:
 * Date           Author       Notes
 * 2024-01-05     LCKFB-lp    first version
 */
#ifndef _BSP_MQ3_H_
#define _BSP_MQ3_H_
 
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
 
 
#define MQ3_AO_PIN          1
#define MQ3_DO_PIN          2

#define DEFAULT_VREF    1100       //默认参考电压，单位mV

#define channel         ADC_CHANNEL_0               // ADC测量通道
#define width           ADC_WIDTH_BIT_12            // ADC分辨率
#define atten           ADC_ATTEN_DB_11             // ADC衰减
#define unit            ADC_UNIT_1                  // ADC1

 //采样次数
#define SAMPLES         30

 

void ADC_MQ3_Init(void);
unsigned int Get_Adc_MQ3_Value(char CHx);
unsigned int Get_MQ3_Percentage_value(void);
char Get_MQ3_DO_value(void);

void delay_us(unsigned int us);
void delay_ms(unsigned int ms);
void delay_1us(unsigned int us);
void delay_1ms(unsigned int ms);
#endif