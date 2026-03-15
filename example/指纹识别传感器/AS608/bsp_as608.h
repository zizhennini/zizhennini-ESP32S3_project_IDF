#ifndef _BSP_AS608_H_
#define _BSP_AS608_H_
 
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
#include "nvs_flash.h"
#include "esp_adc_cal.h"
#include <string.h>

#define AS608_TX_PIN    2
#define AS608_RX_PIN    1
#define AS608_WAK_PIN   3
#define AS608_UART      UART_NUM_2

#define CH340_TX        10
#define CH340_RX        9
#define CH340_UART      UART_NUM_1  

#define TOUCH_IN    gpio_get_level(AS608_WAK_PIN)

/* 串口缓冲区的数据长度 */
#define USART_RECEIVE_LENGTH  1024

extern uint8_t  u2_recv_buff[USART_RECEIVE_LENGTH]; // 接收缓冲区
extern uint16_t u2_recv_length;                                                                                 // 接收数据长度
extern uint8_t  u2_recv_flag;                      // 接收完成标志位

extern uint8_t g_recv_buff[USART_RECEIVE_LENGTH];

void uart1_rx_task(void);
void uart2_rx_task(void);
void delay_us(unsigned int us);
void delay_ms(unsigned int ms);
void uart2_rx_task(void);
void as608_gpio_config(uint32_t band_rate);
char get_as608_touch(void);
void uart_receive_clear(void);
char Device_Check(void);
void FPM10A_Add_Fingerprint(void);//添加指纹
unsigned int FPM10A_Find_Fingerprint(void);//查找指纹
void FPM10A_Delete_All_Fingerprint(void);
#endif

