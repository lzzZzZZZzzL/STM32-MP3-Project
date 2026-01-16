#include "debug.h"

#include "stdint.h"
#include "string.h"
#include "stdarg.h"
#include "stdio.h"

static char debug_send_buf[DEBUG_SEND_BUF_SIZE];
static char debug_time_str[32];

/**
 * @brief   重定向printf函数
 */
int fputc(int ch, FILE *f)
{
    DEBUG_SEND_DATA((uint8_t *)&ch, 1);
    return ch;
}

/**
 * @brief   debug初始化
 * @param   无
 * @retval  无
 */
void debug_init(void)
{
    memset(debug_send_buf, 0, sizeof(debug_send_buf));
    DEBUG_INIT_FUN();
    debug_printf("\r\n\r\n");
    debug_printf("__DATE__:%s\r\n", __DATE__);
    debug_printf("__TIME__:%s\r\n", __TIME__);
    DEBUG_INFO("%s\r\n", DEBUG_INIT_DATA);
}

/**
 * @brief   获取当前时间
 * @param   无
 * @retval  无
 */
static char *debug_get_time(void)
{
    uint32_t debug_time = DEBUG_GET_TICK_MS();
    uint16_t msec = debug_time % 1000;
    debug_time /= 1000;
    uint8_t sec = debug_time % 60;
    debug_time /= 60;
    uint8_t min = debug_time % 60;
    debug_time /= 60;
    uint8_t hour = debug_time;

    snprintf(debug_time_str, sizeof(debug_time_str), "%02d:%02d:%02d.%03d", hour, min, sec, msec);
    return debug_time_str;
}

/**
 * @brief   打印信息不带时间
 * @param   format: 格式化字符串
 * @param   ...: 可变参数
 * @retval  无
 */
void my_printf(char *format, ...)
{
    DEBUG_ENTER_CRITICAL();
    memset(debug_send_buf, 0, sizeof(debug_send_buf));
    va_list arg;
    va_start(arg, format);
    vsnprintf(debug_send_buf + strlen(debug_send_buf), sizeof(debug_send_buf) - strlen(debug_send_buf), format, arg);
    va_end(arg);
    DEBUG_SEND_DATA((uint8_t *)debug_send_buf, strlen(debug_send_buf));
    DEBUG_EXIT_CRITICAL();
}

/**
 * @brief   打印信息
 * @param   format: 格式化字符串
 * @param   ...: 可变参数
 * @retval  无
 */
void debug_printf(char *format, ...)
{
    DEBUG_ENTER_CRITICAL();
    memset(debug_send_buf, 0, sizeof(debug_send_buf));
    va_list arg;
    va_start(arg, format);
    snprintf(debug_send_buf, sizeof(debug_send_buf), "[%s] ", debug_get_time());
    vsnprintf(debug_send_buf + strlen(debug_send_buf), sizeof(debug_send_buf) - strlen(debug_send_buf), format, arg);
    va_end(arg);
    DEBUG_SEND_DATA((uint8_t *)debug_send_buf, strlen(debug_send_buf));
    DEBUG_EXIT_CRITICAL();
}

/**
 * @brief   打印信息
 * @param   TYPE: 消息类型
 * @param   TAG: 标签
 * @param   format: 格式化字符串
 * @param   ...: 可变参数
 * @retval  无
 */
void debug_message(const char *TYPE, const char *TAG, char *format, ...)
{
    DEBUG_ENTER_CRITICAL();
    memset(debug_send_buf, 0, sizeof(debug_send_buf));
    va_list arg;
    va_start(arg, format);
    snprintf(debug_send_buf, sizeof(debug_send_buf), "[%s][%s][%s] ", debug_get_time(), TYPE, TAG);
    vsnprintf(debug_send_buf + strlen(debug_send_buf), sizeof(debug_send_buf) - strlen(debug_send_buf), format, arg);
    debug_send_buf[sizeof(debug_send_buf) - 1] = '\0';
    va_end(arg);
    DEBUG_SEND_DATA((uint8_t *)debug_send_buf, strlen(debug_send_buf));
    DEBUG_EXIT_CRITICAL();
}
