#ifndef _BSP_TOUCHKEY_H_
#define _BSP_TOUCHKEY_H_
 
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


#define PIN_IN1   1
#define PIN_IN2   2
#define PIN_IN3   3
#define PIN_IN4   4


#define KEY_IN1   gpio_get_level(PIN_IN1)
#define KEY_IN2   gpio_get_level(PIN_IN2)
#define KEY_IN3   gpio_get_level(PIN_IN3)
#define KEY_IN4   gpio_get_level(PIN_IN4)

void delay_us(unsigned int us);
void delay_ms(unsigned int ms);
void TTP224_GPIO_Init(void);//引脚初始化
char Key_IN1_Scanf(void);//触摸按键1的输入状态
char Key_IN2_Scanf(void);//触摸按键2的输入状态
char Key_IN3_Scanf(void);//触摸按键3的输入状态
char Key_IN4_Scanf(void);//触摸按键4的输入状态

#endif

