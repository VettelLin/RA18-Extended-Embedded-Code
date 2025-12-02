#ifndef __DA7512_H
#define	__DA7512_H

#ifdef  __DA7512_DEF
#define EXTERN_DA7512
#else
#define EXTERN_DA7512 extern
#endif

#define  DACSYNC1   LATJbits.LATJ4
#define  DACCLK     LATJbits.LATJ5
#define  DACDI      LATJbits.LATJ6

EXTERN_DA7512 void SET_DA (unsigned int temp,unsigned char num);
EXTERN_DA7512 void InitDA(void);
#endif	/* XC_HEADER_TEMPLATE_H */

