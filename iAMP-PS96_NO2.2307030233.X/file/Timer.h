#ifndef __TIMER_H
#define	__TIMER_H

#ifdef  __TIMER_DEF
#define EXTERN_TIMER
#else
#define EXTERN_TIMER extern
#endif

/* 你工程里已有的定时器初始化（若实现不在本文件，保持声明即可） */
EXTERN_TIMER void Init_T3(void);
EXTERN_TIMER void Init_T4(void);
EXTERN_TIMER void Init_T6(void);

/* ★ 新增：主循环轮询用的标志（T4 ISR 每 ~1s 置位一次） */
EXTERN_TIMER volatile unsigned char g_flag_update_ambient;

#endif	/* __TIMER_H */
