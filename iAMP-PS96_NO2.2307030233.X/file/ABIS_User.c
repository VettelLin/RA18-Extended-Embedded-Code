#include "ABIS_User.h"
/*******************************************************************************
 * 函数名称：InitOsc
 * 功能描述：设置机器晶振频率60M，之前为40M
 * 输入参数：无
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0               007                创建
 *******************************************************************************/
void InitOsc(void){
    PLLFBD = 0x2E;          //M=48
//    PLLFBD = 0x1E;          //M=32
    CLKDIVbits.PLLPOST = 0; //N2=2;
    CLKDIVbits.PLLPRE  = 0; //N1=2;

    __builtin_write_OSCCONH(0x03); // Initiate Clock Switch to Primary Oscillator with PLL (NOSC = 0b011)
    __builtin_write_OSCCONL(0x01);

    while (OSCCONbits.COSC != 0b011); // Wait for Clock switch to occur
    while (OSCCONbits.LOCK != 1); // Wait for PLL to lock
}
/*******************************************************************************
 * 函数名称：System_Init
 * 功能描述：系统参数初始化
 * 输入参数：无
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0               007                创建
 *******************************************************************************/
void System_Init(void){
    InitOsc();              //晶振初始化
    PIN_Initialize();       //IO初始化
    InitUart();             //串口初始化
    InitADC7606();
    Init_T3();              //定时器3初始化 用于AD触发
    Init_T4();              // ← 就放在这里
    Init_T6();              //定时器6初始化
    Init_T8();              //定时器8初始化
    InitINT2();             //外部中断初始化
    InitPWM();              //高速PWM初始化
    InitMotorXPWM();        //电机OC初始化
    InitMotorYPWM();        //电机OC初始化
    Init_OC();              //OC初始化
    InitADC();              //AD初始化
    InitDMA();              //串口DMA初始化
    InitDma0();             //AD DMA初始化 
    InitTempCtlr();
    Read_EE();              //读取系统参数
}


