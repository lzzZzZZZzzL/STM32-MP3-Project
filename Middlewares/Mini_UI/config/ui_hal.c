#include "ui_config.h"
#include "ui_hal.h"

#include "main.h"
#include "oled.h"

/* ---------------- Mini_UI API ---------------- */

inline uint32_t ui_get_tick(void) /* 获取系统时间戳，单位ms */
{
  return HAL_GetTick();
}

inline void ui_clear(void) /* 清空屏幕 */
{
    oled_clear_all();
}

inline void ui_clear_area(uint8_t x, uint8_t y, uint8_t w, uint8_t h) /* 清除指定区域 */
{
    oled_clear_area(x, y, w, h);
}

inline void ui_draw_rect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, uint8_t is_full) /* 画矩形 */
{
    oled_draw_rectangle(x, y, w, h, is_full);
}

inline void ui_update(void) /* 刷新显示 */
{
    oled_update_all();
}

inline void ui_show_string(uint8_t x, uint8_t y, const char *str) /* 显示字符串 */
{
    oled_show_string(x, y, (uint8_t *)str, OLED_FONT_7X12);
}

inline void ui_show_font_string(uint8_t x, uint8_t y, const char *str) /* 显示字库字符串 */
{
    oled_show_font_string(x, y, (const uint8_t *)str, OLED_FONT_7X12);
}

/* ---------------- 文件浏览器 API ---------------- */
#if UI_FILE_BROWSER_EN == 1

#include "ff_exfuns.h"

inline void ui_get_file_name(const char *path, uint16_t index, char *buf) /* 获取指定目录下的文件名，index从1开始 */
{
    fs_get_file_name((uint8_t *)path, index, (char *)buf);
}

inline uint8_t ui_get_file_num(const char *path) /* 获取指定目录下的文件数量 */
{
    return fs_get_file_num((uint8_t *)path);
}

inline uint8_t ui_file_is_folder(const char *path) /* 判断指定路径是否为目录 */
{
    return fs_is_folder((uint8_t *)path);
}

inline void ui_enter_folder(char *path, uint16_t index) /* 进入指定目录 */
{
    fs_enter_folder((uint8_t *)path, index);
}

inline void ui_back_folder(char *path) /* 返回上一级目录 */
{
    fs_back_folder((uint8_t *)path);
}

#endif
