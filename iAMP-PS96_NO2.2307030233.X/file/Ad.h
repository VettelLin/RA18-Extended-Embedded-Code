#ifndef __AD_H
#define	__AD_H

#ifdef  __AD_DEF
#define EXTERN_AD
#else
#define EXTERN_AD extern
#endif

void InitADC(void);
unsigned int AD_Get(unsigned int num);

#endif	/* XC_HEADER_TEMPLATE_H */

