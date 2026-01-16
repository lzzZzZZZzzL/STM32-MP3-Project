#ifndef __APP_KEY_H__
#define __APP_KEY_H__

#include "stdint.h"

/**
 * @brief       启动按键处理任务
 * @param       无
 * @retval      1:失败 0:成功
 */
uint8_t app_key_task_start(void);

/**
 * @brief       停止按键处理任务
 * @param       无
 * @retval      无
 */
void app_key_task_stop(void);

#endif
