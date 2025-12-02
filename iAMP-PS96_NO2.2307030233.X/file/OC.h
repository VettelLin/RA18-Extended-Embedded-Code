#ifndef  __OC_H
#define  __OC_H

#ifdef  __OC_DEF
#define EXTERN_OC
#else
#define EXTERN_OC extern
#endif


EXTERN_OC void Init_OC();
EXTERN_OC void FANOC_Set(unsigned char data1,unsigned int data2);
EXTERN_OC void CAPOC_Set(unsigned char data1,unsigned int data2);
#endif	/* XC_HEADER_TEMPLATE_H */

