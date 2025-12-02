#define  __EEPROM_DEF
#include "ABIS_User.h"

void EE_delay(unsigned int cter)
{
	while(cter--);
}
void EE_start()
{
    _TRISK11 = 0;     //SCL
    _TRISK12 = 0;     //SDA 
	SDA=1;
	SCL=1;  
	EE_delay(50);
	SDA=0;
	EE_delay(50);
	SCL=0;
	EE_delay(50);
}
void EE_stop()
{
    _TRISK11 = 0;     //SCL
    _TRISK12 = 0;     //SDA
	SDA=0;
	EE_delay(50);
	SCL=1;
	EE_delay(50);
	SDA=1;
	EE_delay(50);
}
void EE_sent(unsigned char temp)
{
	unsigned char BitCnt; 
	unsigned int uiEE_overtime_Cnt; 
	uiEE_overtime_Cnt = 0;

    _TRISK11 = 0;     //SCL
    _TRISK12 = 0;     //SDA
	for(BitCnt=0;BitCnt<8;BitCnt++){ 
		if(temp&0x80) SDA=1; 
		else SDA=0; 
		temp=temp<<1;
		EE_delay(50);
		SCL = 1;      
		EE_delay(50);
		SCL = 0; 
	}
	SDA=1;	
	_TRISK12 = 1;//SDA
	EE_delay(50);	
	SCL=1;
	while(_RK12);
	EE_delay(50);
	SCL=0;
}
unsigned char EE_receive(unsigned char data)
{
	unsigned int uiEE_receive_i,uiEE_receive_temp;

	_TRISK12 = 1;//SDA
	
	for(uiEE_receive_i=0;uiEE_receive_i<8;uiEE_receive_i++)	{
		EE_delay(50);		
		SCL=0;		
		EE_delay(50);		
		SCL=1;		
		uiEE_receive_temp = uiEE_receive_temp<<1;
		if(_RK12==1)
			uiEE_receive_temp = uiEE_receive_temp+1;	
	}	
	SCL=0;	
	EE_delay(50);
	_TRISK12 = 0;//SDA
	//0 is acknowledge, 1 is not acknowledge
    if(data)					
		SDA=1;
    else
		SDA=0;	         			
	SCL=1;	
	EE_delay(50);	
	SCL=0;	
	return(uiEE_receive_temp);
}
void EE_write(unsigned long addr,unsigned char data)
{
	unsigned char temp0,temp1,temp2;
	temp0=(addr>>16)&0xff;
	temp1=(addr>>8)&0xff;
	temp2=addr&0xff;
	EE_start();
	EE_sent(0xa0|(temp0<<1));
	EE_sent(temp1);
	EE_sent(temp2);
	EE_sent(data);
	EE_stop();
	EE_delay(15000);
}
unsigned char EE_read(unsigned long addr)
{
	unsigned char temp0,temp1,temp2,temp3;
	temp0=(addr>>16)&0xff;
	temp1=(addr>>8)&0xff;
	temp2=addr&0xff;
	EE_start();
	EE_sent(0xa0|(temp0<<1));
	EE_sent(temp1);
	EE_sent(temp2);
	EE_delay(1);
	EE_start();
	EE_sent(0xa1);
	temp3=EE_receive(1);
    EE_stop();
	return(temp3);
}


void EE_StrWrite(unsigned long addr,unsigned char *data,unsigned int len)
{
	unsigned char temp0,temp1,temp2;
	temp0=(addr>>16)&0xff;
	temp1=(addr>>8)&0xff;
	temp2=addr&0xff;
	
	EE_start();
	EE_sent(0xa0|(temp0<<1));	
	EE_sent(temp1);
	EE_sent(temp2);
	while(len--)
	{
		EE_sent(*data);
		data++;
		temp2++;
		if(temp2 == 0){
			EE_stop();
    		EE_delay(15000);
			temp1++;
			EE_start();
			EE_sent(0xa0|(temp0<<1));	
			EE_sent(temp1);
			EE_sent(temp2);
		}
	}
    EE_stop();
    EE_delay(15000);
    
}
void EE_StrRead(unsigned long addr,unsigned char *data,unsigned int len)
{
	unsigned char temp0,temp1,temp2;
	temp0=(addr>>16)&0xff;
	temp1=(addr>>8)&0xff;
	temp2=addr&0xff;

	while(len--)
	{
		EE_start();
		EE_sent(0xa0|(temp0<<1));		
		EE_sent(temp1);
		EE_sent(temp2);
		temp2++;
		if(temp2 == 0)
		{
			temp1++;
		}
		EE_delay(1);
		EE_start();
		EE_sent(0xa1);	
		*data=EE_receive(1);
		data++;
		EE_stop();
	}
}
/*******************************************************************************
 * 函数名称：Read_Sys_EE
 * 功能描述：EE参数分配:
 *              0x0000-0x01FF：设备信息         01
 *              0x0200-0x02FF：电机参数         02
 *              0x0300-0x04FF：PCR温控          03
 *              0x0500-0x05FF：温控辅助类       05
 *              0x0600-0x06FF：位置参数         06
 *              0x0700-0x07FF：荧光信号硬件类   07
 *              0x0A00-0x17FF：信号标定参数     0A
 * 输入参数：无
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/10/11          V1.0               007                创建
 *******************************************************************************/
void Read_EE(void)
{
    unsigned int i;
    EE_StrRead(0x1FE,(unsigned char*)&i,2);
    if(i==100){
        Read_Sys_EE_01();
        Read_Sys_EE_02();
        Read_Sys_EE_03();
        Read_Sys_EE_05();
        Read_Sys_EE_06();
        Read_Sys_EE_07();
        Read_Sys_EE_FAMK();
        Read_Sys_EE_VICK();
        Read_Sys_EE_ROXK();
        Read_Sys_EE_CY5K();
        Read_Sys_EE_CY6K();
        Read_Sys_EE_390K();
        Read_Sys_EE_B();
       // g_tEE.CAPTarget_temp[0] = 60;//The default temperature of the hot cover 1 is 30
        //g_tEE.CAPTarget_temp[1] = 60;//Hot cover 2 boot default temperature 30
        //g_tEE.CAPTemp_PCR = 60;//During the experiment, the hot cover temperature
    }
    else{
        g_tEE.CAPTarget_temp[0] = 68;//热盖1开机默认温度30
        g_tEE.CAPTarget_temp[1] = 68;//热盖2开机默认温度30
        g_tEE.CAPTemp_PCR = 68;//实验过程中热盖温度
        g_tEE.uiFanHPwm = 500;
        g_tEE.uiFanLPwm = 200; 
        g_tEE.uiXPulseHome  = 0;
        g_tEE.uiXSpeedHome  = 10000;
        g_tEE.uiXSpeedLeave = 2000;
        g_tEE.uiYPulseHome  = 5200;
        g_tEE.uiYSpeedHome  = 10000;
        g_tEE.uiYSpeedLeave = 3000;
        
        
        for(i=0;i<6;i++){
            TempChn[i].MAXPWM = 30000;
        }       
    }
    
    g_tEE.CAPTarget_temp[0] = 68;//The default temperature of the hot cover 1 is 30
    g_tEE.CAPTarget_temp[1] = 68;//Hot cover 2 boot default temperature 30
    g_tEE.CAPTemp_PCR = 68;//During the experiment, the hot cover temperature
}
void Read_Sys_EE(unsigned long addr)
{
    if(0x1FF > addr)       Read_Sys_EE_01();
    else if(0x2FF > addr)  Read_Sys_EE_02();
    else if(0x4FF > addr)  Read_Sys_EE_03();
    else if(0x5FF > addr)  Read_Sys_EE_05();
    else if(0x6FF > addr)  Read_Sys_EE_06();
    else if(0x7FF > addr)  Read_Sys_EE_07();
    else if(0xB7F > addr)  Read_Sys_EE_FAMK();
    else if(0xCFF > addr)  Read_Sys_EE_VICK();
    else if(0xE7F > addr)  Read_Sys_EE_ROXK();
    else if(0xFFF > addr)  Read_Sys_EE_CY5K();
    else if(0x117F > addr) Read_Sys_EE_CY6K();
    else if(0x12FF > addr) Read_Sys_EE_390K();   
    else if(0x17FF > addr) Read_Sys_EE_B();
    else{}
}
void Read_Sys_EE_01(void){
    unsigned int i;
    EE_StrRead(0x1FE,(unsigned char*)&i,2);
    if(i==100){
        
    }    
}
void Read_Sys_EE_02(void){
    unsigned int i;
    EE_StrRead(0x1FE,(unsigned char*)&i,2);
    if(i==100){
/************************0x0200-0x02FF：电机参数********************************/
        EE_StrRead(0x200, (unsigned char*) &g_tEE.uiXPulseHome, 2);             //X轴偏移量（复位出光电后脉冲数）
        EE_StrRead(0x202, (unsigned char*) &g_tEE.uiXSpeedMax, 2);              //X轴最大速度
        EE_StrRead(0x204, (unsigned char*) &g_tEE.uiXSpeedMin,2);               //X轴起跳频率
        EE_StrRead(0x206, (unsigned char*) &g_tEE.uiXSpeedScan, 2);             //X轴扫描频率（上位机使用）
        EE_StrRead(0x208, (unsigned char*) &g_tEE.uiXSpeedHome, 2);             //X轴复位频率
        EE_StrRead(0x20A, (unsigned char*) &g_tEE.uiXPulseAcc,2);               //X轴加减速脉冲总个数
        EE_StrRead(0x20C, (unsigned char*) &g_tEE.uiXPulseMax, 2);              //X轴最大行程
        EE_StrRead(0x20E, (unsigned char*) &g_tEE.uiXPulseScan, 2);             //X轴扫描脉冲数（上位机使用）
        EE_StrRead(0x210, (unsigned char*) &g_tEE.uiXPulseLock,2);              //X轴运输锁位置
        EE_StrRead(0x212, (unsigned char*) &g_tEE.uiXSpeedLeave,2);             //X轴回退速度
        
        EE_StrRead(0x214, (unsigned char*) &g_tEE.uiYPulseHome, 2);             //Y轴偏移量
        EE_StrRead(0x216, (unsigned char*) &g_tEE.uiYSpeedMax, 2);              //Y轴最大速度
        EE_StrRead(0x218, (unsigned char*) &g_tEE.uiYSpeedMin,2);               //Y轴起跳频率
        EE_StrRead(0x21A, (unsigned char*) &g_tEE.uiYSpeedScan, 2);             //Y轴扫描频率(上位机使用)
        EE_StrRead(0x21C, (unsigned char*) &g_tEE.uiYSpeedHome, 2);             //Y轴复位频率
        EE_StrRead(0x21E, (unsigned char*) &g_tEE.uiYPulseAcc,2);               //Y轴加减速脉冲总个数
        EE_StrRead(0x220, (unsigned char*) &g_tEE.uiYPulseMax, 2);              //Y轴最大行程
        EE_StrRead(0x222, (unsigned char*) &g_tEE.uiYPulseScan, 2);             //Y轴扫描脉冲数（上位机使用）
        EE_StrRead(0x224, (unsigned char*) &g_tEE.uiYPulseLock,2);              //Y轴运输锁位置        
        EE_StrRead(0x226, (unsigned char*) &g_tEE.uiYSpeedLeave,2);             //Y轴回退速度
        EE_StrRead(0x228, (unsigned char*) &g_tEE.uiYSpeedTo,2);             //Y轴回退速度
                
    }   
}
void Read_Sys_EE_03(void){
    unsigned int i;
    EE_StrRead(0x1FE,(unsigned char*)&i,2);
    if(i==100){
/*************************0x0300-0x04FF：PCR温控********************************/ 
        //温度传感器标定参数（AD&温度）
        EE_StrRead(0x300, (unsigned char*) &TempPara[0].fK1, 4);                //1温度系数K1  
        EE_StrRead(0x304, (unsigned char*) &TempPara[0].fK2, 4);                //1温度系数K2  
        EE_StrRead(0x308, (unsigned char*) &TempPara[0].fB,  4);                //1温度系数B 
        EE_StrRead(0x30C, (unsigned char*) &TempPara[1].fK1, 4);                //2温度系数K1  
        EE_StrRead(0x310, (unsigned char*) &TempPara[1].fK2, 4);                //2温度系数K2  
        EE_StrRead(0x314, (unsigned char*) &TempPara[1].fB,  4);                //2温度系数B 
        EE_StrRead(0x318, (unsigned char*) &TempPara[2].fK1, 4);                //3温度系数K1      
        EE_StrRead(0x31C, (unsigned char*) &TempPara[2].fK2, 4);                //3温度系数K2 
        EE_StrRead(0x320, (unsigned char*) &TempPara[2].fB,  4);                //3温度系数B 
        EE_StrRead(0x324, (unsigned char*) &TempPara[3].fK1, 4);                //4温度系数K1      
        EE_StrRead(0x328, (unsigned char*) &TempPara[3].fK2, 4);                //4温度系数K2  
        EE_StrRead(0x32C, (unsigned char*) &TempPara[3].fB,  4);                //4温度系数B 
        EE_StrRead(0x330, (unsigned char*) &TempPara[4].fK1, 4);                //5温度系数K1      
        EE_StrRead(0x334, (unsigned char*) &TempPara[4].fK2, 4);                //5温度系数K2  
        EE_StrRead(0x338, (unsigned char*) &TempPara[4].fB,  4);                //5温度系数B 
        EE_StrRead(0x33C, (unsigned char*) &TempPara[5].fK1, 4);                //6温度系数K1      
        EE_StrRead(0x340, (unsigned char*) &TempPara[5].fK2, 4);                //6温度系数K2  
        EE_StrRead(0x344, (unsigned char*) &TempPara[5].fB,  4);                //6温度系数B 
        //帕尔贴温度标定参数（温度&温度）       
        EE_StrRead(0x390, (unsigned char*) &TempPara[0].TTk1, 4);               //温度系数K1  
        EE_StrRead(0x394, (unsigned char*) &TempPara[0].TTk2, 4);               //温度系数K2  
        EE_StrRead(0x398, (unsigned char*) &TempPara[0].TTb,  4);               //温度系数B         
        EE_StrRead(0x39C, (unsigned char*) &TempPara[1].TTk1, 4);               //温度系数K1  
        EE_StrRead(0x3A0, (unsigned char*) &TempPara[1].TTk2, 4);               //温度系数K2  
        EE_StrRead(0x3A4, (unsigned char*) &TempPara[1].TTb,  4);               //温度系数B         
        EE_StrRead(0x3A8, (unsigned char*) &TempPara[2].TTk1, 4);               //温度系数K1  
        EE_StrRead(0x3AC, (unsigned char*) &TempPara[2].TTk2, 4);               //温度系数K2  
        EE_StrRead(0x3B0, (unsigned char*) &TempPara[2].TTb,  4);               //温度系数B         
        EE_StrRead(0x3B4, (unsigned char*) &TempPara[3].TTk1, 4);               //温度系数K1  
        EE_StrRead(0x3B8, (unsigned char*) &TempPara[3].TTk2, 4);               //温度系数K2  
        EE_StrRead(0x3BC, (unsigned char*) &TempPara[3].TTb,  4);               //温度系数B        
        EE_StrRead(0x3C0, (unsigned char*) &TempPara[4].TTk1, 4);               //温度系数K1  
        EE_StrRead(0x3C4, (unsigned char*) &TempPara[4].TTk2, 4);               //温度系数K2 
        EE_StrRead(0x3C8, (unsigned char*) &TempPara[4].TTb,  4);               //温度系数B       
        EE_StrRead(0x3CC, (unsigned char*) &TempPara[5].TTk1, 4);               //温度系数K1  
        EE_StrRead(0x3D0, (unsigned char*) &TempPara[5].TTk2, 4);               //温度系数K2  
        EE_StrRead(0x3D4, (unsigned char*) &TempPara[5].TTb,  4);               //温度系数B  
        //升降温过冲调制参数                   
        EE_StrRead(0x420, (unsigned char*) &TempChn[0].timer0,  2);             //过充时间
        EE_StrRead(0x422, (unsigned char*) &TempChn[0].HOTtemp, 4);             //升温过冲温度
        EE_StrRead(0x426, (unsigned char*) &TempChn[0].CODEtemp,4);             //降温过冲温度
        EE_StrRead(0x42A, (unsigned char*) &TempChn[1].timer0,  2);
        EE_StrRead(0x42C, (unsigned char*) &TempChn[1].HOTtemp, 4);
        EE_StrRead(0x430, (unsigned char*) &TempChn[1].CODEtemp,4);
        EE_StrRead(0x434, (unsigned char*) &TempChn[2].timer0,  2);
        EE_StrRead(0x436, (unsigned char*) &TempChn[2].HOTtemp, 4);
        EE_StrRead(0x43A, (unsigned char*) &TempChn[2].CODEtemp,4);
        EE_StrRead(0x43E, (unsigned char*) &TempChn[3].timer0,  2);
        EE_StrRead(0x440, (unsigned char*) &TempChn[3].HOTtemp, 4);
        EE_StrRead(0x444, (unsigned char*) &TempChn[3].CODEtemp,4);
        EE_StrRead(0x448, (unsigned char*) &TempChn[4].timer0,  2);
        EE_StrRead(0x44A, (unsigned char*) &TempChn[4].HOTtemp, 4);
        EE_StrRead(0x44E, (unsigned char*) &TempChn[4].CODEtemp,4);
        EE_StrRead(0x452, (unsigned char*) &TempChn[5].timer0,  2);
        EE_StrRead(0x454, (unsigned char*) &TempChn[5].HOTtemp, 4);
        EE_StrRead(0x458, (unsigned char*) &TempChn[5].CODEtemp,4);
        //功率因子
        for (i = 0; i < 6; i++) {
            EE_StrRead(0x498 + 4 * i, (unsigned char*) &TempPara[i].fPowerCoef, 4);     //升温功率因子
            EE_StrRead(0x4C8 + 4 * i, (unsigned char*) &TempPara[i].fPowerCoefdown, 4); //降温功率因子
        }        
             
    }   
}
void Read_Sys_EE_05(void){
    unsigned int i;
    EE_StrRead(0x1FE,(unsigned char*)&i,2);
    if(i==100){
/*************************0x0500-0x05FF：温控辅助类*****************************/
        //热盖温度系数 
        EE_StrRead(0x500, (unsigned char*) &CAPTk[0], 4);                       //热盖1温度&AD系数
        EE_StrRead(0x504, (unsigned char*) &CAPTb[0], 4);                       //热盖1温度&AD系数
        EE_StrRead(0x508, (unsigned char*) &CAPTTk[0],4);                       //热盖1温度&温度系数
        EE_StrRead(0x50C, (unsigned char*) &CAPTTb[0],4);                       //热盖1温度&温度系数
        EE_StrRead(0x510, (unsigned char*) &CAPTk[1], 4);                       //热盖2温度&AD系数
        EE_StrRead(0x514, (unsigned char*) &CAPTb[1], 4);                       //热盖2温度&AD系数
        EE_StrRead(0x518, (unsigned char*) &CAPTTk[1],4);                       //热盖2温度&温度系数
        EE_StrRead(0x51C, (unsigned char*) &CAPTTb[1],4);                       //热盖2温度&温度系数        
        //EE_StrRead(0x540, (unsigned char*) &g_tEE.CAPTarget_temp[0], 2);        //热盖1开机默认温度
        //EE_StrRead(0x544, (unsigned char*) &g_tEE.CAPTarget_temp[1], 2);        //热盖2开机默认温度
        
        //EE_StrRead(0x550, (unsigned char*) &g_tEE.CAPTemp_PCR, 2);              //实验过程中热盖温度


        //开机block预热温度
        EE_StrRead(0x580, (unsigned char*) &g_usEERadiatorOvertemp, 2);         //开机block预热温度
        //散热风扇
        EE_StrRead(0x582, (unsigned char*) &g_tEE.uiFanHPwm, 2);                //散热运行高速
        EE_StrRead(0x584, (unsigned char*) &g_tEE.uiFanLPwm, 2);                //散热运行低速
        
        EE_StrRead(0x586, (unsigned char*) &g_tEE.uiMAXPWM, 2);                 //功率上限
        for(i=0;i<6;i++){
            TempChn[i].MAXPWM = g_tEE.uiMAXPWM;
        }
        
        
    }  
}
void Read_Sys_EE_06(void){
    unsigned int i;
    EE_StrRead(0x1FE,(unsigned char*)&i,2);
    if(i==100){
/************************0x0600-0x06FF：位置参数********************************/
        //光路位置参数
        EE_StrRead(0x600, (unsigned char*) &g_uiScanFAM_F1, 2);                 //FAM正向第1行第1孔
        EE_StrRead(0x602, (unsigned char*) &g_uiScanFAM_F12,2);                 //FAM正向第1行第12孔
        EE_StrRead(0x604, (unsigned char*) &g_uiScanFAM_R1, 2);                 //FAM反向第1行第1孔
        EE_StrRead(0x606, (unsigned char*) &g_uiScanFAM_R12,2);                 //FAM反向第1行第12孔
        EE_StrRead(0x608, (unsigned char*) &g_uiScanVIC_F1, 2);               
        EE_StrRead(0x60A, (unsigned char*) &g_uiScanVIC_F12,2);                
        EE_StrRead(0x60C, (unsigned char*) &g_uiScanVIC_R1, 2);              
        EE_StrRead(0x60E, (unsigned char*) &g_uiScanVIC_R12,2);              
        EE_StrRead(0x610, (unsigned char*) &g_uiScanROX_F1, 2);             
        EE_StrRead(0x612, (unsigned char*) &g_uiScanROX_F12,2);                
        EE_StrRead(0x614, (unsigned char*) &g_uiScanROX_R1, 2);                 
        EE_StrRead(0x616, (unsigned char*) &g_uiScanROX_R12,2);                 
        EE_StrRead(0x618, (unsigned char*) &g_uiScanCY5_F1, 2);               
        EE_StrRead(0x61A, (unsigned char*) &g_uiScanCY5_F12,2);                
        EE_StrRead(0x61C, (unsigned char*) &g_uiScanCY5_R1, 2);                
        EE_StrRead(0x61E, (unsigned char*) &g_uiScanCY5_R12,2);                
        EE_StrRead(0x620, (unsigned char*) &g_uiScanCY6_F1, 2);              
        EE_StrRead(0x622, (unsigned char*) &g_uiScanCY6_F12,2);               
        EE_StrRead(0x624, (unsigned char*) &g_uiScanCY6_R1, 2);               
        EE_StrRead(0x626, (unsigned char*) &g_uiScanCY6_R12,2);
        EE_StrRead(0x628, (unsigned char*) &g_uiScan390_F1, 2);              
        EE_StrRead(0x62A, (unsigned char*) &g_uiScan390_F12,2);               
        EE_StrRead(0x62C, (unsigned char*) &g_uiScan390_R1, 2);               
        EE_StrRead(0x62E, (unsigned char*) &g_uiScan390_R12,2); 
        
               
        EE_StrRead(0x630, (unsigned char*) &g_uiScanFAM[12],2);                 //FAM信号值参考孔位
        EE_StrRead(0x632, (unsigned char*) &g_uiScanVIC[12],2);                 //VIC信号值参考孔位
        EE_StrRead(0x634, (unsigned char*) &g_uiScanROX[12],2);                 //ROX信号值参考孔位
        EE_StrRead(0x636, (unsigned char*) &g_uiScanCY5[12],2);                 //CY5信号值参考孔位
        EE_StrRead(0x638, (unsigned char*) &g_uiScanCY6[12],2);                 //CY5.5信号值参考孔位
        EE_StrRead(0x640, (unsigned char*) &g_uiScan390[12],2);                 //390信号值参考孔位
        
        
        EE_StrRead(0x63A, (unsigned char*) &g_uiFRPLS,2);                       //反向偏移量（反向要比正向坐标小）
        EE_StrRead(0x63C, (unsigned char*) &g_uiKongJianJuPLS,2);                       //孔间距        
        
    }   
}
void Read_Sys_EE_07(void){
    unsigned int i;
    EE_StrRead(0x1FE,(unsigned char*)&i,2);
    if(i==100){
/************************0x0700-0x07FF：荧光信号硬件类**************************/
        //MPPC默认增益
        EE_StrRead(0x700, (unsigned char*) &DA_FAM, 2);                         //FAM-MPPC增益 
        //FAM MPPC温度补偿参数
        EE_StrRead(0x70C, (unsigned char*) &g_tEE.FAM_MPPCTk1, 4);              //FAM-MPPC温度系数
        EE_StrRead(0x710, (unsigned char*) &g_tEE.FAM_MPPCTk2, 4);              //FAM-MPPC温度系数
        EE_StrRead(0x714, (unsigned char*) &g_tEE.FAM_MPPCTb1, 4);              //FAM-MPPC温度系数
        //VIC MPPC温度补偿参数
        EE_StrRead(0x718, (unsigned char*) &g_tEE.VIC_MPPCTk1, 4);              //VIC-MPPC温度系数
        EE_StrRead(0x71C, (unsigned char*) &g_tEE.VIC_MPPCTk2, 4);              //VIC-MPPC温度系数
        EE_StrRead(0x720, (unsigned char*) &g_tEE.VIC_MPPCTb1, 4);              //VIC-MPPC温度系数
        //ROX MPPC温度补偿参数
        EE_StrRead(0x724, (unsigned char*) &g_tEE.ROX_MPPCTk1, 4);              //ROX-MPPC温度系数
        EE_StrRead(0x728, (unsigned char*) &g_tEE.ROX_MPPCTk2, 4);              //ROX-MPPC温度系数
        EE_StrRead(0x72C, (unsigned char*) &g_tEE.ROX_MPPCTb1, 4);              //ROX-MPPC温度系数
        //CY5 MPPC温度补偿参数
        EE_StrRead(0x730, (unsigned char*) &g_tEE.CY5_MPPCTk1, 4);              //CY5-MPPC温度系数
        EE_StrRead(0x734, (unsigned char*) &g_tEE.CY5_MPPCTk2, 4);              //CY5-MPPC温度系数
        EE_StrRead(0x738, (unsigned char*) &g_tEE.CY5_MPPCTb1, 4);              //CY5-MPPC温度系数
        //CY5.5 MPPC温度补偿参数
        EE_StrRead(0x73C, (unsigned char*) &g_tEE.CY6_MPPCTk1, 4);              //CY5.5-MPPC温度系数
        EE_StrRead(0x740, (unsigned char*) &g_tEE.CY6_MPPCTk2, 4);              //CY5.5-MPPC温度系数
        EE_StrRead(0x744, (unsigned char*) &g_tEE.CY6_MPPCTb1, 4);              //CY5.5-MPPC温度系数  
        //390 MPPC温度补偿参数
        EE_StrRead(0x748, (unsigned char*) &g_tEE._390_MPPCTk1, 4);              //390-MPPC温度系数
        EE_StrRead(0x74C, (unsigned char*) &g_tEE._390_MPPCTk2, 4);              //390-MPPC温度系数
        EE_StrRead(0x750, (unsigned char*) &g_tEE._390_MPPCTb1, 4);              //390-MPPC温度系数 
                        
        EE_StrRead(0x7E0, (unsigned char*) &g_tEE.FAM_MPPCB, 2);              //FAM-MPPC温补基础值
        EE_StrRead(0x7E2, (unsigned char*) &g_tEE.VIC_MPPCB, 2);              //VIC-MPPC温补基础值
        EE_StrRead(0x7E4, (unsigned char*) &g_tEE.ROX_MPPCB, 2);              //ROX-MPPC温补基础值
        EE_StrRead(0x7E6, (unsigned char*) &g_tEE.CY5_MPPCB, 2);              //CY5-MPPC温补基础值
        EE_StrRead(0x7E8, (unsigned char*) &g_tEE.CY6_MPPCB, 2);              //CY5.5-MPPC温补基础值   
        EE_StrRead(0x7EA, (unsigned char*) &g_tEE._390_MPPCB, 2);             //390-MPPC温补基础值 
        
    }  
}
void Read_Sys_EE_FAMK(void){
    unsigned int i;
    EE_StrRead(0x1FE,(unsigned char*)&i,2);
    if(i==100){
       for (i = 0; i < 96; i++) {//信号值处理系数K
           EE_StrRead(0xA00 + i * 4, (unsigned char*) &g_fSFAMk[i], 4);        //FOM信号处理系数K
       }      
    }
}
void Read_Sys_EE_VICK(void){
    unsigned int i;
    EE_StrRead(0x1FE,(unsigned char*)&i,2);
    if(i==100){
        for (i = 0; i < 96; i++) {//信号值处理系数K
           EE_StrRead(0xB80 + i * 4, (unsigned char*) &g_fSVICk[i], 4);        //VIC信号处理系数K
       }   
    }    
}
void Read_Sys_EE_ROXK(void){
    unsigned int i;
    EE_StrRead(0x1FE,(unsigned char*)&i,2);
    if(i==100){
        for (i = 0; i < 96; i++) {//信号值处理系数K
           EE_StrRead(0xD00 + i * 4, (unsigned char*) &g_fSROXk[i], 4);        //ROX信号处理系数K
       }        
    }    
}
void Read_Sys_EE_CY5K(void){
    unsigned int i;
    EE_StrRead(0x1FE,(unsigned char*)&i,2);
    if(i==100){
        for (i = 0; i < 96; i++) {//信号值处理系数K
           EE_StrRead(0xE80 + i * 4, (unsigned char*) &g_fSCY5k[i], 4);        //CY5信号处理系数K
       }        
    }    
}
void Read_Sys_EE_CY6K(void){
    unsigned int i;
    EE_StrRead(0x1FE,(unsigned char*)&i,2);
    if(i==100){
        for (i = 0; i < 96; i++) {//信号值处理系数K
           EE_StrRead(0x1000 + i * 4, (unsigned char*) &g_fSCY6k[i], 4);       //CY5.5信号处理系数K
       }        
    }    
}

void Read_Sys_EE_390K(void){
    unsigned int i;
    EE_StrRead(0x1FE,(unsigned char*)&i,2);
    if(i==100){
        for (i = 0; i < 96; i++) {//信号值处理系数K
           EE_StrRead(0x1180 + i * 4, (unsigned char*) &g_fS390k[i], 4);       //CY5.5信号处理系数K
       }        
    }    
}

void Read_Sys_EE_B(void){
    unsigned int i;
    EE_StrRead(0x1FE,(unsigned char*)&i,2);
    if(i==100){
        for (i = 0; i < 96; i++) {//信号值处理系数K
           EE_StrRead(0x1300 + 2 * i, (unsigned char*) &g_fSFAMb[i], 2);       //FOM信号处理系数B          
           EE_StrRead(0x13C0 + 2 * i, (unsigned char*) &g_fSVICb[i], 2);       //VIC信号处理系数B          
           EE_StrRead(0x1480 + 2 * i, (unsigned char*) &g_fSROXb[i], 2);       //ROX信号处理系数B          
           EE_StrRead(0x1540 + 2 * i, (unsigned char*) &g_fSCY5b[i], 2);       //CY5信号处理系数B
           EE_StrRead(0x1600 + 2 * i, (unsigned char*) &g_fSCY6b[i], 2);       //CY5.5信号处理系数B
           EE_StrRead(0x16C0 + 2 * i, (unsigned char*) &g_fS390b[i], 2);       //CY5.5信号处理系数B           
       }        
    }    
}









