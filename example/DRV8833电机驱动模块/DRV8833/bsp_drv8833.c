/*
 * 立创开发板软硬件资料与相关扩展板软硬件资料官网全部开源
 * 开发板官网：www.lckfb.com
 * 技术支持常驻论坛，任何技术问题欢迎随时交流学习
 * 立创论坛：club.szlcsc.com
 * 关注bilibili账号：【立创开发板】，掌握我们的最新动态！
 * 不靠卖板赚钱，以培养中国工程师为己任
 * Change Logs:
 * Date           Author       Notes
 * 2024-01-15     LCKFB-lp    first version
 */
#include "bsp_drv8833.h"



/************************************************
函数名称 ： DRV8833_Init
功    能 ： DRV8833的配置 
参    数 ： 
返 回 值 ： 无
作    者 ：  
*************************************************/
void DRV8833_Init(void)
{

    // 准备并应用PWM定时器配置
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = PWM_MODE,           //低速模式
        .timer_num        = PWMA_TIMER,         //通道的定时器源    定时器0
        .duty_resolution  = LEDC_DUTY_RES,      //将占空比分辨率设置为13位
        .freq_hz          = LEDC_FREQUENCY,     // 设置输出频率为5 kHz
        .clk_cfg          = LEDC_AUTO_CLK       //设置LEDPWM的时钟来源 为自动
        //LEDC_AUTO_CLK = 启动定时器时，将根据给定的分辨率和占空率参数自动选择源时钟
    };
    ledc_timer_config(&ledc_timer);

    // 准备并应用LEDC1 PWM通道配置
    ledc_channel_config_t ledc1_channel = {
        .speed_mode     = PWM_MODE,             //低速模式
        .channel        = PWMA1_CHANNEL,        //通道0
        .timer_sel      = PWMA_TIMER,           //定时器源 定时器0
        .intr_type      = LEDC_INTR_DISABLE,    //关闭中断
        .gpio_num       = GPIO_AIN1,            //输出引脚  GPIO1
        .duty           = 0,                    // 设置占空比为0
        .hpoint         = 0
    };
    ledc_channel_config(&ledc1_channel);

    // 准备并应用LEDC2 PWM通道配置
    ledc_channel_config_t ledc2_channel = {
        .speed_mode     = PWM_MODE,             //低速模式
        .channel        = PWMA2_CHANNEL,        //通道1
        .timer_sel      = PWMA_TIMER,           //定时器源 定时器0
        .intr_type      = LEDC_INTR_DISABLE,    //关闭中断
        .gpio_num       = GPIO_AIN2,            //输出引脚  GPIO2
        .duty           = 0,                    // 设置占空比为0
        .hpoint         = 0
    };
    ledc_channel_config(&ledc2_channel);

}


/******************************************************************
 * 函 数 名 称：AO_Control
 * 函 数 说 明：A端口电机控制
 * 函 数 形 参：dir旋转方向 1正转0反转   speed旋转速度，范围（0 ~ per-1）
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：无
******************************************************************/
void AO_Control(uint8_t dir, uint32_t speed)
{
    if( dir == 1 )
    {
        // 设置AIN1占空比
        ledc_set_duty(PWM_MODE, PWMA1_CHANNEL, 0);
        ledc_update_duty(PWM_MODE, PWMA1_CHANNEL); 

        // 设置AIN2占空比
        ledc_set_duty(PWM_MODE, PWMA2_CHANNEL, speed);
        ledc_update_duty(PWM_MODE, PWMA2_CHANNEL); 
    }
    else
    {
        // 设置AIN1占空比
        ledc_set_duty(PWM_MODE, PWMA1_CHANNEL, speed);
        ledc_update_duty(PWM_MODE, PWMA1_CHANNEL); 

        // 设置AIN2占空比
        ledc_set_duty(PWM_MODE, PWMA2_CHANNEL, 0);
        ledc_update_duty(PWM_MODE, PWMA2_CHANNEL);  
    }   
 
}





