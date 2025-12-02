
// DSPIC33EP512MU810 Configuration Bit Settings
// 'C' source line config statements
// FGS
#pragma config GWRP = OFF               // General Segment Write-Protect bit (General Segment may be written)
#pragma config GSS = OFF                // General Segment Code-Protect bit (General Segment Code protect is disabled)
#pragma config GSSK = OFF               // General Segment Key bits (General Segment Write Protection and Code Protection is Disabled)

// FOSCSEL
#pragma config FNOSC = PRI              // Initial Oscillator Source Selection bits (Primary Oscillator (XT, HS, EC))
#pragma config IESO = ON                // Two-speed Oscillator Start-up Enable bit (Start up device with FRC, then switch to user-selected oscillator source)

// FOSC
#pragma config POSCMD = XT              // Primary Oscillator Mode Select bits (XT Crystal Oscillator Mode)
#pragma config OSCIOFNC = ON            // OSC2 Pin Function bit (OSC2 is general purpose digital I/O pin)
#pragma config IOL1WAY = ON             // Peripheral pin select configuration (Allow only one reconfiguration)
#pragma config FCKSM = CSECMD           // Clock Switching Mode bits (Clock switching is enabled,Fail-safe Clock Monitor is disabled)

// FWDT
#pragma config WDTPOST = PS32768        // Watchdog Timer Postscaler bits (1:32,768)
#pragma config WDTPRE = PR128           // Watchdog Timer Prescaler bit (1:128)
#pragma config PLLKEN = ON              // PLL Lock Wait Enable bit (Clock switch to PLL source will wait until the PLL lock signal is valid.)
#pragma config WINDIS = OFF             // Watchdog Timer Window Enable bit (Watchdog Timer in Non-Window mode)
#pragma config FWDTEN = OFF             // Watchdog Timer Enable bit (Watchdog timer enabled/disabled by user software)

// FPOR
#pragma config FPWRT = PWR128           // Power-on Reset Timer Value Select bits (128ms)
#pragma config BOREN = OFF              // Brown-out Reset (BOR) Detection Enable bit (BOR is disabled)
#pragma config ALTI2C1 = OFF            // Alternate I2C pins for I2C1 (SDA1/SCK1 pins are selected as the I/O pins for I2C1)
#pragma config ALTI2C2 = OFF            // Alternate I2C pins for I2C2 (SDA2/SCK2 pins are selected as the I/O pins for I2C2)

// FICD
#pragma config ICS = PGD2               // ICD Communication Channel Select bits (Communicate on PGEC2 and PGED2)
#pragma config RSTPRI = PF              // Reset Target Vector Select bit (Device will obtain reset instruction from Primary flash)
#pragma config JTAGEN = OFF             // JTAG Enable bit (JTAG is disabled)

// FAS
#pragma config AWRP = OFF               // Auxiliary Segment Write-protect bit (Aux Flash may be written)
#pragma config APL = OFF                // Auxiliary Segment Code-protect bit (Aux Flash Code protect is disabled)
#pragma config APLK = OFF               // Auxiliary Segment Key bits (Aux Flash Write Protection and Code Protection is Disabled)

#include "ABIS_User.h"
 unsigned char VersionNumber[16]="PS2307030233";//固件版本号
 unsigned char HardwareVersionNumber[16]="1001220425230703";//硬件版本号
 
 
 // 可选：若头文件里已声明就不用重复
extern volatile unsigned char g_flag_update_ambient;
extern void Ambient_UpdateOnce(void);

int main(void) {   
    unsigned int i;
    int iAD_buff[8];
    
    System_Init();
    POWER_STU1 = 1;//初始化系统电源灯常亮
    FANOC_Set(3,g_tEE.uiFanLPwm);     //风扇初始化低速
    for(i=0;i<5;i++){
        STU1 = ~STU1;
        STU2 = ~STU2;
        Delay_ms(100);
    } 
    
    for(i=0;i<16;i++){
        EE_write(0x30+i,VersionNumber[i]);  //写入固件版本号
        Delay_ms(10);
    }
    for(i=0;i<16;i++){
        EE_write(0x20+i,HardwareVersionNumber[i]);  //写入硬件版本号
        Delay_ms(10);
    }  
    
    
    CalculateSModeLineX(g_uiMotorXPeriod, g_tEE.uiXPulseAcc, MOTORX_FREQMAX, MOTORX_FREQMIN, MOTORX_XFLEXIBLE); 
    CalculateSModeLineY(g_uiMotorYPeriod, MOTORY_ACC, MOTORY_FREQMAX, MOTORY_FREQMIN, MOTORY_XFLEXIBLE); 
    MotorXHome(g_tEE.uiXPulseHome,g_tEE.uiXSpeedHome,g_tEE.uiXSpeedLeave);
    Delay_ms(1000);
    MotorYHome(g_tEE.uiYPulseHome,g_tEE.uiYSpeedHome,g_tEE.uiYSpeedLeave);
    Delay_ms(1000);
    MotorXScan(g_tEE.uiXPulseScan, 1, g_tEE.uiXSpeedScan);
    Delay_ms(1000);
    MotorXHome(g_tEE.uiXPulseHome,g_tEE.uiXSpeedHome,g_tEE.uiXSpeedLeave);
    Delay_ms(1000);
    MotorYHome(g_tEE.uiYPulseHome,g_tEE.uiYSpeedHome,g_tEE.uiYSpeedLeave);    
    
    for(i=0;i<6;i++){
        TempChn[i].cPeltierRun = 0;             //屏蔽加热功能
    }
    Alldata = 0;                                //扫描变量初始化
    g_ucMPPCtemp = 0;
    
    if(g_usEERadiatorOvertemp >= 0)g_usEERadiatorOvertemp = 0;
    if(g_usEERadiatorOvertemp < 0)g_usEERadiatorOvertemp = 00;    

    for (i = 0; i < 6; i++) {                   //上电默认60℃
        TempChn[i].fBlockTargetTemp =0;
        
        TempChn[i].cPeltierRun = 1;
        ScheduleOperate(i);
    }
    
    CAPTarget_temp[0] = g_tEE.CAPTarget_temp[0];
    CAPTarget_temp[1] = g_tEE.CAPTarget_temp[1]; 
    for(i=0;i<2;i++)
    {
        CNVSTADC7606();
        while (ADBUSY);
        for(i=0;i<8;i++)
        {
            iAD_buff[i] = RdADC7606();
        } 
    }   
    
    g_ucSTATE_RUN =1;//初始化默认仪器状态空闲
    g_ucSTATE_CAP = 0;//开机默认热盖温度不到温
 
while(1){
    /* ★ 每 ~1s 由 T4 中断置位一次，主循环读一次环境温度（会阻塞 ~750ms） */
    if (g_flag_update_ambient){
        g_flag_update_ambient = 0;
        Ambient_UpdateOnce();           // 读取 DS18B20，更新 g_ambient_x100
    }

    /* 你的原逻辑：UART 处理 */
    if(g_ucUART1_flag == 1){  
        Uart1_Ack();
    }
}

}
