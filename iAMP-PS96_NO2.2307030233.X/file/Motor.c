#define  __MOTOR1_DEF
#include "ABIS_User.h"
/*******************************************************************************
 * 函数名称：CalculateSModeLine
 * 功能描述：电机S型曲线算法 ORINGINAL
 * 输入参数：MOTORX_ACCLTH加速度脉冲数限值；MOTORX_ACC加速脉冲数
             MOTORX_FREQMAX电机运行的最大速度；MOTORX_FREQMIN电机运行的起跳速度；
             MOTORX_XFLEXIBLE x轴的压缩系数；
 * 输出参数：g_uiMotorXPeriod[MOTORX_ACC]S型曲线周期
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0                007                创建
 *******************************************************************************/
void CalculateSModeLineX( unsigned int * period, unsigned int len, unsigned int fre_max, unsigned int fre_min, float flexible)
{
	int i,ttt;
	float deno ;
	float melo ;
	float fre;
	float Fdelt = fre_max-fre_min;
	if(len>MOTORX_ACCLTH) len=MOTORX_ACCLTH;
	for(i=0; i<len; i++){
		melo = flexible * (2.0*i/len-1);                                        
		deno = 1.0 / (1 + expf(-melo));                                         
		fre = Fdelt * deno + fre_min;
		ttt=period[i] = (unsigned short)(625000.0/fre);                         
    }
}
void CalculateSModeLineY( unsigned int * period, unsigned int len, unsigned int fre_max, unsigned int fre_min, float flexible)
{
	int i,ttt;
	float deno ;
	float melo ;
	float fre;
	float Fdelt = fre_max-fre_min;
	if(len>MOTORY_ACCLTH) len=MOTORY_ACCLTH;
	for(i=0; i<len; i++){
		melo = flexible * (2.0*i/len-1);                                        
		deno = 1.0 / (1 + expf(-melo));                                         
		fre = Fdelt * deno + fre_min;
		ttt=period[i] = (unsigned short)(625000.0/fre);                         
    }
}

/*******************************************************************************
 * 函数名称：InitMotorPWM
 * 功能描述：配置引脚为OC引脚，用于电机控制，
 *           T1用于MotorX周期控制，开启中断功能
 *           T2用于MotorX周期控制，开启中断功能
 * 输入参数：无
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0                007                创建
 *******************************************************************************/
void InitMotorXPWM(void){
    _RP112R = 0x10;               //step引脚映射为OC1
    OC1CON1 = 0;
    OC1CON2 = 0;                  /* It is a good practice to initially clear the control bits */
    OC1CON1bits.OCTSEL = 0x07;    /* This selects the peripheral clock as the clock input to the OCmodule */
    OC1R = 30000;                 /* This is just a typical number, user must calculate based on thewaveform requirements and the system clock */
    OC1RS = 30000;
    T1CON = 0;
    T1CONbits.TCKPS = 2;          //预分频1:64
    PR1 = 60000;                  /* Determines the period */
    OC1CON2bits.SYNCSEL = 0x0B;   /* TMR1 is the sync source */
    OC1CON1bits.OCM = 5;          /* This selects the Continuous Pulse mode*/
    T1CONbits.TON = 0;            /* OC1TMR does not run until the sync source is switched on */
    IEC0bits.T1IE = 1;            // Timer1 中断允许位 1 = 允许中断请求
    IFS0bits.T1IF = 0;
    IPC0bits.T1IP = 7;
}

void InitMotorYPWM(void){
    _RP120R = 0x11;               //step引脚映射为OC2
    OC2CON1 = 0;
    OC2CON2 = 0;                  /* It is a good practice to initially clear the control bits */
    OC2CON1bits.OCTSEL = 0x07;    /* This selects the peripheral clock as the clock input to the OCmodule */
    OC2R = 30000;                 /* This is just a typical number, user must calculate based on thewaveform requirements and the system clock */
    OC2RS = 30000;
    T2CON = 0;
    T2CONbits.TCKPS = 2;          //预分频1:64
    PR2 = 60000;                  /* Determines the period */
    OC2CON2bits.SYNCSEL = 0x0C;   /* TMR2 is the sync source */
    OC2CON1bits.OCM = 5;          /* This selects the Continuous Pulse mode*/
    T2CONbits.TON = 0;            /* OC2TMR does not run until the sync source is switched on */
    IEC0bits.T2IE = 1;            // Timer2 中断允许位 1 = 允许中断请求
    IFS0bits.T1IF = 0;
    IPC1bits.T2IP = 7;
}

/*******************************************************************************
 * 函数名称：SetMotor
 * 功能描述：电机运动过程中加速、匀速、减速各阶段脉冲数计算
 * 输入参数：Pulses 总运动脉冲数；spd 匀速速度；       
 * 输出参数： *AccPLS 加速脉冲数；*constVPLS减速脉冲数
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0                007                创建
 *******************************************************************************/
void SetMotorX(unsigned long int Pulses,unsigned int spd,unsigned long int *AccPLS,unsigned long int *constVPLS)
{
    unsigned int i;
    unsigned int Prd;
    Prd = 625000 / spd; //周期计算,64预分频
    for (i = 0; i < MOTORX_ACC; i++) {
        if ((Prd < g_uiMotorXPeriod[i])&&(Prd >= g_uiMotorXPeriod[i + 1])) {
            *AccPLS = i + 1;
            break;
        } else if (Prd == g_uiMotorXPeriod[i]) {
            *AccPLS = i;
            break;
        }
    }
    if (Pulses >= *AccPLS + *AccPLS) {
        *constVPLS = Pulses - *AccPLS;       //加速+ 匀速+减速过程,到减速前脉冲数
    } else if (Pulses < *AccPLS + *AccPLS) { //脉冲太少，加速不到应用速度，只能按照加速减速过程对称处理。
        *AccPLS = Pulses / 2;
        *constVPLS = *AccPLS;
	}	
}
void SetMotorY(unsigned long int Pulses,unsigned int spd,unsigned long int *AccPLS,unsigned long int *constVPLS)//spd 脉冲频率
{
    unsigned int i;
    unsigned int Prd;
    Prd = 625000 / spd; //周期计算,64预分频
    for (i = 0; i < MOTORY_ACC; i++) {
        if ((Prd < g_uiMotorYPeriod[i])&&(Prd >= g_uiMotorYPeriod[i + 1])) {
            *AccPLS = i + 1;
            break;
        } else if (Prd == g_uiMotorYPeriod[i]) {
            *AccPLS = i;
            break;
        }
    }
    if (Pulses >= *AccPLS + *AccPLS) {
        *constVPLS = Pulses - *AccPLS;       //加速+ 匀速+减速过程,到减速前脉冲数
    } else if (Pulses < *AccPLS + *AccPLS) { //脉冲太少，加速不到应用速度，只能按照加速减速过程对称处理。
        *AccPLS = Pulses / 2;
        *constVPLS = *AccPLS;
	}	
}
/*******************************************************************************
 * 函数名称：MotorHome
 * 功能描述：使用定时器电机复位
 * 输入参数：pulseoffset 回出光电脉冲数；MOVEspd 复位速度；LEAVspd 回退速度
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0                007                创建
 *******************************************************************************/
void MotorXHome(unsigned int pulseoffset,unsigned int MOVEspd,unsigned int LEAVspd )
{
	unsigned int Freq;
    unsigned long ulhomeXnum;
    
    ulhomeXnum = (unsigned long)g_tEE.uiXPulseMax;
    ulhomeXnum = ulhomeXnum*2; 	    
    MotorXHomebuffer = 1;
    MotorYHomebuffer = 0;
    MotorZHomebuffer = 0;
    OC1CON1 = 0; 
	Delay_ms(2);

    TMR8=0;
	PulseNum=0;
    if(HOMEX == 0){
        MOTORX_DIR = FORWARD;
        Freq=5000000/LEAVspd;
        TMR8=0;
        PR8=Freq;
        IFS3bits.T8IF = 0;
        T8CONbits.TON=1;
        while(!HOMEX){
            if(PulseNum > ulhomeXnum) break;
        }
        T8CONbits.TON=0;
        MOTORX_PWM=0;
    }else{
        MOTORX_DIR = REVERSAL;//close to the home sensor
        Freq=5000000/MOVEspd;//half period
        TMR8=0;
        PR8=Freq;
        IFS3bits.T8IF = 0;
        T8CONbits.TON=1;
        while(PulseNum < ulhomeXnum){ 
            if(!HOMEX) 
                break;//hepened to 0
        }
        T8CONbits.TON=0;
        
        Freq=5000000/LEAVspd;//half period
        TMR8=0;
        PR8=Freq;
        IFS3bits.T8IF = 0;
        T8CONbits.TON=1;
        PulseNum=0;
        
        while(PulseNum <= 100 * 2);//回退过冲脉冲
        T8CONbits.TON=0;
        
        MOTORX_DIR = FORWARD;//close to the home sensor

        Freq=5000000/LEAVspd;//half period
        TMR8=0;
        PR8=Freq;
        IFS3bits.T8IF = 0;
        T8CONbits.TON=1;
        PulseNum=0;
        while(HOMEX==0){
            if(PulseNum >= ulhomeXnum) break;//Leave the sensor to 1，出光电
        }
        T8CONbits.TON=0;
        MOTORX_PWM=0;
    }
	MOTORX_DIR = FORWARD;//close to the home sensor
    
    Freq=5000000/MOVEspd;//half period
    TMR8=0;
    PR8=Freq;
    IFS3bits.T8IF = 0;
    T8CONbits.TON=1;
    PulseNum=0;
    while(HOMEX == 0){
        if(PulseNum >= pulseoffset*2 ) break;//Leave the sensor to 1，出光电后过冲脉冲
    }
    T8CONbits.TON=0;
    MOTORX_PWM=0;

	OC1CON1bits.OCM = 5;
    OC1CON1bits.OCTSEL = 0x07; 
    g_uliRunningPulse = 0;
    g_uiScanPulseX = 0;
	g_tMotorParam.ulXiPosition =0;
	Delay_ms(10);
}

void MotorYHome(unsigned int pulseoffset,unsigned int MOVEspd,unsigned int LEAVspd )
{
	unsigned int Freq;
    unsigned long ulhomeYnum;
    ulhomeYnum = (unsigned long)80000;
    ulhomeYnum = ulhomeYnum*2;    
	OC2CON1 = 0;  
    MotorXHomebuffer = 0;
    MotorYHomebuffer = 1;
    MotorZHomebuffer = 0;
	Delay_ms(2);
	
    TMR8=0;
	PulseNum=0;
    if(HOMEY == 0){
        MOTORY_DIR = FORWARD;//LEAVE to the home sensor
        
        Freq=5000000/LEAVspd;//half period
        TMR8=0;
        PR8=Freq;
        IFS3bits.T8IF = 0;
        T8CONbits.TON=1;
        while(!HOMEY){
            if(PulseNum > ulhomeYnum) break;
        }
        T8CONbits.TON=0;
        MOTORY_PWM=0;
    }else{
        MOTORY_DIR = REVERSAL;//close to the home sensor
        Freq=5000000/MOVEspd;//half period
        TMR8=0;
        PR8=Freq;
        IFS3bits.T8IF = 0;
        T8CONbits.TON=1;
        uihomeY = 0;
        while(PulseNum < ulhomeYnum){
            if(HOMEY == 0){
                if(uihomeY > 100){
                    uihomeY = 0;
                    break;   
                }
            }
            else{
                   uihomeY = 0; 
                }
            
        }
        T8CONbits.TON=0;
        
        Freq=5000000/LEAVspd;//half period
        TMR8=0;
        PR8=Freq;
        IFS3bits.T8IF = 0;
        T8CONbits.TON=1;
        PulseNum=0;
        
        while(PulseNum <= 100 * 2);//回退过冲脉冲20
        T8CONbits.TON=0;
        
        MOTORY_DIR = FORWARD;//close to the home sensor
        Freq=5000000/LEAVspd;//half period
        TMR8=0;
        PR8=Freq;
        IFS3bits.T8IF = 0;
        T8CONbits.TON=1;
        PulseNum=0;
        while(HOMEY==0){
            if(PulseNum >= ulhomeYnum) break;//Leave the sensor to 1，出光电
        }
        T8CONbits.TON=0;
        MOTORY_PWM=0;
    }
	MOTORY_DIR = FORWARD;//close to the home sensor    
    Freq=5000000/MOVEspd;//half period
    TMR8=0;
    PR8=Freq;
    IFS3bits.T8IF = 0;
    T8CONbits.TON=1;
    PulseNum=0;
    while(HOMEY){
        if(PulseNum >= pulseoffset*2 ) break;//Leave the sensor to 1，出光电后过冲脉冲
    }
    T8CONbits.TON=0;
    MOTORY_PWM=0;

	OC2CON1bits.OCM = 5; /* This selects the Continuous Pulse mode*/
    OC2CON1bits.OCTSEL = 0x07; /* This selects the peripheral clock as the clock input to the OC*/
    g_uliRunningPulse = 0;
	g_tMotorParam.ulYiPosition =0;
	Delay_ms(10);
}

/*******************************************************************************
 * 函数名称：MotorXMoveTo 暂时没有调用
 * 功能描述：电机运行到
 * 输入参数：pulse 脉冲；Mspd 速度；
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0                007                创建
 *******************************************************************************/
void MotorXMoveTo(unsigned long int pulse,unsigned int spd)
{
    unsigned long int uliMotorPulse = 0;
    if(pulse > g_tMotorParam.ulXiPosition)
    {
        uliMotorPulse = pulse - g_tMotorParam.ulXiPosition;
        MotorXMove(uliMotorPulse,1,spd);
    }
    else if(pulse < g_tMotorParam.ulXiPosition)
    {
        uliMotorPulse = g_tMotorParam.ulXiPosition - pulse;
        MotorXMove(uliMotorPulse,0,spd);
    }
}
void MotorYMoveTo(unsigned long int pulse,unsigned int spd)
{
    unsigned long int uliMotorPulse = 0;
    if(pulse > g_tMotorParam.ulYiPosition)
    {
        uliMotorPulse = pulse - g_tMotorParam.ulYiPosition;
        MotorYMove(uliMotorPulse,1,spd);
    }
    else if(pulse < g_tMotorParam.ulYiPosition)
    {
        uliMotorPulse = g_tMotorParam.ulYiPosition - pulse;
        MotorYMove(uliMotorPulse,0,spd);
    }
}
/*******************************************************************************
 * 函数名称：MotorXMove
 * 功能描述：电机运行
 * 输入参数：pulse 脉冲；dir 运行方向；spd 速度；
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0                007                创建
 *******************************************************************************/
void MotorXMove(unsigned long int pulse,unsigned char dir,unsigned int spd)//spd --HZ
{       
    if(pulse ==0) return;
    g_tMotorParam.ucXDirection = dir;
    MOTORX_DIR = dir;
	if(spd < g_tEE.uiXSpeedMin)spd = g_tEE.uiXSpeedMin;
    if(spd > g_tEE.uiXSpeedMax)spd = g_tEE.uiXSpeedMax;
	g_uiAccIndex=0;
	g_uliRunningPulse=0;
    g_ucMotorXFinishFlag = 0;
    g_uliPulseCount = pulse;
	SetMotorX(pulse,spd,&(g_tMotorParam.ulXiAccPulse),&(g_tMotorParam.ulXiConstPulse));
	T1CONbits.TON=1;//on the T1
	while(!g_ucMotorXFinishFlag); //电机已经运行，等待PWMFinish判断电机运行完成
 
}
void MotorYMove(unsigned long int pulse,unsigned char dir,unsigned int spd)//spd --HZ
{       
    if(pulse ==0) return;

    g_tMotorParam.ucYDirection = dir;
    MOTORY_DIR = dir;
	if(spd < g_tEE.uiYSpeedMin)spd = g_tEE.uiYSpeedMin;
    if(spd > g_tEE.uiYSpeedMax)spd = g_tEE.uiYSpeedMax;
	g_uiAccIndex=0;
	g_uliRunningPulse=0;
    g_ucMotorYFinishFlag = 0;
    g_uliPulseCount = pulse;
	SetMotorY(pulse,spd,&(g_tMotorParam.ulYiAccPulse),&(g_tMotorParam.ulYiConstPulse));
	T2CONbits.TON=1;//on the T2
	while(!g_ucMotorYFinishFlag); //电机已经运行，等待PWMFinish判断电机运行完成
 
}

/*******************************************************************************
 * 函数名称：MotorXScan
 * 功能描述：带扫描电机运行
 * 输入参数：pulse 脉冲；dir 运行方向；spd 速度；
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08          V1.0                007                创建
 *******************************************************************************/
void MotorXScan(unsigned long int pulse,unsigned char dir,unsigned int spd)//spd --HZ
{
    unsigned char i;
    if(pulse ==0) return;
	MOTORX_DIR = dir;//close to the home sensor
    MOTORX_DIR_scan = dir;

    if (MOTORX_DIR_scan == 1) { //正向扫描孔位      
        for (i = 0; i < 6; i++) {
            g_uiScanFAM[i] = (1269.4 * i) + g_uiScanFAM_F1;
            g_uiScanVIC[i] = (1269.4 * i) + g_uiScanVIC_F1;
            g_uiScanROX[i] = (1269.4 * i) + g_uiScanROX_F1;
            g_uiScanCY5[i] = (1269.4 * i) + g_uiScanCY5_F1;
            g_uiScanCY6[i] = (1269.4 * i) + g_uiScanCY6_F1;
            g_uiScan390[i] = (1269.4 * i) + g_uiScan390_F1;
        }
        g_uiScanFAM[6] = 6924 + g_uiScanFAM_F1;
        g_uiScanVIC[6] = 6924 + g_uiScanVIC_F1;
        g_uiScanROX[6] = 6924 + g_uiScanROX_F1;
        g_uiScanCY5[6] = 6924 + g_uiScanCY5_F1;
        g_uiScanCY6[6] = 6924 + g_uiScanCY6_F1;
        g_uiScan390[6] = 6924 + g_uiScan390_F1;
        
    } else if(MOTORX_DIR_scan == 0) { //反向扫描孔位
        for (i = 0; i < 6; i++) {
            g_uiScanFAM[i] = (1269.4 * i) + g_uiScanFAM_F1 - g_uiFRPLS;
            g_uiScanVIC[i] = (1269.4 * i) + g_uiScanVIC_F1 - g_uiFRPLS;
            g_uiScanROX[i] = (1269.4 * i) + g_uiScanROX_F1 - g_uiFRPLS;
            g_uiScanCY5[i] = (1269.4 * i) + g_uiScanCY5_F1 - g_uiFRPLS;
            g_uiScanCY6[i] = (1269.4 * i) + g_uiScanCY6_F1 - g_uiFRPLS;
            g_uiScan390[i] = (1269.4 * i) + g_uiScan390_F1 - g_uiFRPLS;
        }
        g_uiScanFAM[6] = 6924 + g_uiScanFAM_F1 - g_uiFRPLS ;
        g_uiScanVIC[6] = 6924 + g_uiScanVIC_F1 - g_uiFRPLS;
        g_uiScanROX[6] = 6924 + g_uiScanROX_F1 - g_uiFRPLS;
        g_uiScanCY5[6] = 6924 + g_uiScanCY5_F1 - g_uiFRPLS;
        g_uiScanCY6[6] = 6924 + g_uiScanCY6_F1 - g_uiFRPLS;
        g_uiScan390[6] = 6924 + g_uiScan390_F1 - g_uiFRPLS;
    }else{};    
    if(Alldata==1){ //正常PCR采集数据	 
        CTRLLED1 = (DglLedbuf & 0x01) ? 1 : 0; //FAM
        CTRLLED2 = (DglLedbuf & 0x02) ? 1 : 0; //CY5
        CTRLLED3 = (DglLedbuf & 0x04) ? 1 : 0; //VIC
        CTRLLED4 = (DglLedbuf & 0x08) ? 1 : 0; //CY6
        CTRLLED5 = (DglLedbuf & 0x10) ? 1 : 0; //ROX
        CTRLLED6 = (DglLedbuf & 0x20) ? 1 : 0; //390

        g_ucFAMLED = CTRLLED1;
        g_ucVICLED = CTRLLED3;
        g_ucROXLED = CTRLLED5;
        g_ucCY5LED = CTRLLED2;
        g_ucCY6LED = CTRLLED4;
        g_uc390LED = CTRLLED6;

        ADC7606Enable = 1;
        FAMData_num  = 0;
        VICData_num  = 0;
        ROXData_num  = 0;
        CY5Data_num  = 0;
        CY6Data_num  = 0;
        _390Data_num = 0;
        TEMP_num = 0;                                                    

    }else{                                                                      //采集全数据用
        if(FAMLED == 1)      MPPCnum = 0;
        else if(VICLED == 1) MPPCnum = 1;     
        else if(ROXLED == 1) MPPCnum = 2;
        else if(CY5LED == 1) MPPCnum = 3;
        else if(CY6LED == 1) MPPCnum = 4;   
        else if(_390LED == 1)MPPCnum = 5;                         
        Motstep     = 0;
        FAMData_num = 3;
    } 
	if(spd<g_tEE.uiXSpeedMin) spd=g_tEE.uiXSpeedMin;
	g_uiAccIndex         = 0;
	g_uliRunningPulse    = 0;                                                   //记录当前脉冲值
    g_ucMotorXFinishFlag = 0;
    g_uliPulseCount = pulse;
	SetMotorX(pulse,spd,&(g_tMotorParam.ulXiAccPulse),&(g_tMotorParam.ulXiConstPulse));
	T1CONbits.TON=1;//on the T1
	while(!g_ucMotorXFinishFlag); //电机已经运行，等待PWMFinish判断电机运行完成
    FAMLED = LEDOFF;	     	     
    VICLED = LEDOFF;	     
    ROXLED = LEDOFF;
    CY5LED = LEDOFF;
    CY6LED = LEDOFF;
}

