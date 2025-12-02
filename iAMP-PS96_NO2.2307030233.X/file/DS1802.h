#ifndef _DS1802_
#define _DS1802_

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>

/* === 替换成你的真实引脚，当前示例：RA3 === */
#define DQ_TRIS   TRISAbits.TRISA3
#define DQ_LAT    LATAbits.LATA3
#define DQ_PORT   PORTAbits.RA3

/* 不同芯片命名不一致，这里做兼容：有就用，没有就忽略 */
#if defined(ANSELAbits)
  #define DQ_ANSEL   ANSELAbits.ANSA3
#endif

#if defined(ODCAbits)
  #define DQ_ODC     ODCAbits.ODCA3
#endif

/* 开漏风格：释放=输入；拉低=输出低 */
#define DQ_RELEASE()   do{ DQ_TRIS = 1; }while(0)
#define DQ_PULLLOW()   do{ DQ_LAT  = 0; DQ_TRIS = 0; }while(0)
#define DQ_READ()      (DQ_PORT)

/* 对外接口 */
void Ds18Init(void);
float DS18GetTemp(void);
/* 环境温度缓存（单位 0.01℃）+ 每秒更新一次的函数 */
extern volatile uint16_t g_ambient_x100;
void Ambient_UpdateOnce(void);

#endif
