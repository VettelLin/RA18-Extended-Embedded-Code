#ifndef __PIN_H
#define	__PIN_H

#ifdef  __PIN_DEF
#define EXTERN_PIN
#else
#define EXTERN_PIN extern
#endif

#define		CTRLLED1	_LATJ7          //LED0FAM
#define		CTRLLED3	_LATG14         //LED1VIC
#define		CTRLLED5	_LATG12         //LED2ROX
#define		CTRLLED2	_LATG13         //LED3CY5
#define		CTRLLED4	_LATG15         //LED4CY6
#define		CTRLLED6	_LATJ9          //LED6_390
    
#define		FAMLED      CTRLLED1        //LED0
#define		VICLED      CTRLLED3        //LED1
#define		ROXLED      CTRLLED5        //LED2
#define		CY5LED      CTRLLED2        //LED3
#define		CY6LED      CTRLLED4        //LED4
#define		_390LED     CTRLLED6        //LED6

#define		STU1        _LATK14         //STU1
#define		STU2        _LATK15         //STU2

#define		POWER_STU1        _LATA14         //整机电源灯
#define		STATE_STU2        _LATA15         //整机状态灯

#define     REK         _RH3            //门禁检测

#define     PIC_IN1     PORTJbits.RJ8     //
#define     PIC_IN2     PORTHbits.RH2      //
//#define     PIC_IN3     PORTFbits.RF1       //
//#define     PIC_IN4     PORTAbits.RA6       //
#define     PIC_IN5     PORTHbits.RH3       //
//#define     PIC_IN6     PORTEbits.RE5       //
//#define     PIC_IN7     PORTEbits.RE4 




#define     LED1        1
#define     LED2        2
#define     LED3        3
#define     LED4        4
#define     LED5        5
#define     LED6        6
#define     LEDALL      7

EXTERN_PIN unsigned int LEDCount;
EXTERN_PIN void PIN_Initialize(void);
EXTERN_PIN void SetIO(unsigned char index,unsigned char state);
EXTERN_PIN unsigned int Get_IO(unsigned char uc_CH);

#endif	/* XC_HEADER_TEMPLATE_H */

