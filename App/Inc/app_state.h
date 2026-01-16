#ifndef __APP_STATE_H_
#define __APP_STATE_H_

#include "main.h"
#include "stdint.h"

extern ADC_HandleTypeDef hadc1;
extern IWDG_HandleTypeDef hiwdg;

#define ADC_NUM 1 /* ADC数量 */

#define iwdg_feed() HAL_IWDG_Refresh(&hiwdg)

/**
 * @brief       ADC初始化
 * @param       无
 * @retval      无
 */
void adc_init(void);

/**
 * @brief       获取ADC值
 * @param       index:ADC引脚索引
 * @retval      adc值
 */
uint16_t adc_get_value(uint8_t index);

/**
 * @brief       启动状态监测任务
 * @param       无
 * @retval      1:失败 0:成功
 */
uint8_t app_state_task_start(void);

/**
 * @brief       停止状态监测任务
 * @param       无
 * @retval      1:失败 0:成功
 */
void app_state_task_stop(void);

#endif
