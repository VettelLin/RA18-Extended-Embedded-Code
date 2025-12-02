#ifndef     PWM_H
#define     PWM_H

#ifdef  __TEMPCTRL_DEF
#define TEMPCTRLEXTERN
#else
#define TEMPCTRLEXTERN extern
#endif

#include    <stdio.h>
#include    <ctype.h>
#include    <stdlib.h>
#include	<math.h>
#include    <stdarg.h>
#include    <string.h>

#define RadiatorTemp        400
#define LoopChannel         6

TEMPCTRLEXTERN double dTemperature[14];
TEMPCTRLEXTERN unsigned int dTemperatureAD[14];
TEMPCTRLEXTERN unsigned int g_uiGetPWM[6];//获取当前输出的PWM值
TEMPCTRLEXTERN unsigned int PumpLPwm;
TEMPCTRLEXTERN unsigned int g_usTlimit;//散热片温度保护阈值，当制冷液缺失或其他情况导致散热片温度升高超过该阈值时，系统进入保护机制。
TEMPCTRLEXTERN unsigned int DA_FAM,DA_VIC,DA_ROX,DA_CY5;//MPPC默认增益


typedef struct _TEMPCHN_{
    double fTargetTemperature;
    double fCurrentTemperature;
    double fBlockTargetTemp;
    double fTubeTargetTemp;
    float fTargetSpeed;
    float fCurrentSpeed;
    long fHoldPWM;
    long MAXPWM;
    long lSetPWM;
    unsigned int timer0;  //PID温度调制过冲时间
    float HOTtemp; //PID温度调制升温过冲温度
    float CODEtemp;//PID温度调制降温过冲温度
    unsigned char cCtrlMode;
    unsigned char cHeatOrRefrig;
    unsigned char cBlockTempAriv,cBlockFirstAriv;//
    unsigned char PeltierOvertempCnter,TimerForPeltier;
    unsigned char cTubeTempAriv;//
    unsigned char cOverTempCnter;//
    unsigned char FallingTempCter;
    unsigned char cTubeMode;//0: block; 1:tube ;   default->tube
    
    unsigned char cPeltierRun;
}TEMPCHN;
 TEMPCTRLEXTERN TEMPCHN TempChn[7];

typedef struct __TEMPPARA{
    double fHwK1;
    double fHwK2;
    double fHwB;
    float fK1;
    float fK2;
    float fB;
    float TTk1;
    float TTk2;
    float TTb;
    double fSum;
    double fErr;
    double fErrLast;
    double fDerr;
    double fVlSum;
    float fVlOutP;
    float fVlOut;
    float fVlOutR;
    short iKp[3];
    short iKi[3];
    short iKd[3];
    float fPowerCoef;
    float fPowerCoefdown;
}TEMPPARA;
 TEMPCTRLEXTERN TEMPPARA TempPara[7];

#define MODEMRANGE          1 //pcr调制温差范围
#define TUBERANGE               3
#define TUBEADD               2 // 9//2//4//2
#define TUBESUB                2 //10//4//5//3

TEMPCTRLEXTERN unsigned int ADC7606Buff[14][25],Bubble_ADC7606Buff[14][25];
TEMPCTRLEXTERN unsigned int Target_temp,Target_temp1,Target_temp2;
TEMPCTRLEXTERN unsigned int Real_temp[8];
TEMPCTRLEXTERN unsigned char Temp_count;
TEMPCTRLEXTERN unsigned char Temp_count1;
TEMPCTRLEXTERN double g_dTarget_temp;

TEMPCTRLEXTERN unsigned int CAPTarget_temp[2];
TEMPCTRLEXTERN unsigned int CAPTarget_temp1[2];
TEMPCTRLEXTERN double CAPReal_temp[2];
TEMPCTRLEXTERN float CAPTk[2],CAPTTk[2];
TEMPCTRLEXTERN float CAPTb[2],CAPTTb[2];


TEMPCTRLEXTERN void PeltierCtrler(void);
TEMPCTRLEXTERN void CAPPeltierCtrler(void);
TEMPCTRLEXTERN void SetPWM(unsigned char ucChannel ,long uiDuty);
TEMPCTRLEXTERN void InitPWM(void);
TEMPCTRLEXTERN void InitTempCtlr(void);
TEMPCTRLEXTERN unsigned char ScheduleOperate(unsigned char chn);
#endif

