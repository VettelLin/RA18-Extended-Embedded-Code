#define  __TEMPCTRL_DEF
#include "ABIS_User.h"
float  PWMKB[6]={1.029277,63.010346,-1594.777178};
unsigned char FallingTempCter;
unsigned TubeBlockMode;
void InitPWM(void)
{
    /* Set PWM Period on Primary Time Base */
    PTPER = 40000;                                                              //FCY / FPWM - 1; 1.5K
    /* Set Phase Shift */
    PHASE1 = 0;
    PHASE2 = 0;
    PHASE3 = 0;
    PHASE4 = 0;
    PHASE5 = 0;
    PHASE6 = 0;
    /* Set Duty Cycles */
    /**************加热*******************/
    PDC1 = 0;
    PDC2 = 0;
    PDC3 = 0;
    PDC4 = 0;
    PDC5 = 0;
    PDC6 = 0;
    /**************制冷*******************/
    SDC1 = 0;//PWM1
    SDC2 = 0;//PWM2
    SDC3 = 0;//PWM3
    SDC4 = 0;//PWM1
    SDC5 = 0;//PWM2
    SDC6 = 0;//PWM3
    /* Set PWM Mode to  independent */
    IOCON1 = IOCON2 = IOCON3 = 0xCC00;
    IOCON4 = IOCON5 = IOCON6 = 0xCC00;
    /* Set Primary Time Base, Edge-Aligned Mode and Independent Duty Cycles */
    PWMCON1 = PWMCON2 = PWMCON3 = 0x0000;
    PWMCON4 = PWMCON5 = PWMCON6 = 0x0000;
    /* Configure Faults */
    FCLCON1 = FCLCON2 = FCLCON3 = 0x0003;
    FCLCON4 = FCLCON5 = FCLCON6 = 0x0003;
    /* 1:4 Prescaler */
    PTCON2 = 0x0002;
    /* Enable PWM Module */
    PTCON = 0x8000;
}

/*******************************************************************************
 * 函数名称：SetPWM
 * 功能描述：ucChannel选择通道  0 - 左1    1 - 左2    2 - 左3
 *                             3 - 左4    4 - 左5    5 - 左6
 *          uiDuty  大于 0 加热 
 *                  小于 0 制冷
 * 输入参数：无
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2018/07/18          V1.0                刘旭               创建
 *******************************************************************************/
void SetPWM(unsigned char ucChannel , long uiDuty)
{
    if(uiDuty > 0){ //制冷 
        uiDuty =(long)((float)uiDuty * TempPara[ucChannel].fPowerCoef) ;
        switch(ucChannel){
            case 0:
                PDC1 = uiDuty;
                SDC1 = 0;
                break;
            case 1:
                PDC2=uiDuty;
                SDC2 = 0;
                break;
            case 2:
                PDC3=uiDuty;
                SDC3 =0;
                break;
            case 3:
                PDC4=uiDuty;
                SDC4 = 0;
                break;
            case 4:
                PDC5=uiDuty;
                SDC5 = 0;
                break;
            case 5:
                PDC6=uiDuty;
                SDC6 = 0;
                break;
            default:
                break;
       }
    }else{
        uiDuty =(long)((float)uiDuty * TempPara[ucChannel].fPowerCoefdown) ;
        switch(ucChannel){
            case 0:
                SDC1 = 0;
                PDC1 = 0;
                break;
            case 1:
                SDC2 = 0;
                PDC2 = 0;//加热
                break;
            case 2:
                SDC3 = 0;
                PDC3 = 0;//加热
                break;
            case 3:
                SDC4 = 0;
                PDC4 = 0;//加热
                break;
            case 4:
                SDC5 = 0;
                PDC5 = 0;//加热
                break; 
            case 5:
                SDC6 = 0;
                PDC6 = 0;//加热
                break;
            default:
                break;                
        }
    }
}

//热盖控温 带指示灯
void CAPPeltierCtrler(void){
    
    unsigned char i;
    
    for(i=0;i<2;i++){    
        if(CAPTarget_temp[i] > 120) CAPOC_Set(i ,0);//目标温度超过130℃，PWM设为0；
        if(CAPTarget_temp[i] < 15) CAPOC_Set(i ,0);//目标温度低于15℃，PWM设为0；
        if(CAPTarget_temp[i] >= CAPReal_temp[i]){  
            if((CAPTarget_temp[i] -  CAPReal_temp[i]) > 5) {
                CAPOC_Set(i ,10000);
               
            }else if((CAPTarget_temp[i] -  CAPReal_temp[i]) > 4.0){
                CAPOC_Set(i ,10000);
               
            }else if((CAPTarget_temp[i] -  CAPReal_temp[i]) > 2.0){
                CAPOC_Set(i ,10000);
               
            }else if((CAPTarget_temp[i] -  CAPReal_temp[i]) > 1.0){
                CAPOC_Set(i ,10000);
               
            }else if((CAPTarget_temp[i] -  CAPReal_temp[i]) > 0.5){
                CAPOC_Set(i ,8000);
               
            }else if((CAPTarget_temp[i] -  CAPReal_temp[i]) > 0.3){
                CAPOC_Set(i ,6000);
            }  
            else if((CAPTarget_temp[i] -  CAPReal_temp[i]) > 0.1){
                CAPOC_Set(i ,4000);
                
            }else  {
                CAPOC_Set(i ,0);
               
            }
        }else{
            CAPOC_Set(i ,0);
            
        }
    }    
}




void PeltierCtrler(void)
{
    unsigned char i;   
    for(i=0;i<6;i++)
    {
//        if(i == 2 || i== 3) continue;
        if(!TempChn[i].cPeltierRun){//
            SetPWM (i,0);            
            continue;
        }
        if(TempChn[i].cOverTempCnter){//
            TempPara[i].fErr=TempChn[i].fTubeTargetTemp - TempChn[i].fCurrentTemperature;  
            TempChn[i].fHoldPWM = PWMKB[0] * TempChn[i].fTubeTargetTemp * TempChn[i].fTubeTargetTemp + PWMKB[1] * TempChn[i].fTubeTargetTemp + PWMKB[2];
        }
        else{// block mode
            TempPara[i].fErr = TempChn[i].fBlockTargetTemp - TempChn[i].fCurrentTemperature;
            TempChn[i].fHoldPWM = PWMKB[0] * TempChn[i].fBlockTargetTemp * TempChn[i].fBlockTargetTemp + PWMKB[1] * TempChn[i].fBlockTargetTemp + PWMKB[2];
        }
        if((TempChn[i].cCtrlMode !=1)&&(TempChn[i].cCtrlMode !=3)){//比例运算
            if (fabs(TempPara[i].fErr) < 0.05) {//加大稳定性
                TempChn[i].cBlockTempAriv = 1;
                TempChn[i].FallingTempCter = 0; //进入调制范围，延时定时器置0，不再自然降温                
                TempPara[i].fVlOutP = TempPara[i].iKp[2] * TempPara[i].fErr;
                TempPara[i].fSum += TempPara[i].fErr; //积分
                TempPara[i].fVlSum = TempPara[i].iKi[2] * TempPara[i].fSum; //积分乘以系数
                TempPara[i].fVlOut = TempPara[i].iKd[2]*(TempPara[i].fErr - TempPara[i].fErrLast); //微分项             
                TempPara[i].fVlOutP += TempPara[i].fVlOut + TempPara[i].fVlSum;
            } else if (fabs(TempPara[i].fErr) < 0.1) {//加大稳定性
                TempChn[i].cBlockTempAriv = 1;
                TempChn[i].FallingTempCter = 0; //进入调制范围，延时定时器置0，不再自然降温                
                TempPara[i].fVlOutP = TempPara[i].iKp[2] * TempPara[i].fErr;
                TempPara[i].fSum += TempPara[i].fErr; //积分
                TempPara[i].fVlSum = TempPara[i].iKi[2] * TempPara[i].fSum; //积分乘以系数
                TempPara[i].fVlOut = TempPara[i].iKd[2]*(TempPara[i].fErr - TempPara[i].fErrLast); //微分项             
                TempPara[i].fVlOutP += TempPara[i].fVlOut + TempPara[i].fVlSum;
            } else if (fabs(TempPara[i].fErr) < 0.5) {
                TempChn[i].cBlockTempAriv = 1;
                TempChn[i].FallingTempCter = 0; //进入调制范围，延时定时器置0，不再自然降温               
                TempPara[i].fVlOutP = TempPara[i].iKp[2] * TempPara[i].fErr;
                TempPara[i].fSum += TempPara[i].fErr; //积分
                TempPara[i].fVlSum = TempPara[i].iKi[2] * TempPara[i].fSum; //积分乘以系数
                TempPara[i].fVlOut = TempPara[i].iKd[2]*(TempPara[i].fErr - TempPara[i].fErrLast); //微分项             
                TempPara[i].fVlOutP += TempPara[i].fVlOut + TempPara[i].fVlSum;
            } else if (fabs(TempPara[i].fErr) < 1) {
                TempChn[i].cBlockTempAriv = 1;
                TempChn[i].FallingTempCter = 0; //进入调制范围，延时定时器置0，不再自然降温                
                TempPara[i].fVlOutP = TempPara[i].iKp[1] * TempPara[i].fErr;
                TempPara[i].fSum += TempPara[i].fErr;
                TempPara[i].fVlSum = TempPara[i].iKi[1] * TempPara[i].fSum;
                TempPara[i].fVlOut = TempPara[i].iKd[1]*(TempPara[i].fErr - TempPara[i].fErrLast);
                TempPara[i].fVlOutP += TempPara[i].fVlOut + TempPara[i].fVlSum;
            } else if (fabs(TempPara[i].fErr) <= MODEMRANGE) {
                TempChn[i].cBlockTempAriv = 1;
                TempChn[i].FallingTempCter = 0; //进入调制范围，延时定时器置0，不再自然降温               
                TempPara[i].fVlOutP = TempPara[i].iKp[0] * TempPara[i].fErr;
                TempPara[i].fSum += TempPara[i].fErr; //积分计算
                TempPara[i].fVlSum = TempPara[i].iKi[0] * TempPara[i].fSum; //积分计算                        
                TempPara[i].fVlOut = TempPara[i].iKd[0]*(TempPara[i].fErr - TempPara[i].fErrLast); //微分  
                TempPara[i].fVlOutP += TempPara[i].fVlOut + TempPara[i].fVlSum; //PID计算 
            }
            else {
                TempPara[i].fSum = 0;
                if ((TempPara[i].fErr > MODEMRANGE)){
                    TempPara[i].fVlOutP = 100000;
                }
                else if ((TempPara[i].fErr < -MODEMRANGE)){
                    TempPara[i].fVlOutP = -100000;
                }
            }          
            TempPara[i].fDerr=TempPara[i].fErr - TempPara[i].fErrLast;
            //维持功率计算
            TempPara[i].fVlOutP += TempChn[i].fHoldPWM;
            TempPara[i].fErrLast = TempPara[i].fErr;  

            if(TempPara[i].fVlOutP > TempChn[i].MAXPWM){
                TempPara[i].fVlOutP = TempChn[i].MAXPWM;
            }
            else if(TempPara[i].fVlOutP < -TempChn[i].MAXPWM){
                TempPara[i].fVlOutP = -TempChn[i].MAXPWM;
            }
            //功率缓变，减小换向冲击和大功率冲击
            if(TempPara[i].fVlOutP >=TempChn[i].MAXPWM){
                TempPara[i].fVlOutR +=4000;
            }
            else if(TempPara[i].fVlOutP <= -TempChn[i].MAXPWM){
                TempPara[i].fVlOutR -=4000;
            }
            if((TempPara[i].fVlOutR < 0)&&(TempPara[i].fVlOutP > 0)){  
                TempPara[i].fVlOutR =0;
            }
            else {
                TempPara[i].fVlOutR =TempPara[i].fVlOutP;
            }
            if(TempPara[i].fVlOutR > TempChn[i].MAXPWM){ 
                TempPara[i].fVlOutR = TempChn[i].MAXPWM;
            }
            else if(TempPara[i].fVlOutR < -TempChn[i].MAXPWM){ 
                TempPara[i].fVlOutR = -TempChn[i].MAXPWM;
            }
            //输出功率缓变程序结束        
            SetPWM (i,TempPara[i].fVlOutR);// * EEWKBPara.PLT1PoutK);//输出PWM    系数用于调整功率一致性 K <=1.0
            if(TempPara[i].fVlOutR > 0){
               g_uiGetPWM[i] = (unsigned int)TempPara[i].fVlOutR; 
            }else{
               g_uiGetPWM[i] = 0;
            }
            

        }
        else if(TempChn[i].cCtrlMode ==1){//熔解曲线，直接PWM赋值
        }
        else if(TempChn[i].cCtrlMode ==3){//其它
        }

        if(TempChn[i].fCurrentTemperature > 120.0) {
            TempChn[i].PeltierOvertempCnter++;
            if(TempChn[i].PeltierOvertempCnter >= 10){//过温保护
                SetPWM (i,0);
            }
        }
        else if(TempChn[i].fCurrentTemperature < -1){
            TempChn[i].PeltierOvertempCnter++;
            if(TempChn[i].PeltierOvertempCnter >= 10){//低温保护
                SetPWM (i,0);
            }
        }
        else{
            TempChn[i].PeltierOvertempCnter=0;
        }

        TempChn[i].TimerForPeltier++;
        if(TempChn[i].TimerForPeltier >= TempChn[i].timer0 ){//200  10  // 1s ，PID_OVERTIME     各通道过冲时间
            TempChn[i].TimerForPeltier = 0;
            if(FallingTempCter!=0) FallingTempCter--;
            if((TempChn[i].cPeltierRun != 0)&&(TempChn[i].cCtrlMode !=1)){//扩增时才判断到温
                if(TempChn[i].cBlockTempAriv && TempChn[i].cOverTempCnter){//延时，保证管内温度到温，第一个过温到后开始倒计时
                    TempChn[i].cOverTempCnter--;
                }
                if(!TempChn[i].cOverTempCnter && !TempChn[i].cTubeTempAriv){//帕尔贴温度到温//实际不分tube模式，差别只有延迟时间
                    TempChn[i].cTubeTempAriv = 1;
                }
            }
        }          
    }
}
////运行步骤调度
////0:start  1:next  2:pause  3:stop  4:power on recorver mode





unsigned char ScheduleOperate(unsigned char chn)
{   
    
    if(chn >= 6) return 0;
    
    TempPara[chn].fVlOut=0; 
    TempPara[chn].fSum =0;

    TempChn[chn].cBlockTempAriv = 0;// block到温
    TempChn[chn].cTubeTempAriv = 0;// tube到温
    TempChn[chn].cBlockFirstAriv = 0;//第一次到温标志

    //tube mode 过冲时间计算  tube=1;
    if(TubeBlockMode )//tubemode
    {
        TempChn[chn].cOverTempCnter = 5;///2;//Cfg.SamVol/5;// Cfg.SamVol/5+10;  //Cfg.SamVol 样本量 10ul  2
        if(TempChn[chn].fBlockTargetTemp < 30)//低温时
            TempChn[chn].cOverTempCnter =1;//
    }
    else
    {
        TempChn[chn].cOverTempCnter = 0;//大于30度，5S
    }

    //升温PID_OVERTEMPUP
    if(TempChn[chn].fBlockTargetTemp > TempChn[chn].fCurrentTemperature + TUBERANGE)
    {
        TempChn[chn].cHeatOrRefrig = 1;
        TempChn[chn].fTubeTargetTemp = TempChn[chn].fBlockTargetTemp + TempChn[chn].HOTtemp;//升温过冲温度值
    }
    //降温
    else if(TempChn[chn].fBlockTargetTemp < TempChn[chn].fCurrentTemperature - TUBERANGE)
    {
        TempChn[chn].cHeatOrRefrig = 0;
        TempChn[chn].fTubeTargetTemp = TempChn[chn].fBlockTargetTemp - TempChn[chn].CODEtemp;//降温过冲温度值
    }
    else
    {
        TempChn[chn].cHeatOrRefrig = 2;
//                    Run.TubeAriv = 1;
        TempChn[chn].fTubeTargetTemp = TempChn[chn].fBlockTargetTemp;

        if(fabs(TempChn[chn].fBlockTargetTemp - TempChn[chn].fCurrentTemperature) < 2) 
            TempChn[chn].cOverTempCnter = 1;//5

        if(!TempChn[chn].cCtrlMode)
            TempChn[chn].cOverTempCnter = 1;//5

        if(TempChn[chn].cCtrlMode)//熔解曲线和梯度
        {
            TempChn[chn].cOverTempCnter = 0;
            if(TempChn[chn].fBlockTargetTemp > TempChn[chn].fCurrentTemperature)
            {
                TempChn[chn].cHeatOrRefrig = 1;
            }
            //降温
            else if(TempChn[chn].fBlockTargetTemp < TempChn[chn].fCurrentTemperature)
            {
                TempChn[chn].cHeatOrRefrig = 0;
            }
        }
    }
    return 0;
}

void InitTempCtlr(){
    unsigned char i,j;
    unsigned char *m, *n;
    for(i=0;i<6;i++){//清除变量
        SetPWM(i ,0);
        m= (unsigned char *)&TempChn[i];
        n= (unsigned char *)&TempPara[i];
        for(j=0;j<41;j++){
            *m++ =0;
        }
        for(j=0;j<62;j++){
            *n++ =0;
        }
    }
    
    for(i=0;i<6;i++){        
        TempChn[i].fTargetTemperature=30.0;//
        TempChn[i].fCurrentTemperature=30.0;//
        TempChn[i].fBlockTargetTemp=30.0;//
        TempChn[i].fTubeTargetTemp=30.0;//
        TempChn[i].fTargetSpeed=15.0;//
        TempChn[i].fCurrentSpeed=15.0;//
        TempChn[i].fHoldPWM=0;//
        TempChn[i].lSetPWM=0;//
//        TempChn[i].MAXPWM=30000;
        //TempChn[i].MAXPWM=20000;//大龙
        TempChn[i].cCtrlMode=0;//
        TempChn[i].cHeatOrRefrig=1;//
        TempChn[i].cBlockTempAriv=1;//
        TempChn[i].cBlockFirstAriv=1;//
        TempChn[i].PeltierOvertempCnter=0;//
        TempChn[i].TimerForPeltier=0;//
        TempChn[i].cTubeTempAriv=1;//
        TempChn[i].cOverTempCnter=0;//
        TempChn[i].FallingTempCter=0;
        TempChn[i].cTubeMode=1;//0: block; 1:tube ;   default->tube
        TempChn[i].cPeltierRun=0;
    }
    

    for(i=0;i<6;i++){         
        TempPara[i].iKp[0]=TempPara[i].iKp[1]=TempPara[i].iKp[2]=5000;
        TempPara[i].iKi[0]=TempPara[i].iKi[1]=TempPara[i].iKi[2]=20;
        TempPara[i].iKd[0]=TempPara[i].iKd[1]=TempPara[i].iKd[2]=8000;
    }
    TubeBlockMode=1;//tube mode
//    CAPTarget_temp[0] = 60;
//    CAPTarget_temp[1] = 60;
}