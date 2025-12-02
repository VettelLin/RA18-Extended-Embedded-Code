#ifndef __DMA_H
#define	__DMA_H

#ifdef  __DMA_DEF
#define EXTERN_DMA
#else
#define EXTERN_DMA extern
#endif

#define LONG_DATA       0xCB
#define SHORT_DATA      0x13

#define MAX_CHNUM       5           // Highest Analog input number enabled for alternate sampling
#define SAMP_BUFF_SIZE  16          // Size of the input buffer per analog input
#define ADSIZE          1

EXTERN_DMA struct
{
    unsigned int Adc1Ch0[ADSIZE];
    unsigned int Adc1Ch1[ADSIZE];
    unsigned int Adc1Ch2[ADSIZE];
    unsigned int Adc1Ch3[ADSIZE];
    unsigned int Adc1Ch4[ADSIZE];
    unsigned int Adc1Ch5[ADSIZE];
    unsigned int Adc1Ch6[ADSIZE];
    unsigned int Adc1Ch7[ADSIZE];

    unsigned int Adc1Ch10[ADSIZE];
    unsigned int Adc1Ch11[ADSIZE];
    unsigned int Adc1Ch12[ADSIZE];
    unsigned int Adc1Ch13[ADSIZE];
    unsigned int Adc1Ch14[ADSIZE];
    unsigned int Adc1Ch15[ADSIZE];
} BufferA;
//BufferA __attribute__((space(eds)));;

EXTERN_DMA struct
{
    unsigned int Adc1Ch0[ADSIZE];
    unsigned int Adc1Ch1[ADSIZE];
    unsigned int Adc1Ch2[ADSIZE];
    unsigned int Adc1Ch3[ADSIZE];
    unsigned int Adc1Ch4[ADSIZE];
    unsigned int Adc1Ch5[ADSIZE];
    unsigned int Adc1Ch6[ADSIZE];
    unsigned int Adc1Ch7[ADSIZE];

    unsigned int Adc1Ch10[ADSIZE];
    unsigned int Adc1Ch11[ADSIZE];
    unsigned int Adc1Ch12[ADSIZE];
    unsigned int Adc1Ch13[ADSIZE];
    unsigned int Adc1Ch14[ADSIZE];
    unsigned int Adc1Ch15[ADSIZE];
}BufferB; 
//BufferB __attribute__((space(eds)));;

EXTERN_DMA unsigned char DmaBuffer;

EXTERN_DMA void InitDMA(void);
EXTERN_DMA void InitDma0(void);

#endif	/* XC_HEADER_TEMPLATE_H */

