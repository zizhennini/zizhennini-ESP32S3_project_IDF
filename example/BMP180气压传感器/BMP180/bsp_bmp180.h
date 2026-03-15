/*
 * 立创开发板软硬件资料与相关扩展板软硬件资料官网全部开源
 * 开发板官网：www.lckfb.com
 * 技术支持常驻论坛，任何技术问题欢迎随时交流学习
 * 立创论坛：club.szlcsc.com
 * 关注bilibili账号：【立创开发板】，掌握我们的最新动态！
 * 不靠卖板赚钱，以培养中国工程师为己任
 * Change Logs:
 * Date           Author       Notes
 * 2024-01-04     LCKFB-lp    first version
 */

#ifndef _BSP_BMP180_H_
#define _BSP_BMP180_H_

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


//端口移植
#define BMP180_SCL_PIN         1
#define BMP180_SDA_PIN         2


//设置SDA输出模式
#define SDA_OUT()        gpio_set_direction(BMP180_SDA_PIN,GPIO_MODE_OUTPUT)
//设置SDA输入模式
#define SDA_IN()         gpio_set_direction(BMP180_SDA_PIN,GPIO_MODE_INPUT)
//获取SDA引脚的电平变化
#define SDA_GET()        gpio_get_level(BMP180_SDA_PIN)
//SDA与SCL输出
#define SDA(x)           gpio_set_level(BMP180_SDA_PIN, (x?1:0))
#define SCL(x)           gpio_set_level(BMP180_SCL_PIN, (x?1:0))

void delay_us(unsigned int us);
void delay_ms(unsigned int ms);
void BMP180_GPIO_Init(void);
float BMP180_Get_Temperature(void);
float BMP180_Get_Pressure(void);
void BMP180_Write_Cmd(uint8_t regaddr,uint8_t cmd);
void BMP180_Get_param(void);
float BMP180_Get_Altitude(float p);

#endif
