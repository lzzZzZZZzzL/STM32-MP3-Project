#include "timer.h"

static timer_slot_t slot[TIMER_MAX_SLOT]; /* 定时器槽 */
static uint8_t slot_used = 0;             /* 已使用的定时器槽数量 */

/**
 * @brief       定时中断回调函数注册
 * @param       cb: 定时器中断回调函数
 * @param       period_ms: 执行时间间隔 单位ms
 * @retval      无
 */
void timer_register(void (*cb)(void), uint16_t period_ms)
{
    if (cb == NULL) /* cb不能为空 */
    {
        TIMER_LOG_ERR("cb is NULL\r\n");
        return;
    }

    if (slot_used >= TIMER_MAX_SLOT) /* 定时器槽满 */
    {
        TIMER_LOG_ERR("slot full\r\n");
        return;
    }

    if (period_ms < TIMER_TICK_MS) /* 时间间隔不能小于定时器周期 */
    {
        TIMER_LOG_ERR("period_ms < TIMER_TICK_MS\r\n");
        return;
    }

    for (uint8_t i = 0; i < slot_used; ++i) /* 不能重复注册 */
        if (slot[i].cb == cb)
            return;

    slot[slot_used].cb = cb;
    slot[slot_used].period_ticks = period_ms / TIMER_TICK_MS;
    ++slot_used;

    if (slot_used == 1) /* 第一个注册的定时器，启动定时器 */
        TIMER_START();
}

/**
 * @brief       定时中断回调函数注销
 * @param       cb: 定时器中断回调函数
 * @retval      无
 */
void timer_unregister(void (*cb)(void))
{
    if (cb == NULL)
        return;
    for (uint8_t i = 0; i < slot_used; ++i)
    {
        if (slot[i].cb == cb)
        {
            slot[i] = slot[--slot_used]; // 末尾回填，O(1)
            break;
        }
    }
}

/**
 * @brief       定时中断回调函数执行
 * @param       无
 * @retval      无
 */
void timer_tick(void)
{
    static uint16_t tick = 0;
    ++tick;
    for (uint8_t i = 0; i < slot_used; ++i)
        if ((tick % slot[i].period_ticks) == 0)
            slot[i].cb();
}
