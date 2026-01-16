#ifndef __TIMER_H_
#define __TIMER_H_

#include "stdint.h"

typedef struct
{
    void (*cb)(void);
    uint16_t period_ticks;
} timer_slot_t;

/**
 * @brief       定时中断回调函数注册
 * @param       cb: 定时器中断回调函数
 * @param       period_ms: 执行时间间隔 单位ms
 * @retval      无
 */
void timer_register(void (*cb)(void), uint16_t period_ms);

/**
 * @brief       定时中断回调函数注销
 * @param       cb: 定时器中断回调函数
 * @retval      无
 */
void timer_unregister(void (*cb)(void));

/**
 * @brief       定时中断回调函数执行
 * @param       无
 * @retval      无
 */
void timer_tick(void);

/* -------------- 用户配置 -------------- */

#include "tim.h"                /* 用户头文件 */
#include "debug.h" /* 用户头文件 */

#define TIMER_MAX_SLOT 5                          /* 定时器函数数量 */
#define TIMER_TICK_MS 10                          /* 定时器扫描间隔 单位：ms*/
static inline void TIMER_LOG_ERR(char *str) /* 错误日志打印接口 */
{
    DEBUG_ERROR(str);
}
static inline void TIMER_START(void) /* 定时器启动接口 */
{
    HAL_TIM_Base_Start_IT(&htim7); // 启动定时器
}

#endif
