#include "system.h"

/**
 * @brief       系统复位源检测函数
 * @param       无
 * @retval      无
 */
void system_check_rst(void)
{
    system_log("复位源:\r\n");

    if (SYS_RST_LPWRRST)
        system_log("低功耗管理复位\r\n");
    if (SYS_RST_WWDGRST)
        system_log("窗口看门狗复位\r\n");
    if (SYS_RST_IWDGRST)
        system_log("独立看门狗复位\r\n");
    if (SYS_RST_SFTRST)
        system_log("软件复位\r\n");
    if (SYS_RST_PORRST)
        system_log("上电/掉电复位\r\n");
    if (SYS_RST_PINRST)
        system_log("NRST 引脚复位\r\n");

    SYS_RST_CLEAR_FLAGS(); /* 清标志 */
}

/**
 * @brief       系统延时函数
 * @param       ms: 延时时间，单位为毫秒
 * @retval      无
 */
void system_delay_ms(uint32_t ms)
{
    DELAY_MS(ms);
}

/**
 * @brief       系统微秒延时函数
 * @param       us: 延时时间，单位为微秒
 * @retval      无
 */
void system_delay_us(uint32_t us)
{
    DELAY_US(us);
}

/**
 * @brief       系统软件复位函数
 * @param       无
 * @retval      无
 */
void system_soft_reset(void)
{
    SOFT_RESET();
}

/**
 * @brief       获取系统时钟滴答
 * @param       无
 * @retval      系统时钟滴答，单位为毫秒
 */
uint32_t system_get_tick(void)
{
    return GET_TICK();
}

/**
 * @brief       获取系统时钟频率
 * @param       无
 * @retval      系统时钟频率，单位为赫兹
 */
uint32_t system_get_freq(void)
{
    return GET_FREQ();
}

/**
 * @brief       设置系统时钟频率
 * @param       freq: 系统时钟频率，单位为赫兹
 * @retval      无
 */
void system_set_freq(uint32_t freq)
{
    SET_FREQ(freq);
}
