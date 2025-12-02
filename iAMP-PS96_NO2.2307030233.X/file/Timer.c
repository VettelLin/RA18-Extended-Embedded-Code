#define __TIMER_DEF
#include "ABIS_User.h"
#include "Timer.h"
#include <xc.h>

/*
 * 本文件仅做两件事：
 * 1) 定义 “环境温度更新” 标志变量（其声明在 Timer.h）
 * 2) 不定义任何中断服务程序（_T4Interrupt 仍在 Interrupt.c）
 * 3) 不实现 Init_T3/Init_T4/Init_T6（保持你项目里原有实现位置）
 */

// ★ 供主循环轮询使用：由 _T4Interrupt 每 ~1s 置 1，主循环读后清零
volatile unsigned char g_flag_update_ambient = 0;

/* 如果你的工程把 Init_T3/Init_T4/Init_T6 的实现也放在本文件，
 * 请将原实现保留到这里；若实现不在此文件，则保持现在这样即可。 */
