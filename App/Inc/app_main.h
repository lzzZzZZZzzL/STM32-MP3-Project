#ifndef __APP_MAIN_H__
#define __APP_MAIN_H__

#include "stdint.h"

typedef struct
{
    uint8_t is_frist;
    uint8_t oled_ratio;           /* OLED屏幕对比度 */
    uint8_t oled_x_reverse;       /* OLED屏幕X轴翻转 */
    uint8_t oled_y_reverse;       /* OLED屏幕Y轴翻转 */
    uint8_t oled_invert;          /* OLED屏幕反色 */
    uint8_t music_volume;         /* 音量 */
    uint8_t audio_out_way;        /* 音频输出方式 */
    uint16_t long_press_time;     /* 长按时间 */
    uint16_t hold_press_time;     /* 持续按住时间 */
    uint16_t multi_click_timeout; /* 多次点击时间间隔 */
    uint16_t n; 
} Flash_Config_t;

extern Flash_Config_t flash_config;

#define power_on() HAL_GPIO_WritePin(POWER_GPIO_Port, POWER_Pin, GPIO_PIN_SET)
#define power_off() HAL_GPIO_WritePin(POWER_GPIO_Port, POWER_Pin, GPIO_PIN_RESET)
#define amplifier_init() HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_SET)
#define amplifier_on() HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_RESET)
#define amplifier_off() HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_SET)

/**
 * @breif   主函数
 * @param   无
 * @retval  无
 */
void app_main(void);

#endif
