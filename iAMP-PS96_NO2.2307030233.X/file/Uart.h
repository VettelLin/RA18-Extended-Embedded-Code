#ifndef __UART_H
#define	__UART_H

#ifdef  __UART_DEF
#define EXTERN_UART
#else
#define EXTERN_UART extern
#endif

/*****************指令码*******************/
#define     HELLO	                 0x01
#define     PCR_SYSRST               0x02//初始化设备
#define     PCR_SELFTEST             0x03//自检指令
#define     PCR_DEV                  0x04//读取硬件设备信息
#define     PCR_STATUS	             0x05//获取状态指令                   
#define     SET_Temperature          0x06//设置温度                      
#define     PCR_MOTOR	             0x07//电机运动                        
#define     PCR_LEDCTRL              0x08//设置LED指令         
#define     PCR_RDTEMP               0x09//读取温度1                     
#define     PCR_SETCAP               0x0A//PCR热盖控制指令     
#define     PCR_AUXER                0x0B//辅助加热
#define     RD_PCRDATA	             0x0c//读取PCR数据                  
#define     PCR_PMT                  0x0d//设置MPPC增益                   
#define     PCR_GAIN                 0x0e//设置模拟电路增益指令
#define     PCR_STALED               0x0f//设置状态灯指令      
#define     PCR_RTPCREMP             0x10//读取温度                     

#define     READ_EEPROM              0x11//读取EEPROM
#define     WRITE_EEPROM             0x12//写入EEPROM
#define     READ_FLASH               0x13//读取flash
#define     WRITE_FLISH              0x14//写入flash

#define     PCR_RDSENSOR             0x15//读取光电开关                
#define     GET_AD7606               0x17//获取AD7606数据
#define     PCR_RDADC                0x18//读取AD
#define     PCR_GLDQ                 0x19//PCR光路对齐
#define     PCR_START                0x1A//PCR流程开始指令
#define     PCR_STOP                 0x1B//PCR流程停止指令
#define     PCR_FAN                  0x1C//PCR的风扇控制指令
#define     PCR_IO                   0x1E//设定IO指令
#define     GET_IO                   0xE0//获取IO指令
#define     SET_PWM                  0x31//设置PWM
#define     GET_PWM                  0x32//获取PWM
#define     PCR_CHIP                 0x41//获取芯片状态
#define     PCR_RDCURTEMP            0x42//获取芯片状态
#define     PCR_TEMP                 0x43//获取6路温度

#define     PCR_TUBEMODE             0x25//设置加热模式指令    
#define     PCR_INBOX                0x26//PCR进仓指令         
#define     PCR_STATEBIT             0x28//获取系统状态标志位   

#define     RD_PCRALLDATA            0xff//读取PCR数据  增加    

#define     FRAME_HEAD		         0x5e                         //帧头
#define     FRAME_HEAD_INDEX	     0
#define     FRAME_CMD_INDEX	         1
#define     FRAME_NO_INDEX           2
#define     FRAME_LTHH_INDEX	     3
#define     FRAME_LTHL_INDEX	     4

#define     FRAME_STATE_INDEX	     1   //倒数2
#define     FRAME_CRC_INDEX	         0   //倒数1
#define     PERDATALTH	             2   //单个数据长度

#define     ZLENTH                   10100
#define     ZLENTH1                  198
//芯片检测
typedef union {
	unsigned char ChipNum;
	struct {
        unsigned ChipNum1: 1;
        unsigned ChipNum2: 1;
        unsigned ChipNum3: 1;
        unsigned ChipNum4: 1;
        unsigned ChipNum5: 1;
        unsigned ChipNum6: 1;
        unsigned ChipNum7: 1;
        unsigned ChipNum8: 1;
    };
}CHIP;
EXTERN_UART CHIP CHIPData;
//串口接收变量
EXTERN_UART unsigned char g_ucCMD1,Get_IOstate;
EXTERN_UART unsigned char g_ucUART1_flag;
EXTERN_UART unsigned char g_ucU1RX_Data[255];
EXTERN_UART unsigned char g_uiUart1_No;
EXTERN_UART unsigned char g_BUSY1;
EXTERN_UART unsigned char g_ucHeaderFlag1;
EXTERN_UART unsigned int g_uiLth1,GlobalNum;
EXTERN_UART unsigned long g_ulRSUM1;
EXTERN_UART unsigned char g_ucCRC1;

EXTERN_UART unsigned char g_ucRealTemp_Chanel;
EXTERN_UART unsigned char g_ucPCRDATA_Chanel;
EXTERN_UART unsigned int  uiAD_Max[96];

EXTERN_UART unsigned int  uiAD_MaxFAM[104];
EXTERN_UART unsigned int  uiAD_MaxVIC[104];
EXTERN_UART unsigned int  uiAD_MaxROX[104];
EXTERN_UART unsigned int  uiAD_MaxCY5[104];
EXTERN_UART unsigned int  uiAD_MaxCY6[104];
EXTERN_UART unsigned int  uiAD_Max390[104];

EXTERN_UART unsigned long ulAD_MaxFAM[104],ulAD_SumFAM;
EXTERN_UART unsigned long ulAD_MaxVIC[104],ulAD_SumVIC;
EXTERN_UART unsigned long ulAD_MaxROX[104],ulAD_SumROX;
EXTERN_UART unsigned long ulAD_MaxCY5[104],ulAD_SumCY5;
EXTERN_UART unsigned long ulAD_MaxCY6[104],ulAD_SumCY6;
EXTERN_UART unsigned long ulAD_Max390[104],ulAD_Sum390;

EXTERN_UART unsigned char Flag_STATUS1;    //数据状态位

//MPPC信号处理参数
//EXTERN_UART float MPPCTk1,MPPCTk2,MPPCTb1;      //温度系数
//EXTERN_UART float FMPPCTk1,FMPPCTk2,FMPPCTb1;   //FAM温度补偿
//EXTERN_UART float VMPPCTk1,VMPPCTk2,VMPPCTb1;   //VIC温度补偿
//EXTERN_UART float RMPPCTk1,RMPPCTk2,RMPPCTb1;   //ROX温度补偿
//EXTERN_UART float CMPPCTk1,CMPPCTk2,CMPPCTb1;   //CY5温度补偿

//EXTERN_UART float DMPPCTa,DMPPCTb,DMPPCTc;                //ROX温度补偿
//EXTERN_UART float DMPPCTa1,DMPPCTb1,DMPPCTc1,DMPPCline;   //CY5温度补偿
//EXTERN_UART float g_fMPPCNoise;

EXTERN_UART float g_fSFAMk[96],g_fSVICk[96],g_fSROXk[96],g_fSCY5k[96],g_fSCY6k[96],g_fS390k[96];      //信号值系数K
EXTERN_UART short g_fSFAMb[96],g_fSVICb[96],g_fSROXb[96],g_fSCY5b[96],g_fSCY6b[96],g_fS390b[96];      //信号值系数B       


EXTERN_UART unsigned int PID_OVERTIME,PID_OVERTEMPUP,PID_OVERTEMPDOWN;//PID过冲时间、升温过冲温度、降温过冲温度

EXTERN_UART unsigned int FRN;//固件版本号



EXTERN_UART unsigned char g_ucU1TX_Data[500] __attribute__((eds));
EXTERN_UART unsigned int ucBuffer_Data[5100] __attribute__((eds));
 /****eeprom变量定义*****/
EXTERN_UART unsigned long int uiEE_address;
EXTERN_UART unsigned char GlobalTmp,GlobalNum1;

EXTERN_UART unsigned int MPPCPower,CAPPower;
EXTERN_UART unsigned char FanCount,g_cTubeTempAriv;


EXTERN_UART float MPPCK[5];
EXTERN_UART float MPPCB[5];
EXTERN_UART unsigned int MPPCPowerNUM[5];
EXTERN_UART double MPPCdata;

void InitUart(void);
void UART1SEND(char data);
unsigned int Check(unsigned char *p,unsigned char num);
void Uart1_Ack(void);

#endif	/* XC_HEADER_TEMPLATE_H */

