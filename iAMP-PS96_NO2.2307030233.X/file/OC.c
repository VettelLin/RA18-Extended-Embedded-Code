#define  __OC_DEF
#include "ABIS_User.h"
/*******************************************************************************
 * 函数名称：Init_OC
 * 功能描述：配置OC寄存器，T5为同步源，1:1分频。
 * 输入参数：
 * 输出参数：
 * 返回值  ：
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0              007                创建
 *******************************************************************************/
void Init_OC(){
    _RP101R = 0x13;                //映射为OC4（控制热盖）
    _RP99R  = 0x14;                //映射为OC5（控制热盖）
    _RP98R  = 0x15;                //映射为OC6（控制风扇）    
    _RP104R = 0x16;                //映射为OC7（控制风扇）
    
	TMR5	= 0;
	PR5		= 10000; 
    T5CON	= 0x8000;//1:1分频
       
    OC4R	= 0;    
	OC4RS	= 0;
    OC4CON1 = 0x1C06;
    OC4CON2 = 0x000F;
    
    OC5R	= 0;
	OC5RS	= 0;
    OC5CON1 = 0x1C06;
    OC5CON2 = 0x000F;
    
    OC6R	= 0;
	OC6RS	= 0;
    OC6CON1 = 0x1C06;
    OC6CON2 = 0x000F;
    
    OC7R	= 0;
	OC7RS	= 0;
    OC7CON1 = 0x1C06;
    OC7CON2 = 0x000F;
}
/*******************************************************************************
 * 函数名称：CAPOC_Set
 * 功能描述：设置热盖输出
 * 输入参数：data1 通道号；data2 占空比
 * 输出参数：
 * 返回值  ：
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0              007                创建
 *******************************************************************************/
void CAPOC_Set(unsigned char data1,unsigned int data2){
    switch (data1) {
        case 0:
            OC4R  = data2;
            OC4RS = data2;
            break;
        case 1:
            OC5R  = data2;
            OC5RS = data2;
            break;
        default:
            break;
    }
}
/*******************************************************************************
 * 函数名称：FANOC_Set
 * 功能描述：设置风扇转速
 * 输入参数：data1 通道号；data2 占空比
 * 输出参数：
 * 返回值  ：
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0              007                创建
 *******************************************************************************/
void FANOC_Set(unsigned char data1, unsigned int data2)
{
    // ?? 读各自时基 PRx（0:T2, 1:T3, 2:T4, 3:T5），不改 OCTSEL ??
    unsigned char sel6 = (OC6CON1bits.OCTSEL & 0x3);
    unsigned char sel7 = (OC7CON1bits.OCTSEL & 0x3);

    unsigned int pr6 = 1, pr7 = 1;
    switch (sel6) { case 0: pr6 = PR2; if (pr6) T2CONbits.TON = 1; break;
                    case 1: pr6 = PR3; if (pr6) T3CONbits.TON = 1; break;
                    case 2: pr6 = PR4; if (pr6) T4CONbits.TON = 1; break;
                    case 3: pr6 = PR5; if (pr6) T5CONbits.TON = 1; break; }
    switch (sel7) { case 0: pr7 = PR2; if (pr7) T2CONbits.TON = 1; break;
                    case 1: pr7 = PR3; if (pr7) T3CONbits.TON = 1; break;
                    case 2: pr7 = PR4; if (pr7) T4CONbits.TON = 1; break;
                    case 3: pr7 = PR5; if (pr7) T5CONbits.TON = 1; break; }
    if (pr6 == 0) pr6 = 1;
    if (pr7 == 0) pr7 = 1;

    // ?? 占空比：这里示例 1/100（更快）；要回 1/200 改成 +199U/200U ??
    unsigned int duty6 = (pr6 + 95U) / 100U; if (duty6 == 0) duty6 = 1; if (duty6 > pr6) duty6 = pr6;
    unsigned int duty7 = (pr7 + 95U) / 100U; if (duty7 == 0) duty7 = 1; if (duty7 > pr7) duty7 = pr7;

    // ?? OC6：先关，再写R/RS，最后置 PWM ??
    if (data1 == 1 || data1 == 3) {
        if (OC6CON1bits.OCM != 0) OC6CON1bits.OCM = 0;  // 关闭确保重装寄存器生效
        OC6R  = duty6;                                   // 先写 R
        OC6RS = duty6;                                   // 再写 RS
        OC6CON1bits.OCM = 0b110;                         // 置回边沿对齐 PWM
    }

    // ?? OC7：同样强制重装 ??
    if (data1 == 2 || data1 == 3 || (data1 != 1 && data1 != 2)) {
        if (OC7CON1bits.OCM != 0) OC7CON1bits.OCM = 0;
        OC7R  = duty7;
        OC7RS = duty7;
        OC7CON1bits.OCM = 0b110;
    }
}


