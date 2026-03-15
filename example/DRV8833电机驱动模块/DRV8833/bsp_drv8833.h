#ifndef _BSP_TB6612_H
#define _BSP_TB6612_H


#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include "driver/i2c.h"
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "freertos/queue.h"
#include <inttypes.h>
#include "sdkconfig.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "rom/ets_sys.h"
#include "esp_system.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "driver/spi_common.h"
#include "hal/gpio_types.h"
#include "driver/ledc.h"
#include "string.h"



#define GPIO_AIN1                1
#define GPIO_AIN2                2


#define PWMA_TIMER               LEDC_TIMER_0           //定时器0
#define PWMA1_CHANNEL            LEDC_CHANNEL_0         // 使用LEDC的通道0
#define PWMA2_CHANNEL            LEDC_CHANNEL_1         // 使用LEDC的通道0
#define PWM_MODE                 LEDC_LOW_SPEED_MODE    //低速模式
#define LEDC_DUTY_RES            LEDC_TIMER_13_BIT      // LEDC分辨率设置为13位
#define LEDC_DUTY                (4095)                 // 设置占空比为50%。 ((2的13次方) - 1) * 50% = 4095
#define LEDC_FREQUENCY           (5000)                 // 频率单位是Hz。设置频率为5000 Hz

#define AIN1_OUT(X)  gpio_set_level(GPIO_AIN1, X?1:0)
#define AIN2_OUT(X)  gpio_set_level(GPIO_AIN2, X?1:0)

void DRV8833_Init(void);
void AO_Control(uint8_t dir, uint32_t speed);

#endif  /* _BSP_TB6612_H */
