#define  __PIN_DEF
#include "ABIS_User.h"

void PIN_Initialize(void){

    PMAEN = 0x0000;
    //将所有模拟引脚设置为数字引脚
    ANSELA = 0;
    ANSELB = 0;
    ANSELC = 0;
    ANSELD = 0;
    ANSELE = 0;
    ANSELG = 0;
    
    //关闭比较器模块
    CM1CON=0;
    CM2CON=0;
    CM3CON=0;
    SPI2STAT=0;     //关闭SPI2
    PMCON=0;        //关闭PMP
    U1CON   = 0;    //关闭usb 
    U1PWRC  = 0;
    I2C2CON = 0;    //关闭I2C2
    
    //LED  
    _TRISJ7  = 0;   //LED1引脚设置为输出
    _TRISG14 = 0;   //LED2引脚设置为输出 
    _TRISG12 = 0;   //LED3引脚设置为输出
    _TRISG13 = 0;   //LED4引脚设置为输出
    _TRISG15 = 0;   //LED5引脚设置为输出
    _TRISJ9  = 0;   //LED6引脚设置为输出    
    
    //DAC7512
    _TRISJ4 = 0;    //DACSYNC1
    _TRISJ5 = 0;    //DACCLK
    _TRISJ6 = 0;    //DACDI 
    DACSYNC1 = 1;   //锁定DA状态
    
    //AD功能引脚
    _TRISA7 = 1;    //AD7606_BUSY
    _TRISJ0 = 0;    //AD7606_RD
    _TRISJ1 = 0;    //AD7606_RESET
    _TRISJ3 = 0;    //AD7606_CONVST
//    _TRISA7 = 0;    //AD7606_OS0
    _TRISA6 = 0;    //AD7606_OS1 
    _TRISJ10 = 0;   //AD7606_OS2
//    _LATA7 = 0;     //上电默认输出：输出都为0                                                    
    _LATA6 = 1;     //上电默认输出：输出都为1                                                   
    _LATJ10 = 0;    //上电默认输出：输出都为0 
    TRISD = 0xffff; //AD7606数据引脚
    
    //MOT1扫描电机功能引脚
    _TRISG1 = 0;    //DIR1引脚设置为输出 
    _TRISG0 = 0;    //STEP1引脚设置为输出
    _TRISJ8 = 1;    //电机光电输入IN1
    //MOT2Y轴电机功能引脚
    _TRISG9 = 0;    //DIR2引脚设置为输出 
    _TRISG8 = 0;    //STEP2引脚设置为输出
    _TRISH2 = 1;    //电机光电输入IN2
    //MOT3预留电机功能引脚
    _TRISG7 = 0;    //DIR3引脚设置为输出 
    _TRISG6 = 0;    //STEP3引脚设置为输出
    _TRISB8 = 1;    //电机光电输入IN3   
    //STU灯
    _TRISK14 = 0;   //STU1引脚设置为输出
    _TRISK15 = 0;   //STU2引脚设置为输出
    //门禁检测
    _TRISH3 = 1;    //输入检测IN5
    //串口     
    _TRISF1 = 0;    //串口引脚设置为输出U1TX
    _TRISF0 = 1;    //串口引脚设置为输入U1RX
    _RP97R  = 0x01; //串口输出映射U1TX
    _U1RXR  = 0x60; //串口输入映射U1RX

    _TRISB0  = 1;   //AN为输入
    _TRISB1  = 1;    
    _TRISB2  = 1;
    _TRISB3  = 1;
    _TRISB4  = 1;
    _TRISB5  = 1;
    _TRISB6  = 1;
    _TRISB7  = 1;
    _TRISB8  = 1;   //IN3
    _TRISB9  = 1;   //IN4
    _TRISB10 = 1;
    _TRISB11 = 1;
    _TRISB12 = 1;
    _TRISB13 = 1;
    _TRISB14 = 1;
    _TRISB15 = 1;
    
    PMCONbits.PMPEN  = 0; //禁止 PMP 模块
    PMCONbits.PTBEEN = 0;
    PMCONbits.PTWREN = 0;
    PMCONbits.PTRDEN = 0;
    
    _TRISF2 = 0;     //PWM10H 设置为输出
    _TRISF3 = 0;     //PWM9L  设置为输出
    _TRISF5 = 0;     //PWM9H  设置为输出
    _TRISF8 = 0;     //PWM10L 设置为输出
    _LATF2 = 0;      //上电默认输出：输出都为0
    _LATF8 = 0;      //上电默认输出：输出都为0
    
    _TRISA14 = 0;    //电源指示灯OUT2 设置为输出
    _TRISA15 = 0;    //状态指示灯OUT1 设置为输出
   

    
    _TRISG7  = 1;     //输入引脚
    _TRISJ14 = 1;     //输入引脚
    /*EEPROM引脚方向定义*/
    _TRISK11 = 0;     //SCL
    _TRISK12 = 0;     //SDA
}
/*******************************************************************************
 * 函数名称：SetIO
 * 功能描述：设置IO口输出状态
 * 输入参数：通道号：index    设置状态：state
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08           V1.0               007               创建
 *******************************************************************************/
void SetIO(unsigned char index,unsigned char state){
    
    switch(index){
        case LED1: _LATG7 = state;break;
        case LED2:_LATG14 = state;break;
        case LED3:_LATG12 = state;break;
        case LED4:_LATG13 = state;break;
        case LED5:_LATG15 = state;break;      
        case LEDALL:
            _LATG7  = state;
            _LATG14 = state;
            _LATG12 = state;
            _LATG13 = state;
            _LATG15 = state;
            break;
        case 8:g_ucMPPCtemp = state;break;
        default:
            break;
            
    }
}
/*******************************************************************************
 * 函数名称：Get_IO
 * 功能描述：获取IO口输出状态
 * 输入参数：通道号：uc_CH    
 * 输出参数：无
 * 返回值  ：IO状态：state
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2019/04/25          V1.0               007              创建
 *******************************************************************************/
unsigned int Get_IO(unsigned char uc_CH)
{
    unsigned char state;
    switch(uc_CH){
            case 10 : state = PIC_IN1;break;//电机光电
            case 11 : state = 229;break;//版本
            case 12 : state = PIC_IN2;break;//电机光电
            case 13 : state = PIC_IN5;break;//电机光电
//            case 3 : state = PIC_IN3;break;//电机光电
//            case 4 : state = PIC_IN4;break;//
//            case 5 : state = PIC_IN5;break;//
//            case 6 : state = PIC_IN6;break;//
//            case 7 : state = PIC_IN7;break;//
//            case 8 : state = PIC_IN8;break;//
        }
    return state;
}