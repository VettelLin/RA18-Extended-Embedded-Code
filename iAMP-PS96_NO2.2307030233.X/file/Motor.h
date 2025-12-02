#ifndef __MOTOR1_H
#define	__MOTOR1_H

#ifdef  __MOTOR1_DEF
#define EXTERN_MOTOR1
#else
#define EXTERN_MOTOR1 extern
#endif

#define		FORWARD		1
#define		REVERSAL	0
#define		LEDOFF      0	     
#define		LEDON       1

#define     MOTXMAXSTEP       20000
#define     MOTYMAXSTEP       120000
#define     MOTZMAXSTEP       20000

#define     MOTTIMER         500         //3s

#define		MOTORX_PWM		 _LATG0   
#define     MOTORX_DIR       _LATG1    

#define		MOTORY_PWM		 _LATG8    
#define     MOTORY_DIR       _LATG9    

#define		MOTORZ_PWM		 _LATG6    
#define     MOTORZ_DIR       _LATG7   

/*电机复位指令定义*/
#define     HOMEX             !_RJ8
#define     HOMEY              _RH2
#define     HOMEZ              _RB8

#define		MOTORX_ACCLTH	   (unsigned int)600   //加速度脉冲数限值
#define     MOTORX_ACC         (unsigned int)600    //加速脉冲数
#define     MOTORX_FREQMAX     (unsigned int)33000   //电机运行的最大速度
#define     MOTORX_FREQMIN     (unsigned int)2000    //电机运行的起跳速度
#define     MOTORX_XFLEXIBLE   (float)6              //x轴的压缩系数

#define		MOTORY_ACCLTH	   (unsigned int)2100    //加速度脉冲数限值
#define     MOTORY_ACC         (unsigned int)2000    //加速脉冲数
#define     MOTORY_FREQMAX     (unsigned int)33000   //电机运行的最大速度
#define     MOTORY_FREQMIN     (unsigned int)2000    //电机运行的起跳速度
#define     MOTORY_XFLEXIBLE   (float)6              //x轴的压缩系数

#define		MOTORZ_ACCLTH	   (unsigned int)2100    //加速度脉冲数限值
#define     MOTORZ_ACC         (unsigned int)2000    //加速脉冲数
#define     MOTORZ_FREQMAX     (unsigned int)33000   //电机运行的最大速度
#define     MOTORZ_FREQMIN     (unsigned int)2000    //电机运行的起跳速度
#define     MOTORZ_XFLEXIBLE   (float)6              //x轴的压缩系数


EXTERN_MOTOR1 unsigned char KongWei,HangHao;
EXTERN_MOTOR1 int MOTSpeedTimer;            //电机运行超时
EXTERN_MOTOR1  unsigned int uihomeY;
/*电机运行参数定义*/
      
EXTERN_MOTOR1 unsigned int g_uiAccIndex ;               //电机加速过程中的变量
EXTERN_MOTOR1 unsigned long int g_uliRunningPulse ;     //电机运行过程中的脉冲记录
EXTERN_MOTOR1 unsigned long int g_uliPulseCount ;       //电机期望运行的脉冲数
EXTERN_MOTOR1 unsigned int g_uiMotorXPeriod[MOTORX_ACC];
EXTERN_MOTOR1 unsigned int g_uiMotorYPeriod[MOTORY_ACC];
EXTERN_MOTOR1 unsigned int g_uiMotorZPeriod[MOTORZ_ACC];


EXTERN_MOTOR1 unsigned long int PulseNum;
EXTERN_MOTOR1 unsigned char Motstep;

EXTERN_MOTOR1 unsigned char PCR_MOTOR1,PCR_MOTOR2;
EXTERN_MOTOR1 unsigned char ucMOTOR_DIR;
EXTERN_MOTOR1 unsigned int uiSpeed;
EXTERN_MOTOR1 long g_lPulse;

EXTERN_MOTOR1 unsigned int MotMovePlus;                                   //电机运行脉冲
EXTERN_MOTOR1 unsigned int MOTXSpeed,MOTYSpeed;                           //电机运行速度
EXTERN_MOTOR1 unsigned int MOTXHomeSpeed,MOTYHomeSpeed;                   //电机复位速度

EXTERN_MOTOR1 unsigned char DglLedbuf;
EXTERN_MOTOR1 unsigned char Alldata;

EXTERN_MOTOR1 unsigned char MotorXHomebuffer,g_ucMotorXFinishFlag;//电机复位标志位，电机运行完成标志位
EXTERN_MOTOR1 unsigned char MotorYHomebuffer,g_ucMotorYFinishFlag;
EXTERN_MOTOR1 unsigned char MotorZHomebuffer,g_ucMotorZFinishFlag;

EXTERN_MOTOR1 struct MotorParam g_tMotorParam;
struct MotorParam{
    unsigned char ucXDirection;         //X电机的运动方向记录
    unsigned int  uiXSpeed;             //X电机的速度
    unsigned long int ulXiPosition;     //X电机的绝对位置变量
    unsigned long int ulXiAccPulse;     //X电机需要加速的脉冲数
    unsigned long int ulXiConstPulse;   //X电机匀速运动的脉冲数
    
    unsigned char ucYDirection;         //Y电机的运动方向记录
    unsigned int  uiYSpeed;             //Y电机的速度
    unsigned long int ulYiPosition;     //Y电机的绝对位置变量
    unsigned long int ulYiAccPulse;     //Y电机需要加速的脉冲数
    unsigned long int ulYiConstPulse;   //Y电机匀速运动的脉冲数
    
    unsigned char ucZDirection;         //Z电机的运动方向记录
    unsigned int  uiZSpeed;             //Z电机的速度
    unsigned long int ulZiPosition;     //Z电机的绝对位置变量
    unsigned long int ulZiAccPulse;     //Z电机需要加速的脉冲数
    unsigned long int ulZiConstPulse;   //Z电机匀速运动的脉冲数

};

EXTERN_MOTOR1 void CalculateSModeLineX( unsigned int * period, unsigned int len, unsigned int fre_max, unsigned int fre_min, float flexible);
EXTERN_MOTOR1 void CalculateSModeLineY( unsigned int * period, unsigned int len, unsigned int fre_max, unsigned int fre_min, float flexible);
//EXTERN_MOTOR1 void CalculateSModeLineZ( unsigned int * period, unsigned int len, unsigned int fre_max, unsigned int fre_min, float flexible);
EXTERN_MOTOR1 void InitMotorXPWM();
EXTERN_MOTOR1 void SetMotorX(unsigned long int Pulses,unsigned int spd,unsigned long int *AccPLS,unsigned long int *constVPLS);
EXTERN_MOTOR1 void MotorXHome(unsigned int pulseoffset,unsigned int MOVEspd,unsigned int LEAVspd );
EXTERN_MOTOR1 void MotorXMove(unsigned long int pulse,unsigned char dir,unsigned int spd);
EXTERN_MOTOR1 void MotorXScan(unsigned long int pulse,unsigned char dir,unsigned int spd);
EXTERN_MOTOR1 void MotorXMoveTo(unsigned long int pulse,unsigned int spd);

EXTERN_MOTOR1 void InitMotorYPWM();
EXTERN_MOTOR1 void SetMotorY(unsigned long int Pulses,unsigned int spd,unsigned long int *AccPLS,unsigned long int *constVPLS);
EXTERN_MOTOR1 void MotorYHome(unsigned int pulseoffset,unsigned int MOVEspd,unsigned int LEAVspd );
EXTERN_MOTOR1 void MotorYMove(unsigned long int pulse,unsigned char dir,unsigned int spd);
EXTERN_MOTOR1 void MotorYScan(unsigned long int pulse,unsigned char dir,unsigned int spd);
EXTERN_MOTOR1 void MotorYMoveTo(unsigned long int pulse,unsigned int spd);

//EXTERN_MOTOR1 void SetMotorZ(unsigned long int Pulses,unsigned int spd,unsigned long int *AccPLS,unsigned long int *constVPLS);
//EXTERN_MOTOR1 void MotorZHome(unsigned int pulseoffset,unsigned int MOVEspd,unsigned int LEAVspd );
//EXTERN_MOTOR1 void MotorZMove(unsigned long int pulse,unsigned char dir,unsigned int spd);
//EXTERN_MOTOR1 void MotorZScan(unsigned long int pulse,unsigned char dir,unsigned int spd);
//EXTERN_MOTOR1 void MotorZMoveTo(unsigned long int pulse,unsigned int spd);
// unsigned int PulseNum;
// unsigned int SampleStart,SampleEnd;

#endif	/* MOTOR_H */

