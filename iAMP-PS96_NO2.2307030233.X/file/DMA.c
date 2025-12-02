#define  __DMA_DEF
#include "ABIS_User.h"

void InitDMA(void)
{
    //set the DMA1 to UART1 trans to PC
//    g_ucUart1_Send_Data[0]=FRAME_HEAD;
    
    //配置DMA3 UART1发送回复通道
    //DMACS0 =0;//复位状态寄存器0
    DMA3CON=0X6001;                             //单数据块，后递增间接寻址，写DPSRAM到外设
    DMA3CNT=SHORT_DATA;                         //传输19字节
    DMA3REQ=0x0c;                               //0x1f;//选择UART1发送中断编号
    DMA3PAD=(volatile unsigned int)&U1TXREG;    //UART1发送寄存器外设地址
    DMA3STAH=__builtin_dmapage(g_ucU1TX_Data);
    DMA3STAL=__builtin_dmaoffset(g_ucU1TX_Data);
    IFS2bits.DMA3IF = 0;                        //中断标识清零
    IEC2bits.DMA3IE = 0;                        //中断使能
    DMA3CONbits.CHEN= 0;                        //启动
    IPC9bits. DMA3IP= 7;
    IFS2bits.DMA3IF = 1;
    
    //配置DMA1 UART1发送数据通道
    //DMACS0 =0;                                //复位状态寄存器0
    DMA1CON=0X6001;                             //单数据块，后递增间接寻址，写DPSRAM到外设
    DMA1CNT=LONG_DATA;                          //传输1002字节
    DMA1REQ=0x0c;                               //0x1f;//选择UART1发送中断编号
    DMA1PAD=(volatile unsigned int)&U1TXREG;    //UART1发送寄存器外设地址
    DMA1STAH=__builtin_dmapage(ucBuffer_Data);
    DMA1STAL=__builtin_dmaoffset(ucBuffer_Data);
    IFS0bits.DMA1IF = 0;//中断标识清零
    IPC6bits.DMA2IP = 7;
    IEC0bits.DMA1IE = 0;//中断使能
    DMA1CONbits.CHEN= 0;//启动
    IFS0bits.DMA1IF = 1;

}
/*******************************************************************************
 * 函数名称：InitDma0
 * 功能描述：进行AD信号采集
 * 输入参数：无
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2019/07/08          V1.0                                  创建
 *******************************************************************************/
void InitDma0(void)
{
//    DMA0CONbits.AMODE = 2;  // Configure DMA for Peripheral indirect mode
    DMA0CONbits.AMODE = 0;  // Configure DMA for Peripheral indirect mode
    DMA0CONbits.MODE  = 2;  // Configure DMA for Continuous Ping-Pong mode
    DMA0PAD=(int)&ADC1BUF0;
    DMA0CNT = 13;//31       // 28 DMA request (14 buffers, each with 1 words)
    DMA0REQ = 13;           // Select ADC1 as DMA Request source
    
    DMA0STAH = __builtin_dmaoffset(&BufferA);
    DMA0STAL = __builtin_dmaoffset(&BufferA);
    
    DMA0STBH = __builtin_dmaoffset(&BufferB);
    DMA0STBL = __builtin_dmaoffset(&BufferB);
    
    IFS0bits.DMA0IF = 0;    //Clear the DMA interrupt flag bit
    IPC3bits.DMA1IP = 1;    //中断优先级
    IEC0bits.DMA0IE = 1;    //Set the DMA interrupt enable bit
    DMA0CONbits.CHEN= 1;    // Enable DMA
}
