#define  __AD_DEF
#include "ABIS_User.h"
/*******************************************************************************
 * 函数名称：InitADC 自动扫描，使用DMA中断进行AD值获取
 * 功能描述：配置ADC控制寄存器,配置为DMA模式
 * 输入参数：
 * 输出参数：
 * 返回值  ：
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
* 2018/07/18          V1.0                                   创建
 *******************************************************************************/
void InitADC(void){
    
    ANSELB = 0xFCFF;        // AN0-AN7/AN10-AN15为模拟引脚
    AD1CON1bits.FORM   = 0; // Data Output Format:整数型
    AD1CON1bits.SSRC   = 2; // Sample Clock Source:GP Timer3 starts conversion
    AD1CON1bits.ASAM   = 1; // ADC Sample Control:Sampling begins immediately after conversion
    AD1CON1bits.AD12B  = 1; // 12-bit ADC operation
    AD1CON1bits.SIMSAM = 0; // Samples multiple channels individually in sequence
    
    AD1CON2bits.BUFM   = 0;
    AD1CON2bits.CSCNA  = 1; // Scan Input Selections for CH0+ during Sample A bit
    AD1CON2bits.CHPS   = 0; // Converts CH0
    
    AD1CON3bits.ADRC   = 0; // ADC Clock is derived from Systems Clock
    AD1CON3bits.ADCS   = 63; // ADC Conversion Clock  Tad=(63+1)*16ns=1us
    //AD1CHS0:A/D Input Select Register
    AD1CHS0bits.CH0SA = 0; // MUXA +ve input selection (AIN0) for CH0
    AD1CHS0bits.CH0NA = 0; // MUXA -ve input selection (Vref-) for CH0
    //AD1CHS123:A/D Input Select Register
    AD1CHS123bits.CH123SA = 0; // MUXA +ve input selection (AIN0) for CH1
    AD1CHS123bits.CH123NA = 0; // MUXA -ve input selection (Vref-) for CH1
    
    //AD1CSSH/AD1CSSL:A/D Input Scan Selection Register
    AD1CSSH = 0x0000;
    AD1CSSL = 0xFCFF; // Scan AIN2-AIN15 inputs 扫描14个AD引脚
    
    AD1CON1bits.ADDMABM = 0;  // DMA buffers are built in scatter/gather mode
    AD1CON2bits.SMPI    = 13; // 14 ADC buffers
    AD1CON4bits.DMABL   = 0;  // Each buffer contains 1 words
    AD1CON4bits.ADDMAEN = 1;  // 
    
    IPC3bits.AD1IP   = 1; //中断优先级最低
    IFS0bits.AD1IF   = 0; // Clear the A/D interrupt flag bit
    IEC0bits.AD1IE   = 0; // Do Not Enable A/D interrupt
    AD1CON1bits.ADON = 1; // Turn on the A/D converter
}
