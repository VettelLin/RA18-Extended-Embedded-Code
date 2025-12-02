#ifndef __AD7606_H
#define	__AD7606_H

#ifdef  __AD7606_DEF
#define EXTERN_AD7606
#else
#define EXTERN_AD7606 extern
#endif

#define CNVST         LATJbits.LATJ3
#define ADRST         LATJbits.LATJ1
#define ADRD          LATJbits.LATJ0
#define ADBUSY        PORTAbits.RA7

//#define AD7606_OS0    LATAbits.LATA7            //控制AD7606过采样倍率
#define AD7606_OS1    LATAbits.LATA6            //控制AD7606过采样倍率
#define AD7606_OS2    LATJbits.LATJ10           //控制AD7606过采样倍率

EXTERN_AD7606 unsigned char AD_Enable;

EXTERN_AD7606 unsigned char FAMLED1;
EXTERN_AD7606 unsigned char VICLED1;
EXTERN_AD7606 unsigned char ROXLED1;
EXTERN_AD7606 unsigned char CY5LED1;
EXTERN_AD7606 unsigned char CY6LED1;
EXTERN_AD7606 unsigned char _390LED1;

EXTERN_AD7606 inline void InitADC7606();
EXTERN_AD7606 inline void CNVSTADC7606(void);
EXTERN_AD7606 inline unsigned short RdADC7606(void);
EXTERN_AD7606 void Bubble_Sort(unsigned int *Array,unsigned char n);
EXTERN_AD7606 void sort(unsigned int *a, int left, int right);

#endif	/* AD7606_H */