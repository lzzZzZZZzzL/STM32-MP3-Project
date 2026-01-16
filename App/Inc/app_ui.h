#ifndef __APP_UI_H_
#define __APP_UI_H_

#include "stdint.h"

/**
 * @brief       启动UI任务
 * @param       无
 * @retval      1:失败 0:成功
 */
uint8_t app_ui_task_start(void);

/**
 * @brief       停止UI任务
 * @param       无
 * @retval      1:失败 0:成功
 */
void app_ui_task_stop(void);

void ui_clock_show(void *arg);

#endif
