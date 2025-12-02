#ifndef __INTERRUPT_H
#define	__INTERRUPT_H

#ifdef  __INTERRUPT_DEF
#define EXTERN_INTERRUPT
#else
#define EXTERN_INTERRUPT extern
#endif

EXTERN_INTERRUPT short AD7606[8];
EXTERN_INTERRUPT unsigned char SampleNo;
EXTERN_INTERRUPT unsigned char g_ucSampleNo_STU;
EXTERN_INTERRUPT unsigned char g_ucSTATE_RUN;//系统状态灯标志位
EXTERN_INTERRUPT unsigned char g_ucSTATE_CAP;//热盖温度到温标志位
EXTERN_INTERRUPT unsigned char ADC7606Enable;

#define     SCAN_X       576//孔X轴方向间距
#define     SCAN_Y       480//孔Y轴方向间距
#define     REAGENT_INSTANCE    216 //理论计算孔间距240 实际测试孔间距216   FAM间距
#define     SUM                 20  //
#define     SUM1                30  //
#define     COUNT1              100 //两倍数据数

EXTERN_INTERRUPT unsigned char FAMCount,g_ucFAMLED,g_ucFAMLED_CrossTalk; 
EXTERN_INTERRUPT unsigned char VICCount,g_ucVICLED,g_ucVICLED_CrossTalk;
EXTERN_INTERRUPT unsigned char ROXCount,g_ucROXLED,g_ucROXLED_CrossTalk;
EXTERN_INTERRUPT unsigned char CY5Count,g_ucCY5LED,g_ucCY5LED_CrossTalk;
EXTERN_INTERRUPT unsigned char CY6Count,g_ucCY6LED,g_ucCY6LED_CrossTalk;
EXTERN_INTERRUPT unsigned char _390Count,g_uc390LED,g_uc390LED_CrossTalk;

EXTERN_INTERRUPT unsigned int  FAMData_num;
EXTERN_INTERRUPT unsigned int  VICData_num;
EXTERN_INTERRUPT unsigned int  ROXData_num;
EXTERN_INTERRUPT unsigned int  CY5Data_num;
EXTERN_INTERRUPT unsigned int  CY6Data_num;
EXTERN_INTERRUPT unsigned int  _390Data_num;
EXTERN_INTERRUPT unsigned int  TEMP_num;

//EXTERN_INTERRUPT unsigned int  FAMData[13][100];//FAM光路孔数据
//EXTERN_INTERRUPT unsigned int  VICData[13][100];
//EXTERN_INTERRUPT unsigned int  ROXData[13][100];
//EXTERN_INTERRUPT unsigned int  CY5Data[13][100];
//EXTERN_INTERRUPT unsigned int  CY6Data[13][100];

EXTERN_INTERRUPT unsigned int FAMData[13][40] __attribute__((eds));
EXTERN_INTERRUPT unsigned int VICData[13][40] __attribute__((eds));
EXTERN_INTERRUPT unsigned int ROXData[13][40] __attribute__((eds));
EXTERN_INTERRUPT unsigned int CY5Data[13][40] __attribute__((eds));
EXTERN_INTERRUPT unsigned int CY6Data[13][40] __attribute__((eds));
EXTERN_INTERRUPT unsigned int _390Data[13][40] __attribute__((eds));

EXTERN_INTERRUPT unsigned int  g_uiScanFAM[13];//FAM光路13个孔位
EXTERN_INTERRUPT unsigned int  g_uiScanVIC[13];
EXTERN_INTERRUPT unsigned int  g_uiScanROX[13];
EXTERN_INTERRUPT unsigned int  g_uiScanCY5[13];
EXTERN_INTERRUPT unsigned int  g_uiScanCY6[13];
EXTERN_INTERRUPT unsigned int  g_uiScan390[13];

EXTERN_INTERRUPT unsigned int g_uiScanFAM_F1,g_uiScanFAM_F12,g_uiScanFAM_R1,g_uiScanFAM_R12,g_uiFAM_F,g_uiFAM_R;
EXTERN_INTERRUPT unsigned int g_uiScanVIC_F1,g_uiScanVIC_F12,g_uiScanVIC_R1,g_uiScanVIC_R12,g_uiVIC_F,g_uiVIC_R;
EXTERN_INTERRUPT unsigned int g_uiScanROX_F1,g_uiScanROX_F12,g_uiScanROX_R1,g_uiScanROX_R12,g_uiROX_F,g_uiROX_R;
EXTERN_INTERRUPT unsigned int g_uiScanCY5_F1,g_uiScanCY5_F12,g_uiScanCY5_R1,g_uiScanCY5_R12,g_uiCY5_F,g_uiCY5_R;
EXTERN_INTERRUPT unsigned int g_uiScanCY6_F1,g_uiScanCY6_F12,g_uiScanCY6_R1,g_uiScanCY6_R12,g_uiCY6_F,g_uiCY6_R;
EXTERN_INTERRUPT unsigned int g_uiScan390_F1,g_uiScan390_F12,g_uiScan390_R1,g_uiScan390_R12,g_ui390_F,g_ui390_R;

EXTERN_INTERRUPT unsigned int  g_uiMPPCtemp[30],g_uiFRPLS,g_uiKongJianJuPLS;
EXTERN_INTERRUPT unsigned int  g_usEERadiatorOvertemp;//开机block预热温度
EXTERN_INTERRUPT unsigned char MPPCnum,g_ucENABLE,MOTORX_DIR_scan,MOTORY_DIR_scan,ucCtrlMode; 
EXTERN_INTERRUPT unsigned int  g_uiScanPulseX,g_uliRunningPulseY,g_uliRunningPulseZ;
EXTERN_INTERRUPT unsigned char g_ucMPPCtemp;//MPPC温度数据代替第96孔数据上传标志位，设置1代表允许。
EXTERN_INTERRUPT void InitINT2(void);
EXTERN_INTERRUPT void ProcessADCSamples(unsigned int * AdcBuffer);

#endif	/* XC_HEADER_TEMPLATE_H */

