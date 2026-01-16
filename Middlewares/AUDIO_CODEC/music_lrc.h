#ifndef __MUSIC_LRC_H
#define __MUSIC_LRC_H

#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"

#define lrc_malloc(size) pvPortMalloc(size)
#define lrc_free(ptr) vPortFree(ptr)

uint8_t lrc_init(const char *lrc_path);
void lrc_deinit(void);
char *lrc_get_line_ms(uint32_t time_ms); // 传入毫秒
void lrc_path_change(const char *src, char *dst);

#endif
