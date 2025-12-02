#define  __UART_DEF
#include "ABIS_User.h"

/*******************************************************************************
 * 函数名称：InitUart1
 * 功能描述：初始化串口1，波特率设置为9600，用于上位机通信
 * 输入参数：无
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08           V1.0              007                创建
 *******************************************************************************/
void InitUart(void) {

    U1MODEbits.STSEL = 0;   //一个停止位
    U1MODEbits.PDSEL = 0;   //8个数据位，无奇偶校验
    U1MODEbits.BRGH = 0;    //标准模式
    U1MODEbits.ABAUD = 0;   //禁止波特率检测
    U1MODEbits.LPBACK = 0;  //禁止环回模式

    //    U1BRG = 31;       //波特率设置为115200 
    U1BRG = 389;            //波特率设置为9600

    U1STAbits.UTXISEL0 = 1;
    U1STAbits.UTXISEL1 = 0;
    U1STAbits.URXISEL = 0;

    IEC0bits.U1TXIE = 0;
    IEC0bits.U1RXIE = 1;
    U1MODEbits.UARTEN = 1;
    U1STAbits.UTXEN = 1;
    IPC2bits.U1RXIP = 7;
    IPC3bits.U1TXIP = 7;
}
/*******************************************************************************
 * 函数名称：Uart1Send
 * 功能描述：串口1发送数据data
 * 输入参数：需要发送的数据data
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08           V1.0              007                创建
 *******************************************************************************/
void UART1SEND(char data)
{
     U1TXREG = data;   
     while(!IFS0bits.U1TXIF);
     IFS0bits.U1TXIF=0;       		
}
/*******************************************************************************
 * 函数名称：_U1RXInterrupt
 * 功能描述：串口中断函数；
 * 输入参数：
 * 输出参数：
 * 返回值  ：
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08           V1.0               007               创建
 *******************************************************************************/
void  __attribute__((__interrupt__,no_auto_psv)) _U1RXInterrupt(void)
{
	IFS0bits.U1RXIF = 0;                                                        //UART1 接收器中断标志状态位
	g_ucU1RX_Data[g_uiUart1_No] = U1RXREG;                                      //UART1 接收寄存器
    if(g_BUSY1 == 1) return;
    if(g_ucHeaderFlag1 == 0){                                                   //判断是否允许接受帧头
		if(g_ucU1RX_Data[g_uiUart1_No] == FRAME_HEAD){                          //判断帧头是否正确	
            g_ucHeaderFlag1 = 1;                                                //如果帧头正确，不再接受帧头
            g_ucU1RX_Data[0] = FRAME_HEAD;                                      //对帧头进行赋值
            g_uiUart1_No = 1;                                                   //接收数据下标加1
		}else{
            g_BUSY1 = 0;                                                        //如果帧头不正确，等待接受新的指令
        }
	}else if(g_ucHeaderFlag1 == 1){                                             //帧头正确，不再接受帧头，每接受一个数据，下标加1;
		g_uiUart1_No++;
    } 
    if(g_uiUart1_No > (FRAME_LTHH_INDEX+1)){                                    //如果接收大于5个数据后 ，开始对指令进行验证                               
        g_uiLth1 = g_ucU1RX_Data[FRAME_LTHH_INDEX]; 
        if(g_uiUart1_No == g_uiLth1){                                           //判断帧长是否正确
            g_ulRSUM1 = Check(g_ucU1RX_Data,g_uiLth1-1);                        //如果帧长正确，对接受到的指令进行校验和计算
            g_ucCRC1 = (unsigned char)g_ulRSUM1;                                //
            if(g_ucCRC1 == g_ucU1RX_Data[g_uiLth1-1]){                          //判断校验和是否正确  
                g_ucCMD1 = g_ucU1RX_Data[FRAME_CMD_INDEX];                      //如果校验和正确，赋值指令码
                g_ucUART1_flag  = 1;                                            //允许进行通信处理代码
                g_ulRSUM1       = 0;                                            //校验和清零
                g_uiUart1_No    = 0;                                            //对下标清零，准备接收新的指令，
                g_ucHeaderFlag1 = 0;                                            //允许接受帧头；
                g_BUSY1         = 1;                                            //处理代码中...暂不接受指令；
            }else{
                memset(g_ucU1RX_Data,0,g_uiLth1*sizeof(unsigned char));         //校验和不正确，对接受到的指令数组清零
                g_BUSY1 = 0;                                                    //接受新的指令
            }        
        }else if(g_uiUart1_No > g_uiLth1){                                      //如果接受到的帧长大于目标帧长
            g_uiUart1_No    = 0;                                                //接受到的数据长度清零
            g_ucHeaderFlag1 = 0;                                                //准备接受帧头
            g_BUSY1         = 0;                                                //处理代码完成...等待接受指令
        }
    }
}
/*******************************************************************************
 * 函数名称：Check
 * 功能描述：计算一条指令的校验和
 * 输入参数：要计算校验和指令的首地址；num计算校验和的个数
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08           V1.0              006                创建
 *******************************************************************************/
unsigned int Check(unsigned char *p,unsigned char num)
{
	unsigned char i=0;
    unsigned int uiCheckSum=0;
	for(i=0;i<num;i++){
		uiCheckSum += *p;
		p++;
	}
    return uiCheckSum;
}
/*******************************************************************************
 * 函数名称：RS1_Ack
 * 功能描述：进行串口应答
 * 输入参数：串口发送数据长度
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08           V1.0              007                创建
 *******************************************************************************/
void RS1_Ack(unsigned int sendnum)
{
    unsigned int i;
	for(i=0;i<sendnum;i++){
        UART1SEND(g_ucU1TX_Data[i]);
	}
    memset(g_ucU1TX_Data,0,sendnum*sizeof(unsigned char));
}
/*******************************************************************************
 * 函数名称：Uart1_Ack
 * 功能描述：串口数据解析
 * 输入参数：无
 * 输出参数：无
 * 返回值  ：无
 * 修改日期            版本号            修改人            修改内容
 * -----------------------------------------------------------------------------
 * 2021/08/08           V1.0               007               创建
 *******************************************************************************/
void Uart1_Ack(void)
{
    unsigned int g_uiFrmLth;                    //帧长
    unsigned int i=0;                           //临时变量
    unsigned int j=0;                           //临时变量
    unsigned long sum;                          //数据校验和
    unsigned int UARTAD_buff[8];                //AD7606数据
    unsigned char Flag_STATUS=0;                //数据状态位 0-无问题
    unsigned char Sensor,ucPWMindex,ucCtrlMode;          
    long lMPPCtemp = 0;
    long lPWMstate=0;
    switch(g_ucCMD1){      
        /****************************握手指令(0x01)****************************/ 
        case HELLO:
            
            g_uiFrmLth = 6;                                        
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;                               //取低8位
            g_ucU1TX_Data[4] = Flag_STATUS;                                     //状态位
            g_ucU1TX_Data[5] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);    
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;
        /***************************初始化指令(0x02)***************************/   
        case PCR_SYSRST:
            
            g_uiFrmLth = 6;                                        
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;          
            g_ucU1TX_Data[4] = Flag_STATUS;  
            g_ucU1TX_Data[5] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);         
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;
        /***************************自检指令(0x03)*****************************/    
        case PCR_SELFTEST:
     
            g_uiFrmLth = 6;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1 | 0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4] = 0x00; //
            g_ucU1TX_Data[5] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;
            
        /**************************硬件设备信息(0x04)***************************/                    
        case PCR_DEV:       
            
            g_uiFrmLth = 6;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4] = Flag_STATUS;
            g_ucU1TX_Data[5] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);     
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;
/***************************读取状态指令(0x05)**************************/
case PCR_STATUS:
{
   // extern volatile uint16_t g_ambient_x100;   // DS18B20 每秒更新的缓存
extern volatile uint16_t g_ambient_x100;
//g_ambient_x100 = 2500;  // ★ 先写死 25.00℃ 做链路自测

    g_uiFrmLth = 9;                 // ★ 6 -> 9，总长度多了2字节温度+1字节到达标志
    g_ucU1TX_Data[0] = FRAME_HEAD;
    g_ucU1TX_Data[1] = g_ucCMD1 | 0x80;
    g_ucU1TX_Data[2] = 0;
    g_ucU1TX_Data[3] = g_uiFrmLth & 0xFF;

    g_ucU1TX_Data[4] = Flag_STATUS;                 // 原来的状态字节
    g_ucU1TX_Data[5] = (g_ambient_x100 >> 8) & 0xFF; // ★ 环境温度高字节（×100）
    g_ucU1TX_Data[6] = (g_ambient_x100      ) & 0xFF; // ★ 环境温度低字节（×100）
    g_ucU1TX_Data[7] = 0x01;                         // ★ 到达标志（1 = valid）

    g_ucU1TX_Data[8] = (unsigned char)Check(g_ucU1TX_Data, g_uiFrmLth - 1);

    while (DMA3CONbits.CHEN);
    DMA3CNT = (g_uiFrmLth - 1);
    DMA3CONbits.CHEN  = 1;
    DMA3REQbits.FORCE = 1;
    break;
}

            
        /***************************设置温度指令(0x06)**************************/ 
        case SET_Temperature:             
            if(g_ucU1RX_Data[4] != 0xFF){                                       //先判断使能控温
                ucCtrlMode = 0;                                                 //默认正常PCR模式
                ucCtrlMode = g_ucU1RX_Data[12];                                 //获取控温模式
                if(ucCtrlMode == 1){                                            //融曲模式，未实现。
                    g_ucENABLE = 0;                                             //关闭PID调控
                    TempChn[0].cPeltierRun = TempChn[1].cPeltierRun = TempChn[2].cPeltierRun = 0; 
                    TempChn[3].cPeltierRun = TempChn[4].cPeltierRun = TempChn[5].cPeltierRun = 0;                      
                }else{                                                          //正常PCR模式
                    Target_temp = g_ucU1RX_Data[4]; 
                    Target_temp = (Target_temp<<8) + g_ucU1RX_Data[5];          //设置目标温度
                    g_dTarget_temp = (double)Target_temp /100.0;
                    if(g_dTarget_temp >= 130.0) g_dTarget_temp = 130.0;
                    if(g_dTarget_temp < 0)  g_dTarget_temp = 0;
                    for (i = 0; i < 6; i++) {
                        TempChn[i].fBlockTargetTemp = g_dTarget_temp;
                        TempChn[i].cPeltierRun = 1;
                        ScheduleOperate(i);
                    }
                    
                }
            }else{
                    for (i = 0; i < 6; i++) {
                        TempChn[i].cPeltierRun = 0;
                    }
            } 
            g_uiFrmLth = 6;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;    
            g_ucU1TX_Data[4] = Flag_STATUS; 
            g_ucU1TX_Data[5] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;
            
        /****************************电机运动指令(0x07)*************************/  
        case PCR_MOTOR:
            PCR_MOTOR1 =  (g_ucU1RX_Data[4]&0xf0);                              //取第5字节高四位
            PCR_MOTOR2 =  g_ucU1RX_Data[4]&0x0f;                                //取第5字节低四位           
            if(PCR_MOTOR1 == 0x10){   
                switch(PCR_MOTOR2){                                             
                    case 6:g_lPulse = g_ucU1RX_Data[5];
                           g_lPulse = (g_lPulse<<8) + g_ucU1RX_Data[6];
                           ucMOTOR_DIR = g_ucU1RX_Data[7];             
                           uiSpeed = g_ucU1RX_Data[8];
                           uiSpeed = (uiSpeed<<8) + g_ucU1RX_Data[9];                     
                           MotorXMove(g_lPulse,ucMOTOR_DIR,uiSpeed);
                           break;//正转        
                    case 7:g_lPulse = g_ucU1RX_Data[5];
                           g_lPulse = (g_lPulse<<8) + g_ucU1RX_Data[6];
                           ucMOTOR_DIR = g_ucU1RX_Data[7];             
                           uiSpeed = g_ucU1RX_Data[8];
                           uiSpeed = (uiSpeed<<8) + g_ucU1RX_Data[9];           
                           MotorXMove(g_lPulse,ucMOTOR_DIR,uiSpeed);
                           break;//反转 
                    case 3:
                           MotorXHome(g_tEE.uiXPulseHome,g_tEE.uiXSpeedHome,g_tEE.uiXSpeedLeave);                
                           HangHao=0;
                           break;//复位               
                    case 10:g_lPulse = g_ucU1RX_Data[5];
                        g_lPulse = (g_lPulse << 8) + g_ucU1RX_Data[6];
                        uiSpeed = g_ucU1RX_Data[7];
                        uiSpeed = (uiSpeed << 8) + g_ucU1RX_Data[8];
                        MotorXMoveTo(g_lPulse, uiSpeed);
                        break; //绝对运动                 
                    case 5: 
                        g_lPulse = g_ucU1RX_Data[5];
                        g_lPulse = (g_lPulse << 8) + g_ucU1RX_Data[6];
                        ucMOTOR_DIR = g_ucU1RX_Data[7];
                        uiSpeed = g_ucU1RX_Data[8];
                        uiSpeed = (uiSpeed << 8) + g_ucU1RX_Data[9];
                        IEC1bits.INT2IE = 1;
                        Alldata = 1;
                        if(HangHao < 4){
                            if (ucMOTOR_DIR == 1) {                //正向
                                MotorXScan(g_lPulse, ucMOTOR_DIR, uiSpeed);
                            } else if (ucMOTOR_DIR == 0) {         //反向
                                MotorXScan(g_lPulse, ucMOTOR_DIR, uiSpeed);
                            } else {}
                            for (i = 0; i < 7; i++) {
                                STU2 = ~STU2;
                                Bubble_Sort( FAMData[i], 40);
                                Bubble_Sort( VICData[i], 40);
                                Bubble_Sort( ROXData[i], 40);
                                Bubble_Sort( CY5Data[i], 40);
                                Bubble_Sort( CY6Data[i], 40);
                                Bubble_Sort(_390Data[i], 40);
                                ulAD_SumFAM = ulAD_SumVIC = 0;
                                ulAD_SumROX = ulAD_SumCY5 = 0;
                                ulAD_SumCY6 = ulAD_Sum390 = 0;
                                for (j = 2; j < 38; j++) {                     //j = 20; j < 40; j++
                                    ulAD_SumFAM +=  FAMData[i][j];
                                    ulAD_SumVIC +=  VICData[i][j];
                                    ulAD_SumROX +=  ROXData[i][j];
                                    ulAD_SumCY5 +=  CY5Data[i][j];
                                    ulAD_SumCY6 +=  CY6Data[i][j];
                                    ulAD_Sum390 += _390Data[i][j];
                                }
                                for (j = 0; j < 40; j++) {
                                     FAMData[i][j] = 0;
                                     VICData[i][j] = 0;
                                     ROXData[i][j] = 0;
                                     CY5Data[i][j] = 0;
                                     CY6Data[i][j] = 0;
                                    _390Data[i][j] = 0;
                                }   
                                ulAD_MaxFAM[i + HangHao * 7] = ulAD_SumFAM / 36;                                    //20
                                uiAD_MaxFAM[i + HangHao * 7] = (unsigned int) ulAD_MaxFAM[i + HangHao * 7];

                                ulAD_MaxVIC[i + HangHao * 7] = ulAD_SumVIC / 36;
                                uiAD_MaxVIC[i + HangHao * 7] = (unsigned int) ulAD_MaxVIC[i + HangHao * 7];

                                ulAD_MaxROX[i + HangHao * 7] = ulAD_SumROX / 36;
                                uiAD_MaxROX[i + HangHao * 7] = (unsigned int) ulAD_MaxROX[i + HangHao * 7];

                                ulAD_MaxCY5[i + HangHao * 7] = ulAD_SumCY5 / 36;
                                uiAD_MaxCY5[i + HangHao * 7] = (unsigned int) ulAD_MaxCY5[i + HangHao * 7];

                                ulAD_MaxCY6[i + HangHao * 7] = ulAD_SumCY6 / 36;
                                uiAD_MaxCY6[i + HangHao * 7] = (unsigned int) ulAD_MaxCY6[i + HangHao * 7];
                                
                                ulAD_Max390[i + HangHao * 7] = ulAD_Sum390 / 36;
                                uiAD_Max390[i + HangHao * 7] = (unsigned int) ulAD_Max390[i + HangHao * 7];
                            }
                        }else{}
                        HangHao++;
                        Alldata = 0;
                        IEC1bits.INT2IE = 0;
                        break; //扫描运动  
                    case 11://fam
                           IEC1bits.INT2IE = 1;    
                           Alldata = 0;                                         //获取全数据标志位
                           FAMLED = 1;
                           g_lPulse = g_ucU1RX_Data[5];
                           g_lPulse = (g_lPulse<<8) + g_ucU1RX_Data[6];
                           ucMOTOR_DIR = g_ucU1RX_Data[7];            
                           uiSpeed = g_ucU1RX_Data[8];
                           uiSpeed = (uiSpeed<<8) + g_ucU1RX_Data[9];   
                           
                           MotorXScan(g_lPulse,ucMOTOR_DIR,uiSpeed);
                           Alldata = 0; 
                           IEC1bits.INT2IE = 0;    
                           break;
                           
                    case 12://vic
                           IEC1bits.INT2IE = 1;    
                           Alldata = 0; 
                           VICLED = 1;
                           
                           g_lPulse = g_ucU1RX_Data[5];
                           g_lPulse = (g_lPulse<<8) + g_ucU1RX_Data[6]; 
                           ucMOTOR_DIR = g_ucU1RX_Data[7];           
                           uiSpeed = g_ucU1RX_Data[8];
                           uiSpeed = (uiSpeed<<8) + g_ucU1RX_Data[9];   
                           
                           MotorXScan(g_lPulse,ucMOTOR_DIR,uiSpeed);
                           Alldata = 0; 
                           IEC1bits.INT2IE = 0;    
                           break;
                    case 13://rox
                           IEC1bits.INT2IE = 1;    
                           Alldata = 0; 
                           ROXLED = 1;
                           g_lPulse = g_ucU1RX_Data[5];
                           g_lPulse = (g_lPulse<<8) + g_ucU1RX_Data[6]; 
                           ucMOTOR_DIR = g_ucU1RX_Data[7];             
                           uiSpeed = g_ucU1RX_Data[8];
                           uiSpeed = (uiSpeed<<8) + g_ucU1RX_Data[9];   
                           
                           MotorXScan(g_lPulse,ucMOTOR_DIR,uiSpeed);
                           Alldata = 0; 
                           IEC1bits.INT2IE = 0;    
                           break; 
                    case 14://CY5
                           IEC1bits.INT2IE = 1;    
                           Alldata = 0; 
                           CY5LED = 1;
                           g_lPulse = g_ucU1RX_Data[5];
                           g_lPulse = (g_lPulse<<8) + g_ucU1RX_Data[6]; 
                           ucMOTOR_DIR = g_ucU1RX_Data[7];            
                           uiSpeed = g_ucU1RX_Data[8];
                           uiSpeed = (uiSpeed<<8) + g_ucU1RX_Data[9];   
                           
                           MotorXScan(g_lPulse,ucMOTOR_DIR,uiSpeed);
                           Alldata = 0; 
                           IEC1bits.INT2IE = 0;    
                           break;
                    case 15://CY6
                           IEC1bits.INT2IE = 1;    
                           Alldata = 0; 
                           CY6LED = 1;
                           g_lPulse = g_ucU1RX_Data[5];
                           g_lPulse = (g_lPulse<<8) + g_ucU1RX_Data[6];
                           ucMOTOR_DIR = g_ucU1RX_Data[7];             
                           uiSpeed = g_ucU1RX_Data[8];
                           uiSpeed = (uiSpeed<<8) + g_ucU1RX_Data[9];   
                           
                           MotorXScan(g_lPulse,ucMOTOR_DIR,uiSpeed);
                           Alldata = 0; 
                           IEC1bits.INT2IE = 0;    
                           break;     
                    case 9://390
                           IEC1bits.INT2IE = 1;    
                           Alldata = 0; 
                           _390LED = 1;
                           g_lPulse = g_ucU1RX_Data[5];
                           g_lPulse = (g_lPulse<<8) + g_ucU1RX_Data[6];
                           ucMOTOR_DIR = g_ucU1RX_Data[7];             
                           uiSpeed = g_ucU1RX_Data[8];
                           uiSpeed = (uiSpeed<<8) + g_ucU1RX_Data[9];   
                           
                           MotorXScan(g_lPulse,ucMOTOR_DIR,uiSpeed);
                           Alldata = 0; 
                           IEC1bits.INT2IE = 0;    
                           break;        
                    default:
                           break;
                }   
            }
            if (PCR_MOTOR1 == 0x20) {
                switch (PCR_MOTOR2) {
                    case 8: // New 4-byte absolute move
                        g_lPulse = ((unsigned long)g_ucU1RX_Data[5] << 24) |
                        ((unsigned long)g_ucU1RX_Data[6] << 16) |
                        ((unsigned long)g_ucU1RX_Data[7] << 8)  |
                        ((unsigned long)g_ucU1RX_Data[8]);
                        uiSpeed = g_ucU1RX_Data[9];
                        uiSpeed = (uiSpeed << 8) + g_ucU1RX_Data[10];
                     //   MotorYMove(g_lPulse, uiSpeed);
                        if (HangHao < 8) {
                            MotorYMoveTo(g_lPulse, uiSpeed);
                        }
                        else{}
                        break; //绝对运动 
                    case 6:g_lPulse = g_ucU1RX_Data[5];
                        g_lPulse = (g_lPulse << 8) + g_ucU1RX_Data[6]; 
                        ucMOTOR_DIR = g_ucU1RX_Data[7]; 
                        uiSpeed = g_ucU1RX_Data[8];
                        uiSpeed = (uiSpeed << 8) + g_ucU1RX_Data[9];                      
                        MotorYMove(g_lPulse, ucMOTOR_DIR, uiSpeed);
                        break; //正转        
                    case 7:g_lPulse = g_ucU1RX_Data[5];
                        g_lPulse = (g_lPulse << 8) + g_ucU1RX_Data[6]; 
                        ucMOTOR_DIR = g_ucU1RX_Data[7];
                        uiSpeed = g_ucU1RX_Data[8];
                        uiSpeed = (uiSpeed << 8) + g_ucU1RX_Data[9];       
                        MotorYMove(g_lPulse, ucMOTOR_DIR, uiSpeed);
                        break; //反转
                    case 3:
                        MotorYHome(g_tEE.uiYPulseHome,g_tEE.uiYSpeedHome,g_tEE.uiYSpeedLeave);
                        break;//复位 
                    case 4:g_lPulse = g_ucU1RX_Data[5];
                        g_lPulse = (g_lPulse << 8) + g_ucU1RX_Data[6];
                        uiSpeed = g_ucU1RX_Data[7];
                        uiSpeed = (uiSpeed << 8) + g_ucU1RX_Data[8];
                        if (HangHao < 8) {
                            MotorYMoveTo(g_lPulse, uiSpeed);
                        }
                        else{}
                        break; //绝对运动                           
                    default:
                        break;    
                }
            }

            g_uiFrmLth = 6;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0x00;       
            g_ucU1TX_Data[3] = g_uiFrmLth;
            g_ucU1TX_Data[4] = Flag_STATUS;  //状态位
            g_ucU1TX_Data[5] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);
            
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;
            
        /**************************打开激光器(0x08)*****************************/   
        case PCR_LEDCTRL:
            
            switch(g_ucU1RX_Data[4]){                                           //取LED
                case 1:                                                         //位控制，多路整体位控制
                    CTRLLED1=(g_ucU1RX_Data[5]&0x01)? 1:0; //FAM
                    CTRLLED2=(g_ucU1RX_Data[5]&0x02)? 1:0; //CY5
                    CTRLLED3=(g_ucU1RX_Data[5]&0x04)? 1:0; //VIC
                    CTRLLED4=(g_ucU1RX_Data[5]&0x08)? 1:0; //CY6                    
                    CTRLLED5=(g_ucU1RX_Data[5]&0x10)? 1:0; //ROX
                    CTRLLED6=(g_ucU1RX_Data[5]&0x20)? 1:0; //390

                    break;
                case 2:                                                         //低四位有效，多路选择扫描时有效
                    DglLedbuf=g_ucU1RX_Data[5]&0x3f;
                    break;
                default:
                    break;
            }        
            g_uiFrmLth = 6;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4] = Flag_STATUS;
            g_ucU1TX_Data[5] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);
            
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;
            /**********************获取当前温度值(0x09)*************************/      
        case PCR_RDTEMP:

            g_ucRealTemp_Chanel = g_ucU1RX_Data[4];                   
            switch(g_ucRealTemp_Chanel){
                case 0://环境温度
//                    Real_temp[0] = (unsigned int)(TempChn[0].fCurrentTemperature*100.0);   
//                    g_ucRealTemp_Chanel = 0;
                    break;                   
                case 1:Real_temp[0] = (unsigned int)(TempChn[0].fCurrentTemperature*100.0);   
                       g_ucRealTemp_Chanel = 0;
                       break;
                case 2:Real_temp[1] = (unsigned int)(TempChn[1].fCurrentTemperature*100.0);   
                       g_ucRealTemp_Chanel = 1;
                       break;
                case 3:Real_temp[2] = (unsigned int)(CAPReal_temp[1]*100.0);  // 热盖2
                       g_ucRealTemp_Chanel = 2;
                       break;
                case 4:Real_temp[3] = (unsigned int)((CAPReal_temp[0] + CAPReal_temp[1])/2 * 100.0); // 热盖平均值
                       g_ucRealTemp_Chanel = 3;
                       break;
                case 5:Real_temp[4] = (unsigned int)(TempChn[6].fCurrentTemperature*100.0);   
                       g_ucRealTemp_Chanel = 4;
                       break;
                case 6:Real_temp[5] = (unsigned int)(TempChn[5].fCurrentTemperature*100.0);   
                       g_ucRealTemp_Chanel = 5;
                       break;
                case 7:Real_temp[4] = (unsigned int)(TempChn[4].fCurrentTemperature*100.0);   
                       g_ucRealTemp_Chanel = 4;
                       break;
                case 8:Real_temp[4] = (unsigned int)(TempChn[4].fCurrentTemperature*100.0);   
                       g_ucRealTemp_Chanel = 4;
                       break;
                default :
                    break;
            }        
            g_uiFrmLth = 9;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;//桢长
            g_ucU1TX_Data[4] = Real_temp[g_ucRealTemp_Chanel]>>8;               //数据高位
            g_ucU1TX_Data[5] = Real_temp[g_ucRealTemp_Chanel]&0x00ff;           //数据低位
            g_ucU1TX_Data[6] = TempChn[g_ucRealTemp_Chanel].cTubeTempAriv;
            g_ucU1TX_Data[7] = Flag_STATUS;//状态位
            g_ucU1TX_Data[8] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);
            
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	 
            break; 
            
        case PCR_RTPCREMP://0x10    
            g_ucRealTemp_Chanel = g_ucU1RX_Data[4];                  
            g_ucRealTemp_Chanel = 4;
            Real_temp[4] =((TempChn[0].fCurrentTemperature + TempChn[1].fCurrentTemperature + TempChn[2].fCurrentTemperature
            +TempChn[3].fCurrentTemperature+TempChn[4].fCurrentTemperature+TempChn[5].fCurrentTemperature)/6)*100;

            g_uiFrmLth = 9;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;//桢长
            g_ucU1TX_Data[4] = Real_temp[g_ucRealTemp_Chanel]>>8;            //数据高位
            g_ucU1TX_Data[5] = Real_temp[g_ucRealTemp_Chanel]&0x00ff;      //数据低位
            g_ucU1TX_Data[6] =TempChn[g_ucRealTemp_Chanel].cTubeTempAriv;
            g_ucU1TX_Data[7] = Flag_STATUS;  //状态位
            g_ucU1TX_Data[8] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);
            
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;                 
            /**********************PCR热盖控制指令(0x0A)************************/   
       case PCR_SETCAP://0x0A
         
//            CAPPower = g_ucU1RX_Data[4];
//            CAPPower = (CAPPower<<8) + g_ucU1RX_Data[5];
//            if(CAPPower < 12000) CAPTarget_temp[0] = CAPTarget_temp[1] = CAPPower/100;//不超过120℃，对热盖进行赋值
            g_uiFrmLth = 6;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1]  = g_ucCMD1|0X80;
            g_ucU1TX_Data[2]   = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4] = Flag_STATUS;
            g_ucU1TX_Data[5]   = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);
            
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;      
            /*********************软件采集PCR数据（0x0c）***********************/               
     case RD_PCRDATA://0x0C 

            g_ucPCRDATA_Chanel=g_ucU1RX_Data[4]; 
            ucBuffer_Data[0]=((g_ucCMD1|0x80)<<8)+FRAME_HEAD;
            ucBuffer_Data[1]=(ZLENTH1<<8)+0;//帧长+CMDNO，
            g_ucU1RX_Data[3]=0;
           
            sort(g_uiMPPCtemp,0,20);//快速排序
            for(i=5;i<15;i++){
                lMPPCtemp += g_uiMPPCtemp[i];
            }           
            lMPPCtemp = lMPPCtemp/10;
            switch(g_ucPCRDATA_Chanel){//通道选择	
                case 1://FAM
                    HangHao=0;
                    for(j=0;j<4;j++){
                        for(i=j*7;i<(6+j*7);i++){
                            if(uiAD_MaxFAM[i] > g_tEE.FAM_MPPCB){
                                uiAD_Max[i-j] = uiAD_MaxFAM[i] - g_tEE.FAM_MPPCB;               
                                uiAD_Max[i-j] = uiAD_Max[i-j] / (g_tEE.FAM_MPPCTk1* lMPPCtemp* lMPPCtemp+ g_tEE.FAM_MPPCTk2* lMPPCtemp + g_tEE.FAM_MPPCTb1);
                                uiAD_Max[i-j] = uiAD_Max[i-j] + g_tEE.FAM_MPPCB;       
                                uiAD_Max[i-j] = (g_fSFAMk[i-j] * uiAD_Max[i-j] + g_fSFAMb[i-j]);  
                            }else{
                                uiAD_Max[i-j] = uiAD_MaxFAM[i];
                                uiAD_Max[i-j] = (g_fSFAMk[i-j] * uiAD_Max[i-j] + g_fSFAMb[i-j]); 
                            }
                        } 
                    }
                    break; 
                case 3: //VIC
                    HangHao=0;
                    for(j=0;j<4;j++){
                        for(i=j*7;i<(6+j*7);i++){
                            if(uiAD_MaxVIC[i] > g_tEE.VIC_MPPCB){ 
                                uiAD_Max[i-j] = uiAD_MaxVIC[i] - g_tEE.VIC_MPPCB;
                                uiAD_Max[i-j] = uiAD_Max[i-j] / (g_tEE.VIC_MPPCTk1* lMPPCtemp* lMPPCtemp+ g_tEE.VIC_MPPCTk2* lMPPCtemp + g_tEE.VIC_MPPCTb1);
                                uiAD_Max[i-j] = uiAD_Max[i-j] + g_tEE.VIC_MPPCB;
                                uiAD_Max[i-j] = (g_fSVICk[i-j] * uiAD_Max[i-j] + g_fSVICb[i-j]);
                            }else{
                                uiAD_Max[i-j] = uiAD_MaxVIC[i];
                                uiAD_Max[i-j] = (g_fSVICk[i-j] * uiAD_Max[i-j] + g_fSVICb[i-j]);
                            }
                        } 
                    }                    
                break;                    
     
                case 5://ROX
                    HangHao=0;
                    for(j=0;j<4;j++){
                        for(i=j*7;i<(6+j*7);i++){
                            if(uiAD_MaxROX[i] > g_tEE.ROX_MPPCB){ 
                                uiAD_Max[i-j] = uiAD_MaxROX[i] - g_tEE.ROX_MPPCB;
                                uiAD_Max[i-j] = uiAD_Max[i-j] / (g_tEE.ROX_MPPCTk1* lMPPCtemp* lMPPCtemp+ g_tEE.ROX_MPPCTk2* lMPPCtemp + g_tEE.ROX_MPPCTb1);
                                uiAD_Max[i-j] = uiAD_Max[i-j] + g_tEE.ROX_MPPCB;
                                uiAD_Max[i-j] = (g_fSROXk[i-j] * uiAD_Max[i-j] + g_fSROXb[i-j]);
                            }else{
                                uiAD_Max[i-j] = uiAD_MaxROX[i];  
                                uiAD_Max[i-j] = (g_fSROXk[i-j] * uiAD_Max[i-j] + g_fSROXb[i-j]);
                            }
                        } 
                    }                    
                break;  
//                
                case 2://CY5
                    HangHao=0;
                    for(j=0;j<4;j++){
                        for(i=j*7;i<(6+j*7);i++){
                            if(uiAD_MaxCY5[i] > g_tEE.CY5_MPPCB){
                                uiAD_Max[i-j] = uiAD_MaxCY5[i] - g_tEE.CY5_MPPCB;
                                uiAD_Max[i-j] = uiAD_Max[i-j]/ (g_tEE.CY5_MPPCTk1* lMPPCtemp* lMPPCtemp+ g_tEE.CY5_MPPCTk2* lMPPCtemp + g_tEE.CY5_MPPCTb1);
                                uiAD_Max[i-j] = uiAD_Max[i-j] + g_tEE.CY5_MPPCB;
                                uiAD_Max[i-j] = (g_fSCY5k[i-j] * uiAD_Max[i-j] + g_fSCY5b[i-j]);
                            }else{
                                uiAD_Max[i-j] = uiAD_MaxCY5[i];
                                uiAD_Max[i-j] = (g_fSCY5k[i-j] * uiAD_Max[i-j] + g_fSCY5b[i-j]);
                            }
                        } 
                    }                    
                break;   
                case 4://CY6
                    HangHao=0;
                    for(j=0;j<4;j++){
                        for(i=j*7;i<(6+j*7);i++){
                            if(uiAD_MaxCY6[i] > g_tEE.CY6_MPPCB){
                                uiAD_Max[i-j] = uiAD_MaxCY6[i]- g_tEE.CY6_MPPCB;
                                uiAD_Max[i-j] = uiAD_Max[i-j] / (g_tEE.CY6_MPPCTk1* lMPPCtemp* lMPPCtemp+ g_tEE.CY6_MPPCTk2* lMPPCtemp + g_tEE.CY6_MPPCTb1);
                                uiAD_Max[i-j] = uiAD_Max[i-j] + g_tEE.CY6_MPPCB;
                                uiAD_Max[i-j] = (g_fSCY6k[i-j] * uiAD_Max[i-j] + g_fSCY6b[i-j]);
                            }else{
                                uiAD_Max[i-j] = uiAD_MaxCY6[i];
                                uiAD_Max[i-j] = (g_fSCY6k[i-j] * uiAD_Max[i-j] + g_fSCY6b[i-j]);
                            }
                        } 
                    }                    
                break;         
                
                case 6://390
                    HangHao=0;
                    for(j=0;j<4;j++){
                        for(i=j*7;i<(6+j*7);i++){
                            if(uiAD_Max390[i] > g_tEE._390_MPPCB){
                                uiAD_Max[i-j] = uiAD_Max390[i]- g_tEE._390_MPPCB;
                                uiAD_Max[i-j] = uiAD_Max[i-j] / (g_tEE._390_MPPCTk1* lMPPCtemp* lMPPCtemp+ g_tEE._390_MPPCTk2* lMPPCtemp + g_tEE._390_MPPCTb1);
                                uiAD_Max[i-j] = uiAD_Max[i-j] + g_tEE._390_MPPCB;
                                uiAD_Max[i-j] = (g_fS390k[i-j] * uiAD_Max[i-j] + g_fS390b[i-j]);
                            }else{
                                uiAD_Max[i-j] = uiAD_Max390[i];
                                uiAD_Max[i-j] = (g_fS390k[i-j] * uiAD_Max[i-j] + g_fS390b[i-j]);
                            }
                        } 
                    }                    
                break;    
                
            default:
                break;
            }

            for(GlobalNum1=0;GlobalNum1<95;GlobalNum1++){
                if (uiAD_Max[GlobalNum1] > 60000)uiAD_Max[GlobalNum1] = 60000;
                if (uiAD_Max[GlobalNum1] < 100)uiAD_Max[GlobalNum1] = 100;                
                
                ucBuffer_Data[2+GlobalNum1]=uiAD_Max[GlobalNum1];//Frame
                g_ucU1RX_Data[3] += ucBuffer_Data[2+GlobalNum1]>>8;
                g_ucU1RX_Data[3] += ucBuffer_Data[2+GlobalNum1]&0xff;//U1RBuff1[3] is temporairly used for checksum
            }
            
            if(g_ucMPPCtemp == 1){
                ucBuffer_Data[97] = (unsigned int)lMPPCtemp;//The last channel data is uploaded to MPPC Temperature
                g_ucU1RX_Data[3] += ucBuffer_Data[97]>>8;
                g_ucU1RX_Data[3] += ucBuffer_Data[97]&0xff;//U1RBuff1[3] is temporairly used for checksum
            }
            else{
                if (uiAD_Max[95] > 60000)uiAD_Max[95] = 60000;
                if (uiAD_Max[95] < 100)uiAD_Max[95] = 100;                 
                ucBuffer_Data[97] = uiAD_Max[95];//The final channel data assignment is uploaded
                g_ucU1RX_Data[3] += ucBuffer_Data[97]>>8;
                g_ucU1RX_Data[3] += ucBuffer_Data[97]&0xff;//U1RBuff1[3] is temporairly used for checksum  
            }
            
            g_ucU1RX_Data[3] +=ucBuffer_Data[0]>>8;
            g_ucU1RX_Data[3] +=ucBuffer_Data[0]&0xff;
            g_ucU1RX_Data[3] +=ucBuffer_Data[1]>>8;
            g_ucU1RX_Data[3] +=ucBuffer_Data[1]&0xff;
            ucBuffer_Data[GlobalNum1+3]=g_ucU1RX_Data[3]<<8;//Send low bit first

            memset( uiAD_Max,0,96*sizeof(unsigned int));
            while(DMA1CONbits.CHEN);
            DMA1CNT=((ucBuffer_Data[1]>>8)-1);
            DMA1CONbits.CHEN=1;//Start UART1 DMA Transfer
            DMA1REQbits.FORCE =1;           
            break;                
        /***********************设置MPPC增益(0x0d)******************************/            
        case PCR_PMT:
            MPPCPower = g_ucU1RX_Data[4];
            MPPCPower = (MPPCPower<<8) + g_ucU1RX_Data[5];
            SET_DA(DA_FAM,1);//54.5V

            
            g_uiFrmLth  = 6;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4] = Flag_STATUS;  //状态位
            g_ucU1TX_Data[5] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);           
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break; 
            /**********************设置状态灯指令（0x0f）***********************/   
       case PCR_STALED:
            g_ucSTATE_RUN = g_ucU1RX_Data[4];//实验开始状态置2，实验结束状态置1
            
            if(g_ucSTATE_RUN == 2){//实验开始，热盖温度设置成实验需求温度
                CAPTarget_temp[0] = CAPTarget_temp[1] = g_tEE.CAPTemp_PCR;
            }
            else if(g_ucSTATE_RUN == 1){//实验结束或空闲，热盖温度设置成初始温度，block设置成开机默认温度。
                CAPTarget_temp[0] = g_tEE.CAPTarget_temp[0];
                CAPTarget_temp[1] = g_tEE.CAPTarget_temp[1];
                
                if(g_usEERadiatorOvertemp >= 60)g_usEERadiatorOvertemp = 60;
                if(g_usEERadiatorOvertemp < 20)g_usEERadiatorOvertemp = 20;    

                for (i = 0; i < 6; i++) {                   //上电默认60℃
                    TempChn[i].fBlockTargetTemp =60;
                    TempChn[i].cPeltierRun = 1;
                    ScheduleOperate(i);
                }
                
                MotorYHome(g_tEE.uiYPulseHome,g_tEE.uiYSpeedHome,g_tEE.uiYSpeedLeave);                                             
            }
             
            g_uiFrmLth = 6;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4] = Flag_STATUS;  //状态位
            g_ucU1TX_Data[5] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);         
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;  
        /**************************** 读取EE 指令(0x11)************************/  
        case READ_EEPROM:            
            uiEE_address = g_ucU1RX_Data[4];//1MB的EEPROM的首地址
            uiEE_address = (uiEE_address << 8) + g_ucU1RX_Data[5]; 
            uiEE_address = (uiEE_address << 8) + g_ucU1RX_Data[6];           
            GlobalTmp	 = g_ucU1RX_Data[7];//EEPROM读取的偏移量，或者说是长度,一般不能超过200，或者＜DMA发送缓存
            
            for(i=0;i<GlobalTmp;i++){
                g_ucU1TX_Data[FRAME_LTHL_INDEX+i] = EE_read(uiEE_address+i);
            }
            g_uiFrmLth = GlobalTmp+6;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;//地址
            g_ucU1TX_Data[3] =  g_uiFrmLth & 0xff;
            g_ucU1TX_Data[g_uiFrmLth-FRAME_STATE_INDEX-1] = Flag_STATUS;    
            g_ucU1TX_Data[g_uiFrmLth-FRAME_CRC_INDEX-1] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);                       
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;           
        /*************************** 写入EE 指令(0x12)*************************/  
        case WRITE_EEPROM:
            uiEE_address = g_ucU1RX_Data[4];                                    //首地址
            uiEE_address = (uiEE_address << 8) + g_ucU1RX_Data[5]; 
            uiEE_address = (uiEE_address << 8) + g_ucU1RX_Data[6];

            if((uiEE_address >= 0x20)&&(uiEE_address < 0x40)){//限制上位机在EE地址：0x20-0x3F范围内写入权限
                
            }else{
                GlobalTmp = g_ucU1RX_Data[3]-8;                                     //写入字节数
                for(i=0;i<GlobalTmp;i++){
                    EE_write(uiEE_address+i,g_ucU1RX_Data[7+i]);                    //写入EEPROM
                    Delay_ms(10);
                }
                Read_Sys_EE(uiEE_address);
            }
            g_uiFrmLth = 6;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4] = Flag_STATUS;  //状态标志位
            g_ucU1TX_Data[5] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);
                        
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;
        /************************** 获取光电开关 指令(0x15)**********************/     
        case PCR_RDSENSOR:
            
            g_uiFrmLth = 7;
            
            if(HOMEX==1)Sensor = 1;
            else        Sensor = 0;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4] = Sensor;
            g_ucU1TX_Data[5] = Flag_STATUS;  //状态标志位
            g_ucU1TX_Data[6] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);
            
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;
        /************************** 获取AD7606 指令(0x18)**********************/   
        case GET_AD7606://0x17    
            
            g_uiFrmLth = 22;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;

            CNVSTADC7606();
            while (ADBUSY);  
            for(i=0;i<6;i++){
                UARTAD_buff[i] = 32767-RdADC7606();
            }
            for(i=6;i<8;i++){
                UARTAD_buff[i] = RdADC7606();
            }            
            for(i=0;i<8;i++){
                g_ucU1TX_Data[FRAME_LTHL_INDEX+i*2]   = UARTAD_buff[i]>>8;
                g_ucU1TX_Data[FRAME_LTHL_INDEX+i*2+1] = (unsigned char)UARTAD_buff[i];
            }
            g_ucU1TX_Data[g_uiFrmLth-FRAME_STATE_INDEX-1] = Flag_STATUS;  //状态位
            g_ucU1TX_Data[g_uiFrmLth-FRAME_CRC_INDEX-1] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);
            
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;  
        /*************************** 获取温度 指令(0x18)***********************/   
        case PCR_RDADC:          
            g_uiFrmLth = 22;
            g_ucU1TX_Data[0]  = FRAME_HEAD;
            g_ucU1TX_Data[1]  = g_ucCMD1|0X80;
            g_ucU1TX_Data[2]  = 0;
            g_ucU1TX_Data[3]  = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4]  = dTemperatureAD[0] >> 8;
            g_ucU1TX_Data[5]  = (unsigned char) dTemperatureAD[0];
            g_ucU1TX_Data[6]  = dTemperatureAD[1] >> 8;
            g_ucU1TX_Data[7]  = (unsigned char) dTemperatureAD[1];
            g_ucU1TX_Data[8]  = dTemperatureAD[2] >> 8;
            g_ucU1TX_Data[9]  = (unsigned char) dTemperatureAD[2];
            g_ucU1TX_Data[10] = dTemperatureAD[3] >> 8;
            g_ucU1TX_Data[11] = (unsigned char) dTemperatureAD[3];
            g_ucU1TX_Data[12] = dTemperatureAD[4] >> 8;
            g_ucU1TX_Data[13] = (unsigned char) dTemperatureAD[4];
            g_ucU1TX_Data[14] = dTemperatureAD[5] >> 8;
            g_ucU1TX_Data[15] = (unsigned char) dTemperatureAD[5];
            g_ucU1TX_Data[16] = dTemperatureAD[6] >> 8; 
            g_ucU1TX_Data[17] = (unsigned char) dTemperatureAD[6];        //热盖1
            g_ucU1TX_Data[18] = dTemperatureAD[7] >> 8;
            g_ucU1TX_Data[19] = (unsigned char) dTemperatureAD[7];        //热盖2
            g_ucU1TX_Data[20] = Flag_STATUS; //状态位
            g_ucU1TX_Data[21] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);                        
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;
        /*************************** 设置风扇 指令(0x1C)***********************/    
        case PCR_FAN:           
            FanCount  = g_ucU1RX_Data[4];
            MPPCPower = g_ucU1RX_Data[5];
            MPPCPower = (MPPCPower<<8) + g_ucU1RX_Data[6];           
            FANOC_Set(FanCount,MPPCPower);            
            g_uiFrmLth = 6;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4] = Flag_STATUS;  //状态位
            g_ucU1TX_Data[5] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);           
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;  
        /*************************** 设置IO 指令(0x1E)*************************/    
        case PCR_IO:         
            g_uiFrmLth = 6;           
            if(g_ucU1RX_Data[4] == 255){      //不使能PID控温
                g_ucENABLE = 0;
            }else if(g_ucU1RX_Data[4] == 254){//使能PID控温
                g_ucENABLE = 1;
            }else{
                SetIO(g_ucU1RX_Data[4],g_ucU1RX_Data[5]);   
            }                     
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4] = Flag_STATUS;  //状态位
            g_ucU1TX_Data[5] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);           
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;
            break;            
        /*****************************获取IO（0xE0）***************************/
        case GET_IO:
            Get_IOstate = Get_IO(g_ucU1RX_Data[4]);
            g_uiFrmLth = 7;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1 | 0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth; //
            g_ucU1TX_Data[4] = Get_IOstate; //获取的IO状态
            g_ucU1TX_Data[5] = Flag_STATUS; //状态位
            g_ucU1TX_Data[6] = (unsigned char) Check(g_ucU1TX_Data, g_uiFrmLth - 1);
            while (DMA3CONbits.CHEN);
            DMA3CNT = (g_uiFrmLth - 1);
            DMA3CONbits.CHEN = 1;
            DMA3REQbits.FORCE = 1;
            break;                 
        /************************** SET_PWM 指令(0x31)*************************/
        case SET_PWM:       
            ucPWMindex = g_ucU1RX_Data[4];
            lPWMstate = g_ucU1RX_Data[5];
            lPWMstate = (lPWMstate << 8) + g_ucU1RX_Data[6];
            ucCtrlMode = g_ucU1RX_Data[7];
            if (ucCtrlMode == 0) {
                SetPWM(ucPWMindex, lPWMstate);
            } else if (ucCtrlMode == 1) {
                SetPWM(ucPWMindex, -lPWMstate);
            } else {}                                  
            g_uiFrmLth = 6;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1 | 0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth;
            g_ucU1TX_Data[4] = 0x00; //状态位
            g_ucU1TX_Data[5] = (unsigned char) Check(g_ucU1TX_Data, g_uiFrmLth - 1);
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;
        /*************************** 获取PWM指令(0x32)***********************/   
        case GET_PWM:          
            g_uiFrmLth = 18;
            g_ucU1TX_Data[0]  = FRAME_HEAD;
            g_ucU1TX_Data[1]  = g_ucCMD1|0X80;
            g_ucU1TX_Data[2]  = 0;
            g_ucU1TX_Data[3]  = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4]  = g_uiGetPWM[0] >> 8;
            g_ucU1TX_Data[5]  = (unsigned char) g_uiGetPWM[0];
            g_ucU1TX_Data[6]  = g_uiGetPWM[1] >> 8;
            g_ucU1TX_Data[7]  = (unsigned char) g_uiGetPWM[1];
            g_ucU1TX_Data[8]  = g_uiGetPWM[2] >> 8;
            g_ucU1TX_Data[9]  = (unsigned char) g_uiGetPWM[2];
            g_ucU1TX_Data[10] = g_uiGetPWM[3] >> 8;
            g_ucU1TX_Data[11] = (unsigned char) g_uiGetPWM[3];
            g_ucU1TX_Data[12] = g_uiGetPWM[4] >> 8;
            g_ucU1TX_Data[13] = (unsigned char) g_uiGetPWM[4];
            g_ucU1TX_Data[14] = g_uiGetPWM[5] >> 8;
            g_ucU1TX_Data[15] = (unsigned char) g_uiGetPWM[5];
            g_ucU1TX_Data[16] = Flag_STATUS; //状态位
            g_ucU1TX_Data[17] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);                        
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;            
            /********************PCR设置加热模式指令(0x25)**********************/   
       case PCR_TUBEMODE:
            g_uiFrmLth = 6;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4] = Flag_STATUS;  //状态位
            g_ucU1TX_Data[5] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);           
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break; 
            /***********************PCR进仓指令(0x26)***************************/   
        case PCR_INBOX:          
            g_uiFrmLth = 6;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4] = Flag_STATUS;  //状态位
            g_ucU1TX_Data[5] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);        
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;               
            /****************PCR获取系统状态标志位指令(0x28)*********************/   
        case PCR_STATEBIT://0x28 

            g_uiFrmLth = 8;
            g_ucU1TX_Data[0] = FRAME_HEAD;
            g_ucU1TX_Data[1] = g_ucCMD1|0X80;
            g_ucU1TX_Data[2] = 0;
            g_ucU1TX_Data[3] = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4] = 0x00;
            g_ucU1TX_Data[5] = 0x00;
            g_ucU1TX_Data[6] = Flag_STATUS;  //状态位
            g_ucU1TX_Data[7] = (unsigned char)Check(g_ucU1TX_Data,g_uiFrmLth-1);
            
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;
            /****************获取6路温度指令(0x43)*********************/             
        case PCR_TEMP://0x43
            
            if((TempChn[0].cTubeTempAriv == 1)||(TempChn[1].cTubeTempAriv == 1)||(TempChn[2].cTubeTempAriv == 1)||
                (TempChn[3].cTubeTempAriv == 1)||(TempChn[4].cTubeTempAriv == 1)||(TempChn[5].cTubeTempAriv == 1)){
                g_cTubeTempAriv = 1;
            }else{
                g_cTubeTempAriv = 0;
            } 
            g_uiFrmLth = 19;
            g_ucU1TX_Data[0]  = FRAME_HEAD;
            g_ucU1TX_Data[1]  = g_ucCMD1|0X80;
            g_ucU1TX_Data[2]  = 0;
            g_ucU1TX_Data[3]  = g_uiFrmLth & 0xff;
            g_ucU1TX_Data[4]  = (unsigned int)(TempChn[0].fCurrentTemperature*100.0) >> 8;
            g_ucU1TX_Data[5]  = (unsigned char) (TempChn[0].fCurrentTemperature*100.0);
            g_ucU1TX_Data[6]  = (unsigned int)(TempChn[1].fCurrentTemperature*100.0) >> 8;
            g_ucU1TX_Data[7]  = (unsigned char) (TempChn[1].fCurrentTemperature*100.0);
            g_ucU1TX_Data[8]  = (unsigned int)(TempChn[2].fCurrentTemperature*100.0) >> 8;
            g_ucU1TX_Data[9]  = (unsigned char) (TempChn[2].fCurrentTemperature*100.0);
            g_ucU1TX_Data[10] = (unsigned int)(TempChn[3].fCurrentTemperature*100.0) >> 8;
            g_ucU1TX_Data[11] = (unsigned char) (TempChn[3].fCurrentTemperature*100.0);
            g_ucU1TX_Data[12] = (unsigned int)(TempChn[4].fCurrentTemperature*100.0) >> 8;
            g_ucU1TX_Data[13] = (unsigned char) (TempChn[4].fCurrentTemperature*100.0);
            g_ucU1TX_Data[14] = (unsigned int)(TempChn[5].fCurrentTemperature*100.0) >> 8;
            g_ucU1TX_Data[15] = (unsigned char) (TempChn[5].fCurrentTemperature*100.0);
            g_ucU1TX_Data[16] = g_cTubeTempAriv;
            g_ucU1TX_Data[17] = Flag_STATUS; //状态位
            g_ucU1TX_Data[18] = (unsigned char) Check(g_ucU1TX_Data, g_uiFrmLth - 1);
                        
            while(DMA3CONbits.CHEN);        
            DMA3CNT=(g_uiFrmLth-1);
            DMA3CONbits.CHEN  = 1;		
            DMA3REQbits.FORCE = 1;	
            break;           
            /*********************软件采集PCR全部数据（0xFF）***********************/   
        case RD_PCRALLDATA: 
            
            ucBuffer_Data[0]=((g_ucCMD1|0x80)<<8)+FRAME_HEAD;
            ucBuffer_Data[1]=(0<<8)+0;                                          //帧长+CMDNO，
            ucBuffer_Data[2]=ZLENTH;                                            //帧长+CMDNO，
  
            sum=0;
            for(i=0;i<ZLENTH/2;i++){                                            //校验和
                sum+=ucBuffer_Data[i];
            }
            ucBuffer_Data[ZLENTH/2-1]=(sum<<8)+Flag_STATUS;
            
            while(DMA1CONbits.CHEN);
            DMA1CNT=(ucBuffer_Data[2]-1);
            DMA1CONbits.CHEN  = 1;                                              //启动UART1 DMA传输	
            DMA1REQbits.FORCE = 1;
            
            break; 
        default:
            break;
             
    }
    g_ucUART1_flag  = 0;
    g_uiUart1_No    = 0;
    g_ucHeaderFlag1 = 0;
    memset(g_ucU1RX_Data,0,g_uiLth1*sizeof(unsigned char));
    g_BUSY1 = 0;
}