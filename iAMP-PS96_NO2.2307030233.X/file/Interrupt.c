#define  __INTERRUPT_DEF
#include "ABIS_User.h"
unsigned char g_ucENABLE = 1;

inline void ADC7606(){
	ADRD=0;asm("nop");asm("nop");
	AD7606[0]=(unsigned short)(32767-(short)(PORTD));//FAM 
	ADRD=1;asm("nop");asm("nop");
	ADRD=0;asm("nop");asm("nop");
	AD7606[1]=(unsigned short)(32767-(short)(PORTD));//VIC 
	ADRD=1;asm("nop");asm("nop");
	ADRD=0;asm("nop");asm("nop");
	AD7606[2]=(unsigned short)(32767-(short)(PORTD));//ROX 
	ADRD=1;asm("nop");asm("nop");
	ADRD=0;asm("nop");asm("nop");
    AD7606[3]=(unsigned short)(32767-(short)(PORTD));//CY5  
	ADRD=1;asm("nop");asm("nop");
    ADRD=0;asm("nop");asm("nop");
	AD7606[4]=(unsigned short)(32767-(short)(PORTD));//CY6  
	ADRD=1;asm("nop");asm("nop");
	ADRD=0;asm("nop");asm("nop");
	AD7606[5]=(unsigned short)(32767-(short)(PORTD));//390 
	ADRD=1;asm("nop");asm("nop");
	ADRD=0;asm("nop");asm("nop");
	AD7606[6]=(unsigned short)((short)(PORTD)); 
	ADRD=1;asm("nop");asm("nop");
	ADRD=0;asm("nop");asm("nop");
    AD7606[7]=(unsigned short)((short)(PORTD)); 
	ADRD=1;asm("nop");asm("nop");
}

/*******************************************************************************
 * 函数名称：Init_T3
 * 功能描述：配置定时器寄存器,周期：125us；进行AD信号采集触发功能
 * 输入参数：
 * 输出参数：
 * 返回值  ：
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08           V1.0             007               创建
 *******************************************************************************/
void Init_T3(){
    TMR3  = 0;
    PR3   = 117;                    
	T3CON = 0x8020;     			// T3=1:64

   	IFS0bits.T3IF = 0;
    IPC2bits.T3IP = 1;
   	IEC0bits.T3IE = 0;              
    T3CONbits.TON = 1;
}
/*******************************************************************************
 * 函数名称：InitINT2
 * 功能描述：配置中断输入引脚 AD7606_BUSY（RA7-RPI23)映射到INT2
 * 输入参数：无
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0               007                创建
 *******************************************************************************/
void InitINT2(void)
{
    RPINR1bits.INT2R=0x17;  //AD7606_BUSY（RPI23)映射到INT2
    INTCON2bits.INT2EP=1;   //外部中断2下降沿中断
	IPC7bits.INT2IP = 7;    //最高优先级
	IFS1bits.INT2IF = 0;    /*Reset INT2 interrupt flag */    
    IEC1bits.INT2IE = 0;    /*Enable INT2 Interrupt Service Routine */   
}
/*******************************************************************************
 * 函数名称：INT2Interrupt
 * 功能描述：电平变化中断函数，响应AD7606信号采集
 * 输入参数：无
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0               007                创建
 *******************************************************************************/
void __attribute__((__interrupt__,auto_psv)) _INT2Interrupt (void){
    
	IFS1bits.INT2IF=0;
	ADC7606();                                                                  //读取数据
    
    if(Alldata == 1){
        if(FAMLED1==1){
            FAMData[FAMCount][FAMData_num] = AD7606[0];
            FAMData_num++;
        }
        if(CY5LED1==1){
            CY5Data[CY5Count][CY5Data_num] = AD7606[3];                        
            CY5Data_num++;
        }
        if(ROXLED1==1){
            ROXData[ROXCount][ROXData_num] = AD7606[2];                        
            ROXData_num++;
        }
        if(VICLED1==1){
            VICData[VICCount][VICData_num] = AD7606[1];
            VICData_num++;
        }
        if(CY6LED1==1){
            CY6Data[CY6Count][CY6Data_num] = AD7606[4];
            CY6Data_num++;
        }
        if(_390LED1==1){
            _390Data[_390Count][_390Data_num] = AD7606[5];                      
            _390Data_num++;
        }
        g_uiMPPCtemp[TEMP_num] = AD7606[6];                                     //温度数据
        TEMP_num++;
        if(TEMP_num>=20)
            TEMP_num=0;
    }
    else {//全部数据
        ucBuffer_Data[FAMData_num] = AD7606[MPPCnum];                           //支持全部通道单独数据全部扫描
        FAMData_num++;
        g_uiMPPCtemp[TEMP_num] = AD7606[6];                                     //温度数据
        TEMP_num++;
        if(TEMP_num>=20)
            TEMP_num=0;
    }
}
/*******************************************************************************
 * 函数名称：T1Interrupt
 * 功能描述：定时器中断，响应X轴电机运行
 * 输入参数：无
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0               007                创建
 *******************************************************************************/
void __attribute__((__interrupt__,auto_psv)) _T1Interrupt (void)
{
	IFS0bits.T1IF = 0;
	TMR1 = 0;
    g_tMotorParam.ulXiPosition =( g_tMotorParam.ucXDirection == FORWARD )? (g_tMotorParam.ulXiPosition + 1) : (g_tMotorParam.ulXiPosition - 1);
    if(MOTORX_DIR_scan == 1){
        g_uiScanPulseX++;//记录当前脉冲值   
    }else if(MOTORX_DIR_scan == 0){
        g_uiScanPulseX--;//记录当前脉冲值
    }else{}
    
    if(Alldata == 1){
        if(ADC7606Enable==1) {
            if (g_ucFAMLED == 1) {
                if ((g_uiScanPulseX >= (g_uiScanFAM[0] - SUM))&&(g_uiScanPulseX < (g_uiScanFAM[0] + SUM))) {
                    FAMLED = 1;   
                    FAMCount = 0;
                    FAMLED1 = 1;
                    CNVSTADC7606();        
                } else if ((g_uiScanPulseX >= (g_uiScanFAM[1] - SUM))&&(g_uiScanPulseX < (g_uiScanFAM[1] + SUM))) {
                    FAMLED = 1;
                    FAMCount = 1;
                    FAMLED1 = 1;
                    CNVSTADC7606();                         
                } else if ((g_uiScanPulseX >= (g_uiScanFAM[2] - SUM))&&(g_uiScanPulseX < (g_uiScanFAM[2] + SUM))) {
                    FAMLED = 1;
                    FAMCount = 2;
                    FAMLED1 = 1;
                    CNVSTADC7606();        
                } else if ((g_uiScanPulseX >= (g_uiScanFAM[3] - SUM))&&(g_uiScanPulseX < (g_uiScanFAM[3] + SUM))) {
                    FAMLED = 1;
                    FAMCount = 3;
                    FAMLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanFAM[4] - SUM))&&(g_uiScanPulseX < (g_uiScanFAM[4] + SUM))) {
                    FAMLED = 1;
                    FAMCount = 4;
                    FAMLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanFAM[5] - SUM))&&(g_uiScanPulseX < (g_uiScanFAM[5] + SUM))) {
                    FAMLED = 1;
                    FAMCount = 5;
                    FAMLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanFAM[6] - SUM))&&(g_uiScanPulseX < (g_uiScanFAM[6] + SUM))) {
                    FAMLED = 1;
                    FAMCount = 6;
                    FAMLED1 = 1;
                    CNVSTADC7606();
                } /*else if ((g_uiScanPulseX >= (g_uiScanFAM[7] - SUM))&&(g_uiScanPulseX < (g_uiScanFAM[7] + SUM))) {
                    FAMLED = 1;
                    FAMCount = 7;
                    FAMLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanFAM[8] - SUM))&&(g_uiScanPulseX < (g_uiScanFAM[8] + SUM))) {
                    FAMLED = 1;
                    FAMCount = 8;
                    FAMLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanFAM[9] - SUM))&&(g_uiScanPulseX < (g_uiScanFAM[9] + SUM))) {
                    FAMLED = 1;
                    FAMCount = 9;
                    FAMLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanFAM[10] - SUM)) &&(g_uiScanPulseX < (g_uiScanFAM[10] + SUM))) {
                    FAMLED = 1;
                    FAMCount = 10;
                    FAMLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanFAM[11] - SUM)) &&(g_uiScanPulseX < (g_uiScanFAM[11] + SUM))) {
                    FAMLED = 1;
                    FAMCount = 11;
                    FAMLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanFAM[12] - SUM))&&(g_uiScanPulseX < (g_uiScanFAM[12] + SUM))) {
                    FAMLED = 1;
                    FAMCount = 12;
                    FAMLED1 = 1;
                    CNVSTADC7606();
                }*/else {
                    FAMLED = 0;
                    FAMData_num = 0;
                    FAMLED1 = 0;
                }
            }
            if (g_ucCY5LED == 1) {//4开
                if ((g_uiScanPulseX >= (g_uiScanCY5[0] - SUM))&&(g_uiScanPulseX < (g_uiScanCY5[0] + SUM))) {
                    CY5LED = 1;
                    CY5Count = 0;
                    CY5LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY5[1] - SUM))&&(g_uiScanPulseX < (g_uiScanCY5[1] + SUM))) {
                    CY5LED = 1;
                    CY5Count = 1;
                    CY5LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY5[2] - SUM))&&(g_uiScanPulseX < (g_uiScanCY5[2] + SUM))) {
                    CY5LED = 1;
                    CY5Count = 2;
                    CY5LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY5[3] - SUM))&&(g_uiScanPulseX < (g_uiScanCY5[3] + SUM))) {
                    CY5LED = 1;
                    CY5Count = 3;
                    CY5LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY5[4] - SUM))&&(g_uiScanPulseX < (g_uiScanCY5[4] + SUM))) {
                    CY5LED = 1;
                    CY5Count = 4;
                    CY5LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY5[5] - SUM))&&(g_uiScanPulseX < (g_uiScanCY5[5] + SUM))) {
                    CY5LED = 1;
                    CY5Count = 5;
                    CY5LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY5[6] - SUM))&&(g_uiScanPulseX < (g_uiScanCY5[6] + SUM))) {
                    CY5LED = 1;
                    CY5Count = 6;
                    CY5LED1 = 1;
                    CNVSTADC7606();
                } /*else if ((g_uiScanPulseX >= (g_uiScanCY5[7] - SUM)) &&(g_uiScanPulseX < (g_uiScanCY5[7] + SUM))) {
                    CY5LED = 1;
                    CY5Count = 7;
                    CY5LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY5[8] - SUM))&&(g_uiScanPulseX < (g_uiScanCY5[8] + SUM))) {
                    CY5LED = 1;
                    CY5Count = 8;
                    CY5LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY5[9] - SUM))&&(g_uiScanPulseX < (g_uiScanCY5[9] + SUM))) {
                    CY5LED = 1;
                    CY5Count = 9;
                    CY5LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY5[10] - SUM))&&(g_uiScanPulseX < (g_uiScanCY5[10] + SUM))) {
                    CY5LED = 1;
                    CY5Count = 10;
                    CY5LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY5[11] - SUM))&&(g_uiScanPulseX < (g_uiScanCY5[11] + SUM))) {
                    CY5LED = 1;
                    CY5Count = 11;
                    CY5LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY5[12] - SUM))&&(g_uiScanPulseX < (g_uiScanCY5[12] + SUM))) {
                    CY5LED = 1;
                    CY5Count = 12;
                    CY5LED1 = 1;
                    CNVSTADC7606();
                }*/ else {
                    CY5LED = 0;
                    CY5Data_num = 0;
                    CY5LED1 = 0;
                }
            }
            if (g_ucROXLED == 1) {//3开
                if ((g_uiScanPulseX >= (g_uiScanROX[0] - SUM))&&(g_uiScanPulseX < (g_uiScanROX[0] + SUM))) {
                    ROXLED = 1;
                    ROXCount = 0;
                    ROXLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanROX[1] - SUM))&&(g_uiScanPulseX < (g_uiScanROX[1] + SUM))) {
                    ROXLED = 1;
                    ROXCount = 1;
                    ROXLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanROX[2] - SUM))&&(g_uiScanPulseX < (g_uiScanROX[2] + SUM))) {
                    ROXLED = 1;
                    ROXCount = 2;
                    ROXLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanROX[3] - SUM))&&(g_uiScanPulseX < (g_uiScanROX[3] + SUM))) {
                    ROXLED = 1;
                    ROXCount = 3;
                    ROXLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanROX[4] - SUM))&&(g_uiScanPulseX < (g_uiScanROX[4] + SUM))) {
                    ROXLED = 1;
                    ROXCount = 4;
                    ROXLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanROX[5] - SUM))&&(g_uiScanPulseX < (g_uiScanROX[5] + SUM))) {
                    ROXLED = 1;
                    ROXCount = 5;
                    ROXLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanROX[6] - SUM))&&(g_uiScanPulseX < (g_uiScanROX[6] + SUM))) {
                    ROXLED = 1;
                    ROXCount = 6;
                    ROXLED1 = 1;
                    CNVSTADC7606();
                }/*else if ((g_uiScanPulseX >= (g_uiScanROX[7] - SUM))&&(g_uiScanPulseX < (g_uiScanROX[7] + SUM))) {
                    ROXLED = 1;
                    ROXCount = 7;
                    ROXLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanROX[8] - SUM))&&(g_uiScanPulseX < (g_uiScanROX[8] + SUM))) {
                    ROXLED = 1;
                    ROXCount = 8;
                    ROXLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanROX[9] - SUM))&&(g_uiScanPulseX < (g_uiScanROX[9] + SUM))) {
                    ROXLED = 1;
                    ROXCount = 9;
                    ROXLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanROX[10] - SUM))&&(g_uiScanPulseX < (g_uiScanROX[10] + SUM))) {
                    ROXLED = 1;
                    ROXCount = 10;
                    ROXLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanROX[11] - SUM))&&(g_uiScanPulseX < (g_uiScanROX[11] + SUM))) {
                    ROXLED = 1;
                    ROXCount = 11;
                    ROXLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanROX[12] - SUM))&&(g_uiScanPulseX < (g_uiScanROX[12] + SUM))) {
                    ROXLED = 1;
                    ROXCount = 12;
                    ROXLED1 = 1;
                    CNVSTADC7606();
                } */else {
                    ROXLED = 0;
                    ROXData_num = 0;
                    ROXLED1 = 0;
                }
            }
            if (g_ucVICLED == 1) {//2开 
                if ((g_uiScanPulseX >= (g_uiScanVIC[0] - SUM))&&(g_uiScanPulseX < (g_uiScanVIC[0] + SUM))) {
                    VICLED = 1;
                    VICCount = 0;
                    VICLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanVIC[1] - SUM))&&(g_uiScanPulseX < (g_uiScanVIC[1] + SUM))) {
                    VICLED = 1;
                    VICCount = 1;
                    VICLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanVIC[2] - SUM))&&(g_uiScanPulseX < (g_uiScanVIC[2] + SUM))) {
                    VICLED = 1;
                    VICCount = 2;
                    VICLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanVIC[3] - SUM)) &&(g_uiScanPulseX < (g_uiScanVIC[3] + SUM))) {
                    VICLED = 1;
                    VICCount = 3;
                    VICLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanVIC[4] - SUM))&&(g_uiScanPulseX < (g_uiScanVIC[4] + SUM))) {
                    VICLED = 1;
                    VICCount = 4;
                    VICLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanVIC[5] - SUM))&&(g_uiScanPulseX < (g_uiScanVIC[5] + SUM))) {
                    VICLED = 1;
                    VICCount = 5;
                    VICLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanVIC[6] - SUM))&&(g_uiScanPulseX < (g_uiScanVIC[6] + SUM))) {
                    VICLED = 1;
                    VICCount = 6;
                    VICLED1 = 1;
                    CNVSTADC7606();
                }/* else if ((g_uiScanPulseX >= (g_uiScanVIC[7] - SUM))&&(g_uiScanPulseX < (g_uiScanVIC[7] + SUM))) {
                    VICLED = 1;
                    VICCount = 7;
                    VICLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanVIC[8] - SUM))&&(g_uiScanPulseX < (g_uiScanVIC[8] + SUM))) {
                    VICLED = 1;
                    VICCount = 8;
                    VICLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanVIC[9] - SUM))&&(g_uiScanPulseX < (g_uiScanVIC[9] + SUM))) {
                    VICLED = 1;
                    VICCount = 9;
                    VICLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanVIC[10] - SUM))&&(g_uiScanPulseX < (g_uiScanVIC[10] + SUM))) {
                    VICLED = 1;
                    VICCount = 10;
                    VICLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanVIC[11] - SUM))&&(g_uiScanPulseX < (g_uiScanVIC[11] + SUM))) {
                    VICLED = 1;
                    VICCount = 11;
                    VICLED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanVIC[12] - SUM))&&(g_uiScanPulseX < (g_uiScanVIC[12] + SUM))) {
                    VICLED = 1;
                    VICCount = 12;
                    VICLED1 = 1;
                    CNVSTADC7606();
                }*/else {
                    VICLED = 0;
                    VICData_num = 0;
                    VICLED1 = 0;
                }
            }
            if (g_ucCY6LED == 1) {//5开 
                if ((g_uiScanPulseX >= (g_uiScanCY6[0] - SUM))&&(g_uiScanPulseX < (g_uiScanCY6[0] + SUM))) {
                    CY6LED = 1;
                    CY6Count = 0;
                    CY6LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY6[1] - SUM))&&(g_uiScanPulseX < (g_uiScanCY6[1] + SUM))) {
                    CY6LED = 1;
                    CY6Count = 1;
                    CY6LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY6[2] - SUM))&&(g_uiScanPulseX < (g_uiScanCY6[2] + SUM))) {
                    CY6LED = 1;
                    CY6Count = 2;
                    CY6LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY6[3] - SUM))&&(g_uiScanPulseX < (g_uiScanCY6[3] + SUM))) {
                    CY6LED = 1;
                    CY6Count = 3;
                    CY6LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY6[4] - SUM))&&(g_uiScanPulseX < (g_uiScanCY6[4] + SUM))) {
                    CY6LED = 1;
                    CY6Count = 4;
                    CY6LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY6[5] - SUM))&&(g_uiScanPulseX < (g_uiScanCY6[5] + SUM))) {
                    CY6LED = 1;
                    CY6Count = 5;
                    CY6LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY6[6] - SUM))&&(g_uiScanPulseX < (g_uiScanCY6[6] + SUM))) {
                    CY6LED = 1;
                    CY6Count = 6;
                    CY6LED1 = 1;
                    CNVSTADC7606();
                }/*else if ((g_uiScanPulseX >= (g_uiScanCY6[7] - SUM))&&(g_uiScanPulseX < (g_uiScanCY6[7] + SUM))) {
                    CY6LED = 1;
                    CY6Count = 7;
                    CY6LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY6[8] - SUM))&&(g_uiScanPulseX < (g_uiScanCY6[8] + SUM))) {
                    CY6LED = 1;
                    CY6Count = 8;
                    CY6LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY6[9] - SUM))&&(g_uiScanPulseX < (g_uiScanCY6[9] + SUM))) {
                    CY6LED = 1;
                    CY6Count = 9;
                    CY6LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY6[10] - SUM))&&(g_uiScanPulseX < (g_uiScanCY6[10] + SUM))) {
                    CY6LED = 1; 
                    CY6Count = 10;
                    CY6LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY6[11] - SUM))&&(g_uiScanPulseX < (g_uiScanCY6[11] + SUM))) {
                    CY6LED = 1;
                    CY6Count = 11;
                    CY6LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScanCY6[12] - SUM))&&(g_uiScanPulseX < (g_uiScanCY6[12] + SUM))) {
                    CY6LED = 1;
                    CY6Count = 12;
                    CY6LED1 = 1;
                    CNVSTADC7606();
                }*/else {
                    CY6LED = 0;
                    CY6Data_num = 0;
                    CY6LED1 = 0;
                }
            }
            if (g_uc390LED == 1) {//5开 
                if ((g_uiScanPulseX >= (g_uiScan390[0] - SUM))&&(g_uiScanPulseX < (g_uiScan390[0] + SUM))) {
                    _390LED = 1;
                    _390Count = 0;
                    _390LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScan390[1] - SUM))&&(g_uiScanPulseX < (g_uiScan390[1] + SUM))) {
                    _390LED = 1;
                    _390Count = 1;
                    _390LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScan390[2] - SUM))&&(g_uiScanPulseX < (g_uiScan390[2] + SUM))) {
                    _390LED = 1;
                    _390Count = 2;
                    _390LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScan390[3] - SUM))&&(g_uiScanPulseX < (g_uiScan390[3] + SUM))) {
                    _390LED = 1;
                    _390Count = 3;
                    _390LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScan390[4] - SUM))&&(g_uiScanPulseX < (g_uiScan390[4] + SUM))) {
                    _390LED = 1;
                    _390Count = 4;
                    _390LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScan390[5] - SUM))&&(g_uiScanPulseX < (g_uiScan390[5] + SUM))) {
                    _390LED = 1;
                    _390Count = 5;
                    _390LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScan390[6] - SUM))&&(g_uiScanPulseX < (g_uiScan390[6] + SUM))) {
                    _390LED = 1;
                    _390Count = 6;
                    _390LED1 = 1;
                    CNVSTADC7606();
                }/* else if ((g_uiScanPulseX >= (g_uiScan390[7] - SUM))&&(g_uiScanPulseX < (g_uiScan390[7] + SUM))) {
                    _390LED = 1;
                    _390Count = 7;
                    _390LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScan390[8] - SUM))&&(g_uiScanPulseX < (g_uiScan390[8] + SUM))) {
                    _390LED = 1;
                    _390Count = 8;
                    _390LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScan390[9] - SUM))&&(g_uiScanPulseX < (g_uiScan390[9] + SUM))) {
                    _390LED = 1;
                    _390Count = 9;
                    _390LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScan390[10] - SUM))&&(g_uiScanPulseX < (g_uiScan390[10] + SUM))) {
                    _390LED = 1; 
                    _390Count = 10;
                    _390LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScan390[11] - SUM))&&(g_uiScanPulseX < (g_uiScan390[11] + SUM))) {
                    _390LED = 1;
                    _390Count = 11;
                    _390LED1 = 1;
                    CNVSTADC7606();
                } else if ((g_uiScanPulseX >= (g_uiScan390[12] - SUM))&&(g_uiScanPulseX < (g_uiScan390[12] + SUM))) {
                    _390LED = 1;
                    _390Count = 12;
                    _390LED1 = 1;
                    CNVSTADC7606();
                }*/ else {
                    _390LED = 0;
                    _390Data_num = 0;
                    _390LED1 = 0;
                }
            }            
        }
    }
    else{
        if(Motstep==0)
            CNVSTADC7606();
        Motstep ^= 1;
    }
    PR1   = g_uiMotorXPeriod[g_uiAccIndex]; 
    OC1RS = g_uiMotorXPeriod[g_uiAccIndex]/2;      
    OC1R  = 0; 

    g_uliRunningPulse++; 
    if(g_uliRunningPulse <= g_tMotorParam.ulXiAccPulse){
        g_uiAccIndex++;
    }
    else if(g_uliRunningPulse < g_tMotorParam.ulXiConstPulse){                  //匀速运动，频率不变  
        //g_uliRunningPulse--;
    }
    else if(g_uliRunningPulse < g_uliPulseCount){                               //减速运动，频率减小
        g_uiAccIndex--;
    }
    else if(g_uliRunningPulse >= g_uliPulseCount){                               //停止PWM输出
        TMR1 = 0;
        T1CONbits.TON = 0;                                                      //off the T1
        ADC7606Enable = 0;
        g_ucMotorXFinishFlag=1;
    }
}

void __attribute__((__interrupt__,auto_psv)) _T2Interrupt (void)
{
	IFS0bits.T2IF = 0;
	TMR2 = 0;
    g_tMotorParam.ulYiPosition =( g_tMotorParam.ucYDirection == FORWARD )? (g_tMotorParam.ulYiPosition + 1) : (g_tMotorParam.ulYiPosition - 1);
    PR2   = g_uiMotorYPeriod[g_uiAccIndex]; 
    OC2RS = g_uiMotorYPeriod[g_uiAccIndex]/2;      
    OC2R  = 0; 

    g_uliRunningPulse++;
    
    if(g_uliRunningPulse <= g_tMotorParam.ulYiAccPulse)
    {
        g_uiAccIndex++;
    }
    else if(g_uliRunningPulse < g_tMotorParam.ulYiConstPulse)                   //匀速运动，频率不变
    {
        //g_uliRunningPulse--;
    }
    else if(g_uliRunningPulse < g_uliPulseCount)                                //减速运动，频率减小
    {
        g_uiAccIndex--;
    }
    else if(g_uliRunningPulse >= g_uliPulseCount)                               //停止PWM输出
    {
        TMR2 = 0;
        T2CONbits.TON = 0;                                                      //off the T2
        g_ucMotorYFinishFlag=1;
    }
}
/*******************************************************************************
 * 函数名称：Init_T6
 * 功能描述：配置定时器寄存器 10ms 进行温度AD采集
 * 输入参数：
 * 输出参数：
 * 返回值  ：
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0               007                创建
 *******************************************************************************/
void Init_T6()
{
	TMR6  = 0;
	PR6   = 9375;
	T6CON = 0x8020;     			 // T6=1:64

   	IFS2bits.T6IF  = 0;
   	IPC11bits.T6IP = 2;              //值越高优先级越高
   	IEC2bits.T6IE  = 1;              //使能中断
    T6CONbits.TON  = 1;              //修改为0
}
void __attribute__((interrupt,auto_psv)) _T6Interrupt (void)
{    
    IFS2bits.T6IF = 0;
    if(MOTSpeedTimer>0)
        MOTSpeedTimer--;
    STU1 = !STU1;
    //待测试标定对应顺序 测试OK 
    if(DmaBuffer == 1){
        ADC7606Buff[0][SampleNo] = BufferA.Adc1Ch0[0];     //BLOCK1
        ADC7606Buff[1][SampleNo] = BufferA.Adc1Ch1[0];     //BLOCK2
        ADC7606Buff[2][SampleNo] = BufferA.Adc1Ch2[0];     //BLOCK3
        ADC7606Buff[3][SampleNo] = BufferA.Adc1Ch3[0];     //BLOCK4
        ADC7606Buff[4][SampleNo] = BufferA.Adc1Ch4[0];     //BLOCK5
        ADC7606Buff[5][SampleNo] = BufferA.Adc1Ch5[0];     //BLOCK6
        ADC7606Buff[6][SampleNo] = BufferA.Adc1Ch6[0];     //热盖1        
        ADC7606Buff[7][SampleNo] = BufferA.Adc1Ch7[0];     //热盖2
        
        ADC7606Buff[10][SampleNo] = BufferA.Adc1Ch10[0];   //预留
        ADC7606Buff[11][SampleNo] = BufferA.Adc1Ch11[0];   //预留 
        ADC7606Buff[12][SampleNo] = BufferA.Adc1Ch12[0];   //预留 
        ADC7606Buff[13][SampleNo] = BufferA.Adc1Ch13[0];   //预留
        ADC7606Buff[14][SampleNo] = BufferA.Adc1Ch14[0];   //预留 
        ADC7606Buff[15][SampleNo] = BufferA.Adc1Ch15[0];   //预留 
    }
    else{
        ADC7606Buff[0][SampleNo] = BufferB.Adc1Ch0[0];     //BLOCK1
        ADC7606Buff[1][SampleNo] = BufferB.Adc1Ch1[0];     //BLOCK2
        ADC7606Buff[2][SampleNo] = BufferB.Adc1Ch2[0];     //BLOCK3
        ADC7606Buff[3][SampleNo] = BufferB.Adc1Ch3[0];     //BLOCK4
        ADC7606Buff[4][SampleNo] = BufferB.Adc1Ch4[0];     //BLOCK5
        ADC7606Buff[5][SampleNo] = BufferB.Adc1Ch5[0];     //BLOCK6
        ADC7606Buff[6][SampleNo] = BufferB.Adc1Ch6[0];     //热盖1        
        ADC7606Buff[7][SampleNo] = BufferB.Adc1Ch7[0];     //热盖2
        
        ADC7606Buff[10][SampleNo] = BufferB.Adc1Ch10[0];   //预留
        ADC7606Buff[11][SampleNo] = BufferB.Adc1Ch11[0];   //预留 
        ADC7606Buff[12][SampleNo] = BufferB.Adc1Ch12[0];   //预留 
        ADC7606Buff[13][SampleNo] = BufferB.Adc1Ch13[0];   //预留
        ADC7606Buff[14][SampleNo] = BufferB.Adc1Ch14[0];   //预留 
        ADC7606Buff[15][SampleNo] = BufferB.Adc1Ch15[0];   //预留 
    }

    SampleNo++;
    if(SampleNo > 19) {     //200ms
        SampleNo=0;
        T4CONbits.TON=1;    //off the T4  for 1ms
    }
}
/*******************************************************************************
 * 函数名称：Init_T4
 * 功能描述：配置定时器寄存器 10ms 进行温度控制调用
 * 输入参数：
 * 输出参数：
 * 返回值  ：
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0               007                创建
 *******************************************************************************/
void Init_T4()
{
	TMR4 = 0;
    
	PR4   = 9375;
	T4CON = 0x8020;     			// T4=1:64

   	IFS1bits.T4IF = 0;
   	IPC6bits.T4IP = 2;              //值越高优先级越高
   	IEC1bits.T4IE = 1;              //使能中断
    T4CONbits.TON = 0;
}
void __attribute__((interrupt,auto_psv)) _T4Interrupt (void)//200ms进一次
{   
    unsigned char i;
    unsigned char j;
    long TempAD;
    IFS1bits.T4IF = 0;
    T4CONbits.TON = 0;//off the T4  for 1ms    
    //计算帕尔帖温度
    for(i=0;i<8;i++){
        TempAD=0;
        for(j=0;j<20;j++){
            TempAD += ADC7606Buff[i][j];
        }
        dTemperature[i]=TempAD/20;
        dTemperatureAD[i] = (unsigned int)dTemperature[i];
    } 
    for(i=0;i<6;i++){//温度标定参数
        TempChn[i].fCurrentTemperature = (double)(TempPara[i].fK1 * dTemperature[i]*dTemperature[i] + TempPara[i].fK2 * dTemperature[i] + TempPara[i].fB);//电路板校准
        TempChn[i].fCurrentTemperature = (double)(TempPara[i].TTk1 * TempChn[i].fCurrentTemperature * TempChn[i].fCurrentTemperature + 
                TempPara[i].TTk2 * TempChn[i].fCurrentTemperature+ TempPara[i].TTb);          //温度校准
    }  
    if(g_ucENABLE == 1){//标定帕尔帖温度时标志位置0，不进行PID控制
        PeltierCtrler();
    }   
    //计算热盖温度    
    for(i=6;i<8;i++){
        CAPReal_temp[i-6] =(double)(CAPTk[i-6]*dTemperature[i] + CAPTb[i-6]);  //AD&温度
        CAPReal_temp[i-6] =(double)(CAPTTk[i-6]*CAPReal_temp[i-6] + CAPTTb[i-6]);//温度&温度
    }
    if((CAPReal_temp[0] > (g_tEE.CAPTarget_temp[0]-3))&&(CAPReal_temp[0] < 120.0 )){//当前热盖温度在规定范围内时系统状态灯常亮
        g_ucSTATE_CAP = 1;    
    }  
    CAPPeltierCtrler();//热盖温控
    
    //整机状态灯定义
    g_ucSampleNo_STU++;
    if((g_ucSampleNo_STU >= 5)&&(g_ucSTATE_RUN == 2)&&(g_ucSTATE_CAP == 1)){//实验开始，状态灯间隔1s闪烁
        g_ucSampleNo_STU = 0;
        STATE_STU2 = ~STATE_STU2;
        FANOC_Set(3,g_tEE.uiFanLPwm);     //风扇低速保持
    }
    if((g_ucSTATE_RUN == 1)&&(g_ucSTATE_CAP == 1)){//实验结束或空闲，状态灯常亮
        g_ucSampleNo_STU = 0;
        STATE_STU2 = 1;
         if((((TempChn[0].fCurrentTemperature + TempChn[1].fCurrentTemperature + TempChn[2].fCurrentTemperature
            +TempChn[3].fCurrentTemperature+TempChn[4].fCurrentTemperature+TempChn[5].fCurrentTemperature)/6)-3) > g_usEERadiatorOvertemp){
            FANOC_Set(3,g_tEE.uiFanHPwm);     //风扇高速散温
        }else{
            FANOC_Set(3,g_tEE.uiFanLPwm);     //风扇低速保持
        }
    }   
    if(g_ucSTATE_CAP == 0){//热盖不到温度，灯不亮
        g_ucSampleNo_STU = 0;
        STATE_STU2 = 0;
        FANOC_Set(3,g_tEE.uiFanLPwm);     //风扇低速保持
    }    

    // === 每 1 秒触发一次环境温度更新 ===
    extern volatile unsigned char g_flag_update_ambient;
    static unsigned char s_div5 = 0;

    if (++s_div5 >= 5) {   // T4 200ms × 5 = 1s
        s_div5 = 0;
        g_flag_update_ambient = 1;
    }
}

/*******************************************************************************
 * 函数名称：无
 * 功能描述：DMA中断进行AD信号采集
 * 输入参数：无
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0               007                创建
 *******************************************************************************/
void __attribute__((interrupt,auto_psv)) _DMA0Interrupt(void)
{
    if(DmaBuffer == 0)
    {
        ProcessADCSamples(BufferA.Adc1Ch0);
        ProcessADCSamples(BufferA.Adc1Ch1);
        ProcessADCSamples(BufferA.Adc1Ch2);
        ProcessADCSamples(BufferA.Adc1Ch3);
        ProcessADCSamples(BufferA.Adc1Ch4);
        ProcessADCSamples(BufferA.Adc1Ch5);
        ProcessADCSamples(BufferA.Adc1Ch6);
        ProcessADCSamples(BufferA.Adc1Ch7);

        ProcessADCSamples(BufferA.Adc1Ch10);
        ProcessADCSamples(BufferA.Adc1Ch11);
        ProcessADCSamples(BufferA.Adc1Ch12);
        ProcessADCSamples(BufferA.Adc1Ch13);
        ProcessADCSamples(BufferA.Adc1Ch14);
        ProcessADCSamples(BufferA.Adc1Ch15);
    }
    else
    {
        ProcessADCSamples(BufferB.Adc1Ch0);
        ProcessADCSamples(BufferB.Adc1Ch1);
        ProcessADCSamples(BufferB.Adc1Ch2);
        ProcessADCSamples(BufferB.Adc1Ch3);
        ProcessADCSamples(BufferB.Adc1Ch4);
        ProcessADCSamples(BufferB.Adc1Ch5);
        ProcessADCSamples(BufferB.Adc1Ch6);
        ProcessADCSamples(BufferB.Adc1Ch7);

        ProcessADCSamples(BufferB.Adc1Ch10);
        ProcessADCSamples(BufferB.Adc1Ch11);
        ProcessADCSamples(BufferB.Adc1Ch12);
        ProcessADCSamples(BufferB.Adc1Ch13);
        ProcessADCSamples(BufferB.Adc1Ch14);
        ProcessADCSamples(BufferB.Adc1Ch15);
    }
    DmaBuffer ^= 1;
    _DMA0IF = 0;  //Clear the DMA0 Interrupt Flag
}
void ProcessADCSamples(unsigned int * AdcBuffer)
{
/* Do something with ADC Samples */
}

/*******************************************************************************
 * 函数名称：Init_T8
 * 功能描述：配置定时器寄存器，用于电机复位
 * 输入参数：
 * 输出参数：
 * 返回值  ：
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/20          V1.0                007                创建
 *******************************************************************************/
void Init_T8()
{
	TMR8 = 0;                       //the set value 5ms
	PR8  = 781;                     //    PR8  = 25000;
	T8CON = 0x8010;     			// 

   	IFS3bits.T8IF = 0;
   	IPC12bits.T8IP = 7;             //数值越高优先级越高
   	IEC3bits.T8IE = 1;              // 使能T8定时中断
}
void __attribute__((interrupt,auto_psv)) _T8Interrupt (void)
{
    IFS3bits.T8IF = 0;
    if(MotorXHomebuffer == 1){
        MOTORX_PWM = !MOTORX_PWM;
        PulseNum++;
    }
    if(MotorYHomebuffer == 1){
        MOTORY_PWM = !MOTORY_PWM;
        PulseNum++;
        if(HOMEY == 0){
            uihomeY++;      
        }        

    }

}
