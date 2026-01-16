#ifndef __DEBUG_H__
#define __DEBUG_H__

/* =========================== 用户配置 =========================== */

#include "usart.h" /* 用户头文件*/

#define DEBUG_SEND_BUF_SIZE 64                          /* 最大发送字节 消耗ram*/
#define DEBUG_INIT_DATA "Encoding format: GBK or GB2312" /* 初始化DEBUG发送字符串内容 */

static inline void DEBUG_ENTER_CRITICAL(void) /* 进入临界区 */
{
}

static inline void DEBUG_EXIT_CRITICAL(void) /* 退出临界区 */
{
}

static inline void DEBUG_INIT_FUN(void) /*DEBUG初始化接口*/
{
}

static inline uint32_t DEBUG_GET_TICK_MS(void) /* tick接口 */
{
    return HAL_GetTick();
}

static inline uint8_t DEBUG_SEND_DATA(uint8_t *dat, uint16_t len) /* DEBUG发送接口*/
{
    return HAL_UART_Transmit(&huart2, (uint8_t *)dat, len, 0xFFFF);
}

/* =========================== 外部声明 =========================== */

#include "stdint.h"

/**
 * @brief   debug初始化
 * @param   无
 * @retval  无
 */
void debug_init(void);

/**
 * @brief   打印信息不带时间
 * @param   format: 格式化字符串
 * @param   ...: 可变参数
 * @retval  无
 */
void my_printf(char *format, ...);

/**
 * @brief   打印信息
 * @param   format: 格式化字符串
 * @param   ...: 可变参数
 * @retval  无
 */
void debug_printf(char *format, ...);

/**
 * @brief   打印信息
 * @param   TYPE: 消息类型
 * @param   TAG: 标签
 * @param   format: 格式化字符串
 * @param   ...: 可变参数
 * @retval  无
 */
void debug_message(const char *TYPE, const char *TAG, char *format, ...);

#define DEBUG_INFO(fmt, ...) debug_message("INFO", __func__, fmt, ##__VA_ARGS__)
#define DEBUG_WARN(fmt, ...) debug_message("WARN", __func__, fmt, ##__VA_ARGS__)
#define DEBUG_ERROR(fmt, ...) debug_message("ERROR", __func__, fmt, ##__VA_ARGS__)

#endif
