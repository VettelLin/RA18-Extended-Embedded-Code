  
#ifndef __USER_H
#define	__USER_H

#include <xc.h>                 // include processor files - each processor file is guarded.  
#include <stdlib.h>
#include <math.h> 
#include <string.h>
#include "Interrupt.h"
#include "PIN.h"
#include "AD7606.h"
#include "Motor.h"
#include "DA7512.h"
#include "AD.h"
#include "EEPROM.h"
#include "PWM.h"
#include "OC.h"
#include "Timer.h"
#include "Uart.h"
#include "DMA.h"
#include "DS1802.h"
#include "Delay.h"

void InitOsc(void);
void System_Init(void);
#endif	/* XC_HEADER_TEMPLATE_H */

