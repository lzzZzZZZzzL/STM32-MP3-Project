#ifndef __APP_AUDIO_H_
#define __APP_AUDIO_H_

#include "stdint.h"

extern uint8_t music_path[64];

extern uint8_t lrc_path[64];

/**
 * @brief       启动音乐播放任务
 * @param       无
 * @retval      1:失败 0:成功
 */
uint8_t app_audio_task_start(void);

/**
 * @brief       停止音乐播放任务
 * @param       无
 * @retval      1:失败 0:成功
 */
void app_audio_task_stop(void);

/**
 * @brief       切换歌曲
 * @param       path: 文件路径
 * @param       state: 0:上一曲 1:下一曲
 * @retval      无
 */
void audio_switch(uint8_t *path, uint8_t state);

#endif
