#include "bsp_as608.h"
#include "stdio.h"
#include "string.h"

volatile unsigned char FPM10A_RECEICE_BUFFER[32];
unsigned int finger_id = 0;

const unsigned char FPM10A_Get_Device[10] ={0x01,0x00,0x07,0x13,0x00,0x00,0x00,0x00,0x00,0x1b};//口令验证
const unsigned char FPM10A_Pack_Head[6] = {0xEF,0x01,0xFF,0xFF,0xFF,0xFF};  //协议包头
const unsigned char FPM10A_Get_Img[6] = {0x01,0x00,0x03,0x01,0x00,0x05};    //获得指纹图像
const unsigned char FPM10A_Get_Templete_Count[6] ={0x01,0x00,0x03,0x1D,0x00,0x21 }; //获得模版总数
const unsigned char FPM10A_Search[11]={0x01,0x00,0x08,0x04,0x01,0x00,0x00,0x03,0xE7,0x00,0xF8}; //搜索指纹搜索范围0 - 999,使用BUFFER1中的特征码搜索
const unsigned char FPM10A_Search_0_9[11]={0x01,0x00,0x08,0x04,0x01,0x00,0x00,0x00,0x13,0x00,0x21}; //搜索0-9号指纹
const unsigned char FPM10A_Img_To_Buffer1[7]={0x01,0x00,0x04,0x02,0x01,0x00,0x08}; //将图像放入到BUFFER1
const unsigned char FPM10A_Img_To_Buffer2[7]={0x01,0x00,0x04,0x02,0x02,0x00,0x09}; //将图像放入到BUFFER2
const unsigned char FPM10A_Reg_Model[6]={0x01,0x00,0x03,0x05,0x00,0x09}; //将BUFFER1跟BUFFER2合成特征模版
const unsigned char FPM10A_Delete_All_Model[6]={0x01,0x00,0x03,0x0d,0x00,0x11};//删除指纹模块里所有的模版
volatile unsigned char  FPM10A_Save_Finger[9]={0x01,0x00,0x06,0x06,0x01,0x00,0x0B,0x00,0x19};//将BUFFER1中的特征码存放到指定的位置


uint8_t          u2_recv_buff[USART_RECEIVE_LENGTH];   // 接收缓冲区
uint16_t         u2_recv_length = 0;                   // 接收数据长度
uint8_t          u2_recv_flag = 0;                     // 接收数据完成标志位

uint8_t g_recv_buff[USART_RECEIVE_LENGTH];


void delay_ms(unsigned int ms)
{
    vTaskDelay(ms / portTICK_PERIOD_MS);
}
void delay_us(unsigned int us)
{
    ets_delay_us(us);
}
/******************************************************************
 * 函 数 名 称：as608_gpio_config
 * 函 数 说 明：初始化as608引脚
 * 函 数 形 参：设置波特率 as608的默认波特率是57600
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：as608的默认波特率是57600      
******************************************************************/
void as608_gpio_config(uint32_t band_rate)
{

    //定义 串口配置结构体，必须赋初值，否则无法实现
    uart_config_t uart_config={0};

    uart_config.baud_rate = band_rate;                  //配置波特率
    uart_config.data_bits = UART_DATA_8_BITS;           //配置数据位为8位
    uart_config.parity = UART_PARITY_DISABLE;           //配置校验位为不需要校验
    uart_config.stop_bits = UART_STOP_BITS_1;           //配置停止位为 一位
    uart_config.flow_ctrl = UART_HW_FLOWCTRL_DISABLE;   //禁用硬件流控制

    //将以上参数加载到串口1的寄存器
    uart_param_config(AS608_UART, &uart_config);
    uart_param_config(CH340_UART, &uart_config);

    //绑定引脚  TX=tx_pin RX=rx_pin RTS=不使用 CTS=不使用
    uart_set_pin(AS608_UART, AS608_TX_PIN, AS608_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    //绑定引脚  TX=tx_pin RX=rx_pin RTS=不使用 CTS=不使用
    uart_set_pin(CH340_UART, CH340_TX, CH340_RX, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);

    //安装 串口 驱动程序
    uart_driver_install(AS608_UART, USART_RECEIVE_LENGTH, USART_RECEIVE_LENGTH, 0, NULL, 0);   
    //安装 串口 驱动程序
    uart_driver_install(CH340_UART, USART_RECEIVE_LENGTH, USART_RECEIVE_LENGTH, 0, NULL, 0);   

    
     
}

/************************************************
函数名称 ： uart_send_byte
功    能 ： 串口发送一个字节
参    数 ： ucch：要发送的字节
返 回 值 ： 
作    者 ： LC
*************************************************/
void uart_send_byte(uint8_t ucch)
{
    uart_write_bytes(AS608_UART,&ucch,sizeof(ucch));
}

/**
 * @函数说明        串口2接收任务
 * @传入参数        无
 * @函数返回        无
 * @函数说明        请通过xTaskCreate创建该任务
 */
void uart2_rx_task(void)
{
    while(1)
    {
        //接收串口数据收到的数据长度
        u2_recv_length = uart_read_bytes(AS608_UART, u2_recv_buff, USART_RECEIVE_LENGTH, 10 / portTICK_PERIOD_MS);
        if( u2_recv_length > 0 )//数据长度大于0，说明接收到数据
        {
            u2_recv_buff[u2_recv_length] = 0;//将串口数据的最后一个设置为0，形成字符串
            u2_recv_flag = 1;

            // //输出接收数据的长度
            // sprintf((const char*)temp,"uart2 string length : %d\r\n", rx_bytes);
            // uart_write_bytes(AS608_UART, (const char*)temp, strlen((const char*)temp));
            //通过串口2输出接受到的数据
            // uart_write_bytes(AS608_UART, (const char*)"uart2 received : ", strlen("uart2 received : "));
            // uart_write_bytes(AS608_UART, (const char*)rx_data, strlen((const char*)rx_data));
            // //UART环缓冲区刷新。丢弃UART RX缓冲区中的所有数据，准备下次接收
            // uart_flush(AS608_UART);
        }
        delay_ms(50);
    }
}


/**
 * @函数说明        串口1接收任务
 * @传入参数        无
 * @函数返回        无
 * @函数说明        请通过xTaskCreate创建该任务
 */
void uart1_rx_task(void)
{
    while(1)
    {
        //接收串口数据收到的数据长度
        int u1_recv_length = uart_read_bytes(CH340_UART, g_recv_buff, USART_RECEIVE_LENGTH, 10 / portTICK_PERIOD_MS);
        if( u1_recv_length > 0 )//数据长度大于0，说明接收到数据
        {
            g_recv_buff[u1_recv_length] = 0;//将串口数据的最后一个设置为0，形成字符串

        }
        delay_ms(100);
    }
}

/************************************************
函数名称 ： uart_receive_clear
功    能 ： 清除串口接收的全部数据
参    数 ： 无
返 回 值 ： 无
作    者 ： LC
*************************************************/
void  uart_receive_clear(void)
{
    unsigned int i = 0;
    for( i = 0; i < USART_RECEIVE_LENGTH; i++ )
    {
        u2_recv_buff[ i ] = 0;
    }
    uart_flush(AS608_UART);
    u2_recv_length = 0;
}

/******************************************************************
 * 函 数 名 称：get_as608_touch
 * 函 数 说 明：获取是否有手指触摸识别区
 * 函 数 形 参：无
 * 函 数 返 回：0没有触摸    1有触摸
 * 作       者：LC
 * 备       注：无
******************************************************************/
char get_as608_touch(void)
{
    if( TOUCH_IN == 1 )//触摸为1
    {
//        printf("1\r\n");   
        return 1;        
    }   
    return 0;
}

/******************************************************************
 * 函 数 名 称：FPM10A_Cmd_Send_Pack_Head
 * 函 数 说 明：发送包头
 * 函 数 形 参：无
 * 函 数 返 回：wu
 * 作       者：LC
 * 备       注：无
******************************************************************/
void FPM10A_Cmd_Send_Pack_Head(void)
{
    int i;        
    for(i=0;i<6;i++) //包头
    {
        uart_send_byte(FPM10A_Pack_Head[i]);   
    }                
}
/******************************************************************
 * 函 数 名 称：FPM10A_Cmd_Check
 * 函 数 说 明：发送指令
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：无
******************************************************************/
void FPM10A_Cmd_Check(void)
{
    int i=0;
    FPM10A_Cmd_Send_Pack_Head(); //发送通信协议包头
    for(i=0;i<10;i++)
    {                
        uart_send_byte(FPM10A_Get_Device[i]);
    }
}
/******************************************************************
 * 函 数 名 称：FPM10A_Receive_Data
 * 函 数 说 明：接收反馈数据缓冲
 * 函 数 形 参：ucLength 接收长度
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：无
******************************************************************/
void FPM10A_Receive_Data(unsigned char ucLength)
{
    unsigned char i = 0;
    unsigned int timeout = 10;//超时时间,单位Ms
    //等待数据接收完毕
    while(u2_recv_flag==0 && timeout > 0 )
    {
        delay_ms(100);
        timeout--; 
    }

    if( u2_recv_flag == 1 )
    {
        u2_recv_flag = 0;
    for (i=0;i<ucLength;i++)
    {
        FPM10A_RECEICE_BUFFER[i] = u2_recv_buff[i];
    }
        uart_receive_clear();
    }
    else
    {
    //Error, no data received
    }

}
/******************************************************************
 * 函 数 名 称：FPM10A_Cmd_Get_Img
 * 函 数 说 明：获得指纹图像命令
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：无
******************************************************************/
void FPM10A_Cmd_Get_Img(void)
{
    unsigned char i;
    FPM10A_Cmd_Send_Pack_Head(); //发送通信协议包头
    for(i=0;i<6;i++) //发送命令 0x1d
    {
        uart_send_byte(FPM10A_Get_Img[i]);
    }
}
/******************************************************************
 * 函 数 名 称：FINGERPRINT_Cmd_Img_To_Buffer1
 * 函 数 说 明：将图像转换成特征码存放在Buffer1中
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：无
******************************************************************/
void FINGERPRINT_Cmd_Img_To_Buffer1(void)
{
    unsigned char i;
    FPM10A_Cmd_Send_Pack_Head(); //发送通信协议包头      
    for(i=0;i<7;i++)   //发送命令 将图像转换成 特征码 存放在 CHAR_buffer1
    {
        uart_send_byte(FPM10A_Img_To_Buffer1[i]);
    }
}
/******************************************************************
 * 函 数 名 称：FINGERPRINT_Cmd_Img_To_Buffer2
 * 函 数 说 明：将图像转换成特征码存放在Buffer2中
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：无
******************************************************************/
void FINGERPRINT_Cmd_Img_To_Buffer2(void)
{
     unsigned char i;
     for(i=0;i<6;i++)    //发送包头
    {
        uart_send_byte(FPM10A_Pack_Head[i]);   
    }
    for(i=0;i<7;i++)   //发送命令 将图像转换成 特征码 存放在 CHAR_buffer1
    { 
        uart_send_byte(FPM10A_Img_To_Buffer2[i]);
    }
}
/******************************************************************
 * 函 数 名 称：FPM10A_Cmd_Search_Finger
 * 函 数 说 明：搜索全部用户999枚
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：无
******************************************************************/
void FPM10A_Cmd_Search_Finger(void)
{
    unsigned char i;                       
    FPM10A_Cmd_Send_Pack_Head(); //发送通信协议包头
    for(i=0;i<11;i++)
    {
        uart_send_byte(FPM10A_Search[i]);   
    }
}
/******************************************************************
 * 函 数 名 称：FPM10A_Cmd_Reg_Model
 * 函 数 说 明：将BUFFER1跟BUFFER2合成特征模版
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：无
******************************************************************/
void FPM10A_Cmd_Reg_Model(void)
{
    unsigned char i;           
    FPM10A_Cmd_Send_Pack_Head(); //发送通信协议包头
    for(i=0;i<6;i++)
    {
        uart_send_byte(FPM10A_Reg_Model[i]);   
    }
}
/******************************************************************
 * 函 数 名 称：FINGERPRINT_Cmd_Delete_All_Model
 * 函 数 说 明：删除指纹模块里的所有指纹模版
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：无
******************************************************************/
void FINGERPRINT_Cmd_Delete_All_Model(void)
{
     unsigned char i;    
    for(i=0;i<6;i++) //包头
    {
      uart_send_byte(FPM10A_Pack_Head[i]);
    }
    for(i=0;i<6;i++) //命令合并指纹模版
    {
        uart_send_byte(FPM10A_Delete_All_Model[i]);   
    }        
}
/******************************************************************
 * 函 数 名 称：FPM10A_Cmd_Save_Finger
 * 函 数 说 明：保存指纹
 * 函 数 形 参：保存指纹的位置（ID号）
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：无
******************************************************************/
void FPM10A_Cmd_Save_Finger( unsigned int storeID )
{
    unsigned long temp = 0;
    unsigned char i;
    FPM10A_Save_Finger[5] =(storeID&0xFF00)>>8;
    FPM10A_Save_Finger[6] = (storeID&0x00FF);
    for(i=0;i<7;i++)   //计算校验和
    {
        temp = temp + FPM10A_Save_Finger[i]; 
    }
    FPM10A_Save_Finger[7]=(temp & 0x00FF00) >> 8; //存放校验数据
    FPM10A_Save_Finger[8]= temp & 0x0000FF;                   
    FPM10A_Cmd_Send_Pack_Head(); //发送通信协议包头        
    for(i=0;i<9;i++)  
    {
        //发送命令 将图像转换成 特征码 存放在 CHAR_buffer1
        uart_send_byte(FPM10A_Save_Finger[i]);      
    }
}
/******************************************************************
 * 函 数 名 称：key_scanf
 * 函 数 说 明：按键功能  确定-取消
 * 函 数 形 参：
 * 函 数 返 回：0=未动作  1=确定  2=取消 
 * 作       者：LC
 * 备       注：当前是使用串口来模拟按键，如果你有按键请自行修改
 *              修改要求：按下确定键时返回1；按下取消键时，返回2。
******************************************************************/
void usart_receive_clear(void)
{
    unsigned int i = 0;
    for( i = 0; i < USART_RECEIVE_LENGTH; i++ )
    {
        g_recv_buff[ i ] = 0;
    }
    uart_flush(CH340_UART);
}

char key_scanf(void)
{
    /***************    你的代码    ***************/
    if(strstr( (const char*)g_recv_buff, "Yes") != NULL )
    {
        usart_receive_clear();
        return 1;//返回 确定键被按下
    }
    if(strstr( (const char*)g_recv_buff, "No") != NULL )
    { 
        usart_receive_clear();
        return 2;//返回 取消键被按下
    }        
     /***************    你的代码    ***************/
    
    return 0;
}


/******************************************************************
 * 函 数 名 称：FPM10A_Add_Fingerprint
 * 函 数 说 明：添加指纹
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：无
******************************************************************/
void FPM10A_Add_Fingerprint(void)
{
        unsigned char id_show[]={0,0,0};
    unsigned char key_num= key_scanf();
        finger_id=0;  

    printf("Do you want to add fingerprints? [Yes/No]\r\n");
        while( key_num != 2 )//按返回键直接回到主菜单
        {
        key_num= key_scanf();
        //按切换键指纹iD值加1
//        if(KEY_DOWN == 0)
//        {
//                while(KEY_DOWN==0);
//                if(finger_id == 1000)
//                {
//                        finger_id = 0;
//                }
//                else
//                finger_id = finger_id + 1;
//        }
//    printf("当前刷新的ID ：  %d   \r\n", finger_id);

         //按确认键开始录入指纹信息                                          
         if( key_num == 1 )
         {        
          printf("start add\r\n");

           while( key_num != 2 )//按下返回键退出录入返回fingerID调整状态 
                   {
                        key_num= key_scanf();
                        FPM10A_Cmd_Get_Img(); //获得指纹图像
                        FPM10A_Receive_Data(12);
                        //判断接收到的确认码,等于0指纹获取成功
                        if(FPM10A_RECEICE_BUFFER[9]==0)
                        {
                        delay_ms(100);
                        FINGERPRINT_Cmd_Img_To_Buffer1();
                        FPM10A_Receive_Data(12);
                        printf("成功进入\r\n");
                        delay_ms(1000);
                        while( key_num != 2 )
                        {
                        key_num= key_scanf();
                        FPM10A_Cmd_Get_Img(); //获得指纹图像
                        FPM10A_Receive_Data(12);
                        //判断接收到的确认码,等于0指纹获取成功
                        if(FPM10A_RECEICE_BUFFER[9]==0)
                        {
                            delay_ms(200);
                            printf("ID = %d\r\n",finger_id); 
                            FINGERPRINT_Cmd_Img_To_Buffer2();
                            FPM10A_Receive_Data(12);
                            FPM10A_Cmd_Reg_Model();//转换成特征码
                            FPM10A_Receive_Data(12); 
                            //保存指纹
                            FPM10A_Cmd_Save_Finger(finger_id);                                         
                            FPM10A_Receive_Data(12);
                            delay_ms(1000);
                            finger_id=finger_id+1;
                            break;
                        }
                    }
                                   
                                break;
                }
            }
        }
        delay_ms(100);
    }
}
/******************************************************************
 * 函 数 名 称：FPM10A_Find_Fingerprint
 * 函 数 说 明：搜索指纹
 * 函 数 形 参：无
 * 函 数 返 回：指纹ID号
 * 作       者：LC
 * 备       注：255：未查到  其他：查找到了
******************************************************************/
unsigned int FPM10A_Find_Fingerprint(void)
{          
        unsigned int find_fingerid = 255;
      
//    printf("Please put your finger in\r\n");
    
    if( get_as608_touch() == 1 )//有手指触摸识别区
    {
        FPM10A_Cmd_Get_Img(); //获得指纹图像
        FPM10A_Receive_Data(12);                
        //判断接收到的确认码,等于0指纹获取成功
        if(FPM10A_RECEICE_BUFFER[9]==0)
        {                        
            delay_ms(100);
            FINGERPRINT_Cmd_Img_To_Buffer1();
            FPM10A_Receive_Data(12);                
            FPM10A_Cmd_Search_Finger();
            FPM10A_Receive_Data(16);                        
            if(FPM10A_RECEICE_BUFFER[9] == 0) //搜索成功 
            {
                //拼接指纹ID数
                find_fingerid = FPM10A_RECEICE_BUFFER[10]*256 + FPM10A_RECEICE_BUFFER[11];
                printf("ID = %d\r\n",find_fingerid);        
                delay_ms(500);                                
            }
            else //没有找到
            {
                printf("not found\r\n");
            }
        }
    }
    return find_fingerid;
}
/******************************************************************
 * 函 数 名 称：FPM10A_Delete_All_Fingerprint
 * 函 数 说 明：删除所有存贮的指纹库
 * 函 数 形 参：无
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：无
******************************************************************/
void FPM10A_Delete_All_Fingerprint(void)
{
    unsigned char key_num=0;
    printf("Whether to delete fingerprint ?  [Yes/No]\r\n");
    do
    {
        key_num = key_scanf();
        if(key_num == 1 )//点击确定键
        {
            printf("deleting\r\n");
            delay_ms(300);
            FINGERPRINT_Cmd_Delete_All_Model();
            FPM10A_Receive_Data(12); 
            printf("Have all been cleared\r\n");    
            break;
        }
        delay_ms(100);

    }while( key_num != 2 );//没有点击取消键，则继续循环
}

/******************************************************************
 * 函 数 名 称：Device_Check
 * 函 数 说 明：模块检查
 * 函 数 形 参：无
 * 函 数 返 回：0未检测到模块或者模块异常  1检测到模块并且通信成功
 * 作       者：LC
 * 备       注：返回0时要注意接线是否正确、串口配置是否可用
******************************************************************/
char Device_Check(void)
{
    unsigned char i=0;
    FPM10A_RECEICE_BUFFER[9]=1;          //串口数组第九位可判断是否通信正常

    FPM10A_Cmd_Check();                  //单片机向指纹模块发送校对命令
    FPM10A_Receive_Data(12);             //将串口接收到的数据转存
    if(FPM10A_RECEICE_BUFFER[9] == 0)    //判断数据低第9位是否接收到0
    {
        return 1;
    }
    return 0;
}

