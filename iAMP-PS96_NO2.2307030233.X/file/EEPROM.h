#ifndef __EEPROM_H
#define	__EEPROM_H

#ifdef  __EEPROM_DEF
#define EXTERN_EEPROM
#else
#define EXTERN_EEPROM extern
#endif
/*EEPROM引脚定义*/
#define	 SCL 	_LATK11      //SCL
#define	 SDA	_LATK12      //SDA

EXTERN_EEPROM struct EEPROM g_tEE;
struct EEPROM{
    unsigned int uiXPulseHome;          //X轴0偏移量
    unsigned int uiXSpeedMax;           //X轴最大频率
    unsigned int uiXSpeedMin;           //X轴起跳频率
    unsigned int uiXSpeedScan;          //X轴扫描频率
    unsigned int uiXSpeedHome;          //X轴复位频率   
    unsigned int uiXPulseAcc;           //X轴加减速脉冲总个数
    unsigned int uiXPulseMax;           //X轴最大行程
    unsigned int uiXPulseScan;          //X轴扫描脉冲数
    unsigned int uiXPulseLock;          //X轴运输锁位置
    unsigned int uiXSpeedLeave;         //X轴回退速度
    
    unsigned int uiYPulseHome;          //Y轴0偏移量
    unsigned int uiYSpeedMax;           //Y轴最大频率
    unsigned int uiYSpeedMin;           //Y轴起跳频率
    unsigned int uiYSpeedScan;          //Y轴扫描频率
    unsigned int uiYSpeedHome;          //Y轴复位频率   
    unsigned int uiYPulseAcc;           //Y轴加减速脉冲总个数
    unsigned int uiYPulseMax;           //Y轴最大行程
    unsigned int uiYPulseScan;          //Y轴扫描脉冲数
    unsigned int uiYPulseLock;          //Y轴运输锁位置
    unsigned int uiYSpeedLeave;         //Y轴回退速度
    unsigned int uiYSpeedTo;            //Y轴移动到速度
    
    
    
    unsigned int uiFanHPwm;             //风扇高速
    unsigned int uiFanLPwm;             //风扇低速
    unsigned int uiMAXPWM;              //功率上限
    unsigned int CAPTemp_PCR;           //实验过程中热盖温度
    unsigned int CAPTarget_temp[2];     //开机默认热盖温度
    
    float FAM_MPPCTk1,FAM_MPPCTk2,FAM_MPPCTb1;      //FAM温度补偿
    float VIC_MPPCTk1,VIC_MPPCTk2,VIC_MPPCTb1;      //VIC温度补偿
    float ROX_MPPCTk1,ROX_MPPCTk2,ROX_MPPCTb1;      //ROX温度补偿
    float CY5_MPPCTk1,CY5_MPPCTk2,CY5_MPPCTb1;      //CY5温度补偿
    float CY6_MPPCTk1,CY6_MPPCTk2,CY6_MPPCTb1;      //CY6温度补偿
    float _390_MPPCTk1,_390_MPPCTk2,_390_MPPCTb1;   //390温度补偿
    
    short FAM_MPPCB;//范围±32767
    short VIC_MPPCB;
    short ROX_MPPCB;
    short CY5_MPPCB;
    short CY6_MPPCB;
    short _390_MPPCB;
};





extern void EE_delay(unsigned int cter);
extern void EE_start();
extern void EE_stop();
extern void EE_sent(unsigned char temp);
extern unsigned char EE_receive(unsigned char data);
extern void EE_write(unsigned long addr,unsigned char data);
extern unsigned char EE_read(unsigned long addr);
extern void EE_StrWrite(unsigned long addr,unsigned char *data,unsigned int len);
extern void EE_StrRead(unsigned long addr,unsigned char *data,unsigned int len);
extern void Read_Sys_EE(unsigned long addr);
extern void Read_EE();
extern void Read_Sys_EE_01();
extern void Read_Sys_EE_02();
extern void Read_Sys_EE_03();
extern void Read_Sys_EE_05();
extern void Read_Sys_EE_06();
extern void Read_Sys_EE_07();
extern void Read_Sys_EE_FAMK();
extern void Read_Sys_EE_VICK();
extern void Read_Sys_EE_ROXK();
extern void Read_Sys_EE_CY5K();
extern void Read_Sys_EE_CY6K();
extern void Read_Sys_EE_390K();
extern void Read_Sys_EE_B();

#endif	/* XC_HEADER_TEMPLATE_H */

