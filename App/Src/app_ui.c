#include "app_key.h"
#include "app_ui.h"
#include "app_main.h"
#include "app_audio.h"

#include "debug.h"
#include "my_rtc.h"
#include "system.h"
#include "flash.h"

#include "FreeRTOS.h"
#include "task.h"

#include "mini_ui.h"
#include "mp3play.h"

#include "ff.h"
#include "ff_exfuns.h"

#include "mp3play.h"
#include "music_lrc.h"

#include "usb_device.h"

#include "led.h"
#include "key.h"
#include "oled_font.h"
#include "oled.h"
#include "battery.h"

#include "ui_config.h"
#include "ui_hal.h"

static uint8_t is_app_ui_task_start;

void app_ui_task(void *arg)
{
    TickType_t tick = xTaskGetTickCount();
    is_app_ui_task_start = 1;
    while (is_app_ui_task_start)
    {
        uint8_t mini_ui_msg;
        xTaskNotifyWait(0, 0xFFFFFFFF, (uint32_t *)&mini_ui_msg, 0); // 获取按键消息
        mini_ui_main(mini_ui_msg);
        vTaskDelayUntil(&tick, 50);
    }
    vTaskDelete(NULL);
}

/**
 * @brief       启动UI任务
 * @param       无
 * @retval      1:失败 0:成功
 */
uint8_t app_ui_task_start(void)
{
    if (is_app_ui_task_start)
        return 1;

    if (xTaskCreate(app_ui_task, "app_ui_task", 512 + 64, NULL, 1, NULL) != pdPASS)
    {
        return 1;
    }
    return 0;
}

/**
 * @brief       停止UI任务
 * @param       无
 * @retval      1:失败 0:成功
 */
void app_ui_task_stop(void)
{
    is_app_ui_task_start = 0;
}

void app_ui_led1(void *arg)
{
    const uint8_t state = *(uint8_t *)arg;
    if (state == 1)
        led_set_state(0, LED_ON);
    else if (state == 0)
        led_set_state(0, LED_OFF);
}

void app_ui_led2(void *arg)
{
    const uint8_t state = *(uint8_t *)arg;
    if (state == 1)
        led_set_state(1, LED_ON);
    else if (state == 0)
        led_set_state(1, LED_OFF);
}

void app_ui_led3(void *arg)
{
    const uint8_t state = *(uint8_t *)arg;
    if (state == 1)
        led_set_state(2, LED_ON);
    else if (state == 0)
        led_set_state(2, LED_OFF);
}

void ui_rtc_set_year(void *arg)
{
    uint16_t year = *(uint16_t *)arg;
    rtc_time.year = year;
    debug_printf("Set year: %d\r\n", rtc_time.year);
    rtc_set_time(&rtc_time);
}

void ui_rtc_set_month(void *arg)
{
    uint8_t month = *(uint8_t *)arg;
    rtc_time.month = month;
    debug_printf("Set month: %d\r\n", rtc_time.month);
    rtc_set_time(&rtc_time);
}

void ui_rtc_set_day(void *arg)
{
    uint8_t day = *(uint8_t *)arg;
    rtc_time.day = day;
    debug_printf("Set day: %d\r\n", rtc_time.day);
    rtc_set_time(&rtc_time);
}

void ui_rtc_set_week(void *arg)
{
    uint8_t week = *(uint8_t *)arg;
    rtc_time.week = week;
    debug_printf("Set week: %d\r\n", rtc_time.week);
    rtc_set_time(&rtc_time);
}

void ui_rtc_set_hour(void *arg)
{
    uint8_t hour = *(uint8_t *)arg;
    rtc_time.hour = hour;
    debug_printf("Set hour: %d\r\n", rtc_time.hour);
    rtc_set_time(&rtc_time);
}

void ui_rtc_set_min(void *arg)
{
    uint8_t min = *(uint8_t *)arg;
    rtc_time.min = min;
    debug_printf("Set min: %d\r\n", rtc_time.min);
    rtc_set_time(&rtc_time);
}

void ui_rtc_set_sec(void *arg)
{
    uint8_t sec = *(uint8_t *)arg;
    rtc_time.sec = sec;
    debug_printf("Set sec: %d\r\n", rtc_time.sec);
    rtc_set_time(&rtc_time);
}

void ui_oled_set_x(void *arg)
{
    flash_config.oled_x_reverse = *(uint8_t *)arg;
    oled_show_setting(2, flash_config.oled_x_reverse);
}
void ui_oled_set_y(void *arg)
{
    flash_config.oled_y_reverse = *(uint8_t *)arg;
    oled_show_setting(3, flash_config.oled_y_reverse);
}

void ui_oled_set_contrast(void *arg)
{
    flash_config.oled_ratio = *(uint8_t *)arg;
    oled_show_setting(1, flash_config.oled_ratio);
}

void ui_oled_set_resverse(void *arg)
{
    flash_config.oled_invert = *(uint8_t *)arg;
    oled_show_setting(4, flash_config.oled_invert);
}

void ui_power_off(void *arg)
{
    debug_printf("Power off\r\n");
    power_off();
}

void ui_user_clock(void *arg)
{
    void ui_user_clock_loop(uint8_t msg);
    mini_ui_set_user_callback(ui_user_clock_loop);
}

void ui_audio_out_way(void *arg)
{
    flash_config.audio_out_way = *(uint8_t *)arg;
    debug_printf("Audio out way: %d\r\n", flash_config.audio_out_way);

    if (flash_config.audio_out_way == 0)
        amplifier_on();
    else
        amplifier_off();
}


void audio_volume(void *arg)
{
    flash_config.music_volume = *(uint8_t *)arg;
    debug_printf("Audio volume: %d\r\n", flash_config.music_volume);
    mp3_play_set_volume(flash_config.music_volume);
}

void config_save(void *arg)
{
    debug_printf("Save config res: %d\r\n", flash_write(FLASH_BASE_ADDR, (uint32_t *)&flash_config, sizeof(flash_config)));
}

void config_reset(void *arg)
{
    extern void flash_config_init(void);
    flash_config_init();
    debug_printf("Reset config res: %d\r\n", flash_write(FLASH_BASE_ADDR, (uint32_t *)&flash_config, sizeof(flash_config)));
    system_soft_reset();
}

void ui_play_music(void *arg)
{
    uint8_t res = 1;
    strcpy((char *)music_path, (char *)arg);

    debug_printf("Open file: %s\r\n", music_path);
  

    switch (fs_get_file_type(music_path))
    {
    case T_MP3:
        res = app_audio_task_start();
        break;
    default:
        mini_ui_show_popup("Not mp3", 1000, UI_STATE_FILE_BROWSER);
        break;
    }

    if (res == 0)
        debug_printf("audio_play_task_start success!\r\n");
    else
        debug_printf("audio_play_task_start error!\r\n");

    if (res != 0)
        return;

    debug_printf("music path:%s\r\n", music_path);
    xTaskNotify(xTaskGetHandle("app_audio_task"), (uint32_t)music_path, eSetValueWithOverwrite);
    

    void ui_audio_play_loop(uint8_t msg);
    mini_ui_set_user_callback(ui_audio_play_loop);
}

void ui_user_clock_loop(uint8_t msg)
{
    static uint8_t cursor = 2;

    oled_show_image(40 - 8, 10, image_clock_time[10], 20, 40); // 显示冒号
    oled_show_image(84 - 8, 10, image_clock_time[10], 20, 40);

    oled_show_image(0, 12, image_clock_time[rtc_time.hour / 10], 20, 40); // 时
    oled_show_image(20, 12, image_clock_time[rtc_time.hour % 10], 20, 40);
    oled_show_image(44, 12, image_clock_time[rtc_time.min / 10], 20, 40); // 分
    oled_show_image(64, 12, image_clock_time[rtc_time.min % 10], 20, 40);
    oled_show_image(88, 12, image_clock_time[rtc_time.sec / 10], 20, 40); // 秒
    oled_show_image(108, 12, image_clock_time[rtc_time.sec % 10], 20, 40);

    oled_printf(0, 0, OLED_FONT_7X12, "%04d-%02d-%02d", rtc_time.year, rtc_time.month, rtc_time.day); // 日期

    if (battery_check_charge() == 0) // 检测是否正在充电
    {
        uint16_t battery_ratio = (uint32_t)(battery_get_percentage()) * (9) / 100; // 电池百分比
        oled_show_image(128 - 16, 0, image_battery, 16, 8);                        // 电池
        oled_draw_rectangle(128 - 16 + 3, 2, battery_ratio, 4, 1);                 // 电池进度条
    }
    else // 使用USB供电时,充电时
    {
        oled_show_image(128 - 16, 0, image_battery_charge, 16, 8); // 电池 充电
    }

    if (rtc_time.week == 1)
        oled_show_string(64 - 18, 64 - 12, (uint8_t *)"星期一", OLED_FONT_7X12);
    else if (rtc_time.week == 2)
        oled_show_string(64 - 18, 64 - 12, (uint8_t *)"星期二", OLED_FONT_7X12);
    else if (rtc_time.week == 3)
        oled_show_string(64 - 18, 64 - 12, (uint8_t *)"星期三", OLED_FONT_7X12);
    else if (rtc_time.week == 4)
        oled_show_string(64 - 18, 64 - 12, (uint8_t *)"星期四", OLED_FONT_7X12);
    else if (rtc_time.week == 5)
        oled_show_string(64 - 18, 64 - 12, (uint8_t *)"星期五", OLED_FONT_7X12);
    else if (rtc_time.week == 6)
        oled_show_string(64 - 18, 64 - 12, (uint8_t *)"星期六", OLED_FONT_7X12);
    else if (rtc_time.week == 7)
        oled_show_string(64 - 18, 64 - 12, (uint8_t *)"星期日", OLED_FONT_7X12);

    oled_show_string(0, 64 - 12, (uint8_t *)"关机", OLED_FONT_7X12);
    oled_show_string(128 - 12 * 2, 64 - 12, (uint8_t *)"菜单", OLED_FONT_7X12);

    switch (msg)
    {
    case UI_MSG_MIDDLE_CLICK:
        if (cursor == 1)
            power_off();
        if (cursor == 2)
            mini_ui_set_last_state();
        cursor = 2;
        return;
    case UI_MSG_UP_CLICK:
        cursor++;
        if (cursor == 3)
            cursor = 1;
        break;
    case UI_MSG_DOWN_CLICK:
        cursor--;
        if (cursor == 0)
            cursor = 2;
        break;
    }

    if (cursor == 1)
        oled_reverse_area(0, 64 - 12, 12 * 2, 12);
    else if (cursor == 2)
        oled_reverse_area(128 - 12 * 2, 64 - 12, 12 * 2, 12);
}

/**
 * @brief       音乐播放界面
 * @param       msg: 消息
 * @retval      无
 */
void ui_audio_play_loop(uint8_t msg)
{
    static uint8_t is_lrc = 0;
    static uint8_t is_frist_play = 1;

    switch (msg)
    {
    case UI_MSG_UP_CLICK:
    case UI_MSG_UP_HOLD:
        mp3_set_state(5); // 音量加
        break;
    case UI_MSG_DOWN_CLICK:
    case UI_MSG_DOWN_HOLD:
        mp3_set_state(6); // 音量减
        break;
    case UI_MSG_MIDDLE_CLICK:
        mp3_get_info_data(8) ? mp3_set_state(4) : mp3_set_state(3); // 暂停/播放
        break;
    case UI_MSG_MIDDLE_LONG:
        is_frist_play = 1;
        mp3_set_state(2);         // 停止播放
        mini_ui_set_last_state(); // 返回上一个状态
        return;
    case UI_MSG_RIGHT_DOUBLE_CLICK:
        mp3_set_state(2); // 停止播放
        vTaskDelay(100);
        is_frist_play = 1;
        audio_switch(music_path, 1); // 下一曲
        break;
    case UI_MSG_LEFT_DOUBLE_CLICK:
        mp3_set_state(2); // 停止播放
        vTaskDelay(100);
        is_frist_play = 1;
        audio_switch(music_path, 0); // 上一曲
        break;
    case UI_MSG_RIGHT_HOLD:
        mp3_set_state(7); // 快进
        break;
    case UI_MSG_LEFT_HOLD:
        mp3_set_state(8); // 快退
        break;
    default:
        break;
    }

    if (is_frist_play == 1) // 第一次进入这个歌曲
    {
        is_frist_play = 0;
        oled_clear_all();
        oled_show_font_string(0, 0, (const uint8_t *)mp3_get_info_data(2), OLED_FONT_7X12);  // 歌曲家
        oled_show_font_string(0, 12, (const uint8_t *)mp3_get_info_data(1), OLED_FONT_7X12); // 歌曲名
        oled_clear_area(0, 24, 128, 12);                                                     // 清除歌词

        lrc_path_change((const char *)music_path, (char *)lrc_path); // 获取歌词文件路径
        debug_printf("lrc_path:%s\r\n", lrc_path);

        if (lrc_init((const char *)lrc_path) == 0) // 初始化歌词
        {
            is_lrc = 1;
            debug_printf("歌词文件LRC打开成功\r\n");
        }
        else
        {
            is_lrc = 0;
            debug_printf("歌词文件LRC打开失败！\r\n");
            oled_show_font_string(0, 24, (const uint8_t *)"未找到歌词文件", OLED_FONT_7X12); // 歌词
        }
    }

    static uint8_t lrc_updata_cnt = 0;                                     // 歌词更新计数
    if (lrc_updata_cnt++ > 10 && mp3_get_info_data(8) == 1 && is_lrc == 1) // 歌词更新
    {
        lrc_updata_cnt = 0;
        char *lrc = lrc_get_line_ms(mp3_get_info_data(6) * 1000 + 1500); // 获取歌词
        debug_printf("歌词: %s\r\n", lrc);
        oled_clear_area(0, 24, 128, 12);                              // 清除歌词
        oled_show_font_string(0, 24, (uint8_t *)lrc, OLED_FONT_7X12); // 歌词
    }

    oled_clear_area(128 - 20 - 5 * 6 - 12, 0, 50, 8);                                               // 清除时间
    oled_printf(128 - 20 - 5 * 6 - 12, 0, OLED_FONT_7X12, "%02d:%02d", rtc_time.hour, rtc_time.min); // 时间

    oled_show_image(128 - 8, 0, image_menu_back2, 8, 8);

    if (battery_check_charge() == 0) // 检测是否正在充电
    {
        oled_show_image(128 - 16 - 12, 0, image_battery, 16, 8);                   // 电池
        uint16_t battery_ratio = (uint32_t)(battery_get_percentage()) * (9) / 100; // 电池百分比
        oled_draw_rectangle(128 - 16 + 3 - 12, 2, battery_ratio, 4, 1);            // 电池进度条
    }
    else // 使用USB供电时,充电时
    {
        oled_show_image(128 - 16 - 12, 0, image_battery_charge, 16, 8); // 电池 充电
    }

    oled_clear_area(0, 39, 128, 32);       // 清除进度条
    oled_draw_rectangle(0, 38, 128, 4, 0); // 进度条

    uint16_t time_ratio = (uint32_t)mp3_get_info_data(6) * (128) / mp3_get_info_data(3); // 当前播放时间百分比
    oled_draw_rectangle(0, 38, time_ratio, 4, 1);                                        // 进度条

    oled_printf(4, 43, OLED_FONT_7X12, "%02d:%02d", mp3_get_info_data(6) / 60, mp3_get_info_data(6) % 60); // 当前音乐已经播放时间

    oled_printf(128 - 6 * 5 - 4, 43, OLED_FONT_7X12, "%02d:%02d", mp3_get_info_data(3) / 60, mp3_get_info_data(3) % 60); // 音乐总共时间

    oled_show_image(58 - 18 * 3, 52, image_music_collect, 12, 12);                                  // 音乐收藏/未收藏 图标
    oled_show_image(58 - 18 * 2, 52, image_music_order, 12, 12);                                    // 音乐顺序播放 图标
    oled_show_image(58 - 18, 52, image_music_pre, 12, 12);                                          // 音乐上一曲 图标
    oled_show_image(58, 52, mp3_get_info_data(8) ? image_music_resume : image_music_pause, 12, 12); // 音乐播放/暂停 图标
    oled_show_image(58 + 18, 52, image_music_next, 12, 12);                                         // 音乐下一曲 图标
    oled_show_image(58 + 18 * 2, 52, image_music_volume, 12, 12);                                   // 音乐音量 图标
    oled_printf(128 - 7 * 3, 52, OLED_FONT_7X12, "%02d", mp3_get_info_data(7));                     // 音量

    if (mp3_get_info_data(9) == 0) // 本曲播放结束
    {
        vTaskDelay(100); // 延时100ms 等待音乐任务清除缓存
        is_frist_play = 1;
        audio_switch(music_path, 1); // 播放下一曲
    }
}




/* -------------- 阅读 -------------- */
static FIL      g_rd_fil;
static uint32_t g_rd_offset;
static uint8_t  read_path[64];
#define RD_CH_PER_LINE  16
#define TXT_LINES       4
#define TXT_TOP_Y       UI_CHAR_H_7X12
#define TXT_LINE_H      UI_CHAR_H_7X12

static void ui_text_reader_show_page(uint32_t offset);
static void ui_text_reader_scroll(int8_t dir);

// 画到四行
static void ui_text_reader_show_page(uint32_t offset)
{
    char line[64];
    uint8_t y = TXT_TOP_Y;
    uint8_t lines_drawn = 0;

    oled_clear_all();
    
    // 保存当前文件位置
    uint32_t original_pos = f_tell(&g_rd_fil);
    
    f_lseek(&g_rd_fil, offset);

    for (uint8_t i = 0; i < TXT_LINES; i++) {
        if (f_gets(line, RD_CH_PER_LINE + 1, &g_rd_fil) == NULL) {
            break;
        }
        
        line[strcspn(line, "\r\n")] = '\0';
//        oled_show_string(0, y, (uint8_t *)line, OLED_FONT_7X12);
        oled_show_font_string(0, y, (uint8_t *)line, OLED_FONT_7X12);
        y += TXT_LINE_H;
        lines_drawn++;
    }
    
    // 到文件末尾
    if (lines_drawn < TXT_LINES) {
      mini_ui_show_popup("File end", 1000, UI_STATE_FILE_BROWSER);
    }

    f_lseek(&g_rd_fil, original_pos);
}

// 行滚动：dir = -1 上一行，dir = 1 下一行
static void ui_text_reader_scroll(int8_t dir)
{
    static uint8_t first = 1;
    static uint32_t line_off[5] = {0};
    
    // 第一次进入
    if (first) {
        first = 0;
        uint32_t off = g_rd_offset;
        
        // 清空偏移表
        for (uint8_t i = 0; i < 5; i++) {
            line_off[i] = off;
        }
        
        // 读取前4行的实际偏移
//        char tmp[RD_CH_PER_LINE*3+2];
        f_lseek(&g_rd_fil, off);
        for (uint8_t i = 0; i < 4; i++) {
            char tmp[RD_CH_PER_LINE + 2];
            if (f_gets(tmp, sizeof(tmp), &g_rd_fil) == NULL) {
                break;
            }
            
/* 跳过本行剩余换行符：再读一次，直到读到非空行或 EOF */
//char dummy[8];
//do {
//    if (f_gets(dummy, sizeof(dummy), &g_rd_fil) == NULL) break;
//} while (dummy[0] == '\r' || dummy[0] == '\n' || dummy[0] == 0);
            
            line_off[i + 1] = f_tell(&g_rd_fil);  // 下一行起始位置
        }
        
        // 重置文件指针到当前偏移
        f_lseek(&g_rd_fil, g_rd_offset);
    }

    // 上一行
    if (dir == -1) {
        // 检查是否已经在文件开头
        if (line_off[0] == 0) {
            return;
        }
        
        // 计算上一行的起始位置
        uint32_t prev_start = line_off[0];
        uint32_t seek_pos = (prev_start > 200) ? (prev_start - 200) : 0;
        
        f_lseek(&g_rd_fil, seek_pos);
        
        char tmp[RD_CH_PER_LINE + 2];
//        char tmp[RD_CH_PER_LINE*3 + 2];
        uint32_t current_pos = seek_pos;
        uint32_t last_line_start = seek_pos;
        
        // 向前查找直到当前第一行的前一行
        while (current_pos < prev_start) {
            last_line_start = current_pos;
            if (f_gets(tmp, sizeof(tmp), &g_rd_fil) == NULL) {
                break;
            }
            
/* 跳过本行剩余换行符：再读一次，直到读到非空行或 EOF */
//char dummy[8];
//do {
//    if (f_gets(dummy, sizeof(dummy), &g_rd_fil) == NULL) break;
//} while (dummy[0] == '\r' || dummy[0] == '\n' || dummy[0] == 0);
            
            current_pos = f_tell(&g_rd_fil);
            
            if (current_pos >= prev_start) {
                break;
            }
        }
        
        // 更新行偏移表
        for (uint8_t i = 4; i > 0; i--) {
            line_off[i] = line_off[i - 1];
        }
        line_off[0] = last_line_start;
        
        // 更新全局偏移
        g_rd_offset = last_line_start;
    }
    
    // 下一行
    else if (dir == 1) {
        // 检查是否在文件末尾
        if (f_eof(&g_rd_fil)) {
            return;
        }
        
        // 尝试读取下一行
        f_lseek(&g_rd_fil, line_off[4]);
        char tmp[RD_CH_PER_LINE + 2];
//        char tmp[RD_CH_PER_LINE*3 + 2];
        
        if (f_gets(tmp, sizeof(tmp), &g_rd_fil) != NULL) {
            
          
/* 跳过本行剩余换行符：再读一次，直到读到非空行或 EOF */
char dummy[8];
do {
    if (f_gets(dummy, sizeof(dummy), &g_rd_fil) == NULL) break;
} while (dummy[0] == '\r' || dummy[0] == '\n' || dummy[0] == 0);
            
            uint32_t new_line_end = f_tell(&g_rd_fil);
            
            // 更新行偏移表
            for (uint8_t i = 0; i < 4; i++) {
                line_off[i] = line_off[i + 1];
            }
            line_off[4] = new_line_end;
            
            // 更新全局偏移
            g_rd_offset = line_off[0];
        }
    }

    // 重画页面
    ui_text_reader_show_page(g_rd_offset);
    
    // 调试信息
//    debug_printf("Scroll dir:%d, offset:%lu\n", dir, g_rd_offset);
}

// 阅读功能入口
void ui_read_txt(void *arg)
{
    strcpy((char *)read_path, (char *)arg);
    debug_printf("Open txt: %s\r\n", read_path);

    if (fs_get_file_type(read_path) != T_TEXT) {
        mini_ui_show_popup("Not txt", 1000, UI_STATE_FILE_BROWSER);
        return;
    }

    if (f_open(&g_rd_fil, (const TCHAR *)read_path, FA_READ) != FR_OK) {
        mini_ui_show_popup("Open err", 1000, UI_STATE_FILE_BROWSER);
        return;
    }
    // 确认文件大小
    FSIZE_t fsize = f_size(&g_rd_fil);
    debug_printf("TXT size=%lu bytes\n", fsize);
    if (fsize == 0) {
        mini_ui_show_popup("Empty file", 1000, UI_STATE_FILE_BROWSER);
        f_close(&g_rd_fil);
        return;
    }
    
//    g_rd_offset = 0;
    ui_text_reader_show_page(g_rd_offset);
    
    void ui_read_play_loop(uint8_t msg);
    mini_ui_set_user_callback(ui_read_play_loop);
}

// 阅读界面主循环
void ui_read_play_loop(uint8_t msg)
{
    static uint8_t first = 1;
    if (first) {
        first = 0;
        ui_text_reader_show_page(g_rd_offset); // 画第一页
    }

    switch (msg) {
    case UI_MSG_UP_CLICK:
    case UI_MSG_UP_HOLD:
        ui_text_reader_scroll(-1); // 上一行
        break;
    case UI_MSG_DOWN_CLICK:
    case UI_MSG_DOWN_HOLD:
        ui_text_reader_scroll(1);  // 下一行
        break;
    case UI_MSG_MIDDLE_LONG: // 退出
        f_close(&g_rd_fil);
        first = 1;
        mini_ui_set_last_state();
        return;
    default:
        break;
    }

    // 顶部状态栏
    // 显示进度
    oled_clear_area(0, 0, 50, 8);
    FSIZE_t file_size = f_size(&g_rd_fil);
    uint8_t progress = (file_size > 0) ? (g_rd_offset * 100 / file_size) : 0;
    oled_printf(0, 0, OLED_FONT_7X12, "%d%%", progress);
    
    oled_printf(128 - 20 - 5 * 6 - 12, 0, OLED_FONT_7X12,
                "%02d:%02d", rtc_time.hour, rtc_time.min);
    oled_show_image(128 - 8, 0, image_menu_back2, 8, 8);
    if (battery_check_charge() == 0) {
        oled_show_image(128 - 16 - 12, 0, image_battery, 16, 8);
        uint16_t bat = (uint32_t)battery_get_percentage() * 9 / 100;
        oled_draw_rectangle(128 - 16 + 3 - 12, 2, bat, 4, 1);
    } else {
        oled_show_image(128 - 16 - 12, 0, image_battery_charge, 16, 8);
    }

    
    oled_update_all();
}






/* -------------- 背单词 -------------- */
// 单词数据结构
typedef struct {
    char word[16];          // 单词
//    char phonetic[32];      // 音标
    char meaning[64];      // 词义
    char example[128];      // 例句
} VOCAB_ITEM_T;


static VOCAB_ITEM_T g_current_vocab;
static uint32_t g_vocab_offset = 0;     // 当前单词在文件中的位置
static uint8_t g_show_word = 1;      // 是否显示单词
static uint8_t g_show_meaning = 1;      // 是否显示词义
static FIL g_vocab_fil;
static uint32_t g_total_vocab = 0;      // 总单词数
static uint32_t g_current_index = 0;    // 当前单词索引（从1开始）
static uint8_t g_word_is_playing = 0;   // 0=空闲  1=正在发音
static uint8_t word_mp3_path[64];

#define OLED_COL_MAX   18

// 解析一行单词数据
static uint8_t vocab_parse_line(char *line, VOCAB_ITEM_T *item)
{
    char *tokens[3];
    uint8_t token_count = 0;
    
    // 分割字符串
    char *token = strtok(line, "|");
    while (token != NULL && token_count < 4) {
        tokens[token_count++] = token;
        token = strtok(NULL, "|");
    }
    
    if (token_count < 3) {
        return 0; // 格式错误
    }
    
    // 复制到结构体
    strncpy(item->word,    tokens[0], sizeof(item->word)-1);
    strncpy(item->meaning, tokens[1], sizeof(item->meaning)-1);
    strncpy(item->example, tokens[2], sizeof(item->example)-1);
    
    // 调试输出
//    debug_printf("%s,%s,%s\n",item->word, item->phonetic, item->meaning);
    
    return 1;
}

// 读取当前单词
static uint8_t vocab_read_current(void)
{
    char line[256];
    uint32_t current_offset = g_vocab_offset;
    
    f_lseek(&g_vocab_fil, current_offset);
    
    if (f_gets(line, sizeof(line), &g_vocab_fil) == NULL) {
        return 0; // 读取失败或文件结束
    }
    
    // 移除换行符
    line[strcspn(line, "\r\n")] = '\0';
    
    return vocab_parse_line(line, &g_current_vocab);
}

// 统计总单词数并计算当前位置
static void vocab_count_total_and_position(void)
{
    char line[256];
    uint32_t saved_offset = f_tell(&g_vocab_fil);  // 保存当前位置
    uint32_t count = 0;
    //uint32_t current_pos = 0;
    g_current_index = 0;
    
    // 从头开始统计
    f_lseek(&g_vocab_fil, 0);
    
    while (f_gets(line, sizeof(line), &g_vocab_fil) != NULL) {
        count++;
        if (f_tell(&g_vocab_fil) <= saved_offset) {
            g_current_index = count;  // 当前单词位置
        }
    }
    
    g_total_vocab = count;
    
    // 如果当前位置为0，说明是第一个单词
    if (g_vocab_offset == 0 && g_total_vocab > 0) {
        g_current_index = 1;
    }
    
    // 恢复位置
    f_lseek(&g_vocab_fil, saved_offset);
}

// 查找下一个单词的偏移
static uint32_t vocab_find_next_offset(uint32_t start_offset)
{
    char line[256];
    uint32_t current = start_offset;
    
    f_lseek(&g_vocab_fil, current);
    
    // 读取当前行（跳过空行）
    while (f_gets(line, sizeof(line), &g_vocab_fil) != NULL) {
        current = f_tell(&g_vocab_fil);
        if (strlen(line) > 2) { // 非空行
            return current;
        }
    }
    
    return start_offset; // 没找到
}

// 查找上一个单词的偏移
static uint32_t vocab_find_prev_offset(uint32_t start_offset)
{
    char line[256];
    uint32_t prev_offset = 0;
    uint32_t current_offset = 0;
    
    if (start_offset == 0) return 0;
    
    f_lseek(&g_vocab_fil, 0);
    
    // 从文件开头查找，记录每个有效行的位置
    while (f_tell(&g_vocab_fil) < start_offset) {
        prev_offset = current_offset;
        current_offset = f_tell(&g_vocab_fil);
        
        if (f_gets(line, sizeof(line), &g_vocab_fil) == NULL) {
            break;
        }
        
        if (strlen(line) <= 2) { // 空行，继续
            continue;
        }
    }
    
    return prev_offset;
}

// 拆例句
static void split_example(const char *src, char *line1, char *line2)
{
    uint8_t len = strlen(src);
    if (len <= OLED_COL_MAX) // 一行就够
    {
        strcpy(line1, src);
        line2[0] = '\0';
        return;
    }

    // 往前找空格，尽量不断单词
    int8_t split = OLED_COL_MAX;
    while (split > 0 && src[split] != ' ') --split;
    if (split == 0) split = OLED_COL_MAX;   // 没找到空格就硬切

    memcpy(line1, src, split);
    line1[split] = '\0';

    // 跳过空格
    while (src[split] == ' ') ++split;
    strcpy(line2, src + split);
}

// 显示单词页面
static void vocab_show_page(void)
{
    uint8_t y = TXT_TOP_Y;
    char ex_line1[64], ex_line2[64];

    oled_clear_all();

    // 第1行-单词
    if(g_show_word)
    {
        debug_printf("单词: %s\r\n", g_current_vocab.word);
        //    oled_show_font_string(0, y, (uint8_t *)g_current_vocab.word, OLED_FONT_7X12);
        oled_show_string(0, y, (uint8_t *)g_current_vocab.word, OLED_FONT_7X12);
    }
    else
    {
        uint8_t word_len = (uint8_t)strlen(g_current_vocab.word);
        char dash[word_len + 1];
        memset(dash, '-', word_len);
        dash[word_len] = '\0';
        oled_show_string(0, y, (uint8_t *)dash, OLED_FONT_7X12);
    }
    y += TXT_LINE_H;

    // 第2行-词义切换显示
    if(g_show_meaning)
    {
        debug_printf("词义: %s\r\n", g_current_vocab.meaning);
//        oled_show_string(0, y, (uint8_t *)g_current_vocab.meaning, OLED_FONT_7X12);
        oled_show_font_string(0, y, (uint8_t *)g_current_vocab.meaning, OLED_FONT_7X12);
    }
    else
    {
        uint8_t meaning_len = (uint8_t)strlen(g_current_vocab.meaning);
        char dash[meaning_len + 1];
        memset(dash, '-', meaning_len);
        dash[meaning_len] = '\0';
        oled_show_string(0, y, (uint8_t *)dash, OLED_FONT_7X12);
    }
    y += TXT_LINE_H;

    // 第3、4行-例句
    split_example(g_current_vocab.example, ex_line1, ex_line2);
    oled_show_string(0, y, (uint8_t *)ex_line1, OLED_FONT_7X12);
    y += TXT_LINE_H;
    if (ex_line2[0]) // 第二行非空才显示
    {
        oled_show_string(0, y, (uint8_t *)ex_line2, OLED_FONT_7X12);
    }
}

// 单词学习模式入口
void ui_study_vocab(void *arg)
{
    strcpy((char *)read_path, (char *)arg);
    debug_printf("Open vocab: %s\r\n", read_path);

    if (f_open(&g_vocab_fil, (const TCHAR *)read_path, FA_READ) != FR_OK) {
        mini_ui_show_popup("Open err", 1000, UI_STATE_FILE_BROWSER);
        return;
    }
    
    g_vocab_offset = 0;
    g_show_meaning = 1;
    
    // 统计总单词数并计算当前位置
    vocab_count_total_and_position();
    
    // 读取并显示第一个单词
    if (vocab_read_current()) {
        vocab_show_page();
    } else {
        mini_ui_show_popup("Format err", 1000, UI_STATE_FILE_BROWSER);
        f_close(&g_vocab_fil);
        return;
    }
    
    void ui_vocab_play_loop(uint8_t msg);
    mini_ui_set_user_callback(ui_vocab_play_loop);
}

// 单词学习主循环
void ui_vocab_play_loop(uint8_t msg)
{
    static uint8_t first = 1;
    
    if (first) {
        first = 0;
        vocab_show_page();
    }

    switch (msg) {
    case UI_MSG_UP_CLICK:
    case UI_MSG_UP_HOLD: // 上一个单词
        g_vocab_offset = vocab_find_prev_offset(g_vocab_offset);
        if (vocab_read_current()) {
            vocab_count_total_and_position(); // 更新当前位置
            vocab_show_page();
        }
        break;
        
    case UI_MSG_DOWN_CLICK:
    case UI_MSG_DOWN_HOLD: // 下一个单词
        g_vocab_offset = vocab_find_next_offset(g_vocab_offset);
        if (vocab_read_current()) {
            vocab_count_total_and_position(); // 更新当前位置
            vocab_show_page();
        }
        break;
        
    case UI_MSG_MIDDLE_CLICK:
    {
        debug_printf("start word mp3\r\n");
        
        if (g_word_is_playing) // 正在播放         
        {
            debug_printf("word mp3 is running\r\n");
            break;
        }
        g_word_is_playing = 1;

        // 拼路径
        char *p = strrchr((char *)read_path, '/');
        uint16_t dir_len = p ? (p - (char *)read_path + 1) : 0;
        memcpy(word_mp3_path, read_path, dir_len);
        sprintf((char *)word_mp3_path + dir_len, "%s.mp3", g_current_vocab.word);
//        sprintf((char *)word_mp3_path + dir_len, "%s.mp3", g_current_vocab.word);
        debug_printf("word mp3 path:%s\r\n", word_mp3_path);
        
        
        // 检查文件是否存在
        FILINFO fno;
        if (f_stat((const TCHAR *)word_mp3_path, &fno) != FR_OK)
        {
            char no_mp3_text[] = "No mp3";
            oled_clear_area(UI_MARGIN_X - UI_BORDER_W, UI_MARGIN_Y, SCREEN_W - UI_MARGIN_X * 2 + UI_BORDER_W * 2, SLIDER_H);
            uint8_t text_w = strlen(no_mp3_text) * UI_CHAR_W_7X12;
            uint8_t x = (SCREEN_W >= text_w) ? ((SCREEN_W - text_w) / 2) : 8;
            uint8_t y = UI_MARGIN_Y + ((SLIDER_H - UI_CHAR_H_7X12) / 2);
            oled_show_string(x, y, (uint8_t *)no_mp3_text, OLED_FONT_7X12);
            oled_draw_rectangle(UI_MARGIN_X - UI_BORDER_W, UI_MARGIN_Y, SCREEN_W - UI_MARGIN_X * 2 + UI_BORDER_W * 2, SLIDER_H, 0);
            oled_update_all();
            g_word_is_playing = 0;
            vTaskDelay(1000);
            vocab_show_page();
            break;
        }
        debug_printf("word mp3 path exist\r\n");

//        if (app_audio_task_start() != 0)
//        {
//            debug_printf("audio_play_task_start error!\r\n");
//            break;
//        }

//        xTaskNotify(xTaskGetHandle("app_audio_task"), (uint32_t)word_mp3_path, eSetValueWithOverwrite);
        
        uint8_t res;
        res = mp3_play_song(word_mp3_path);
        if (res & 0X80)
        {
            debug_printf("audio error:%d\r\n", res);
        }
        
        debug_printf("end word mp3\r\n");
        g_word_is_playing = 0;
        vocab_show_page();
        break;
    }
        
        
    case UI_MSG_LEFT_CLICK: // 切换词义显示
        g_show_meaning = !g_show_meaning;
        vocab_show_page();
        break;
    
    case UI_MSG_RIGHT_CLICK: // 切换单词显示
        g_show_word = !g_show_word;
        vocab_show_page();
        break;
        
    case UI_MSG_MIDDLE_LONG: // 退出
        f_close(&g_vocab_fil);
        g_total_vocab = 0;
        g_current_index = 0;
        first = 1;
        mini_ui_set_last_state();
        return;
        
    default:
        break;
    }

    // 顶部状态栏
    oled_clear_area(0, 0, 128, 12);
    
    
    // 显示进度
    char progress_str[12];
    if (g_total_vocab > 0) {
        sprintf(progress_str, "%d/%d", g_current_index, g_total_vocab);
    } else {
        strcpy(progress_str, "0/0");
    }
    oled_show_string(0, 0, (uint8_t *)progress_str, OLED_FONT_7X12);
    
    oled_show_image(40, 0, image_music_collect, 12, 12); // 收藏
    // 显示状态
    if (g_show_word == 0 && g_show_meaning == 0) {
      oled_show_string(60, 0, (uint8_t *)"W0M0", OLED_FONT_7X12);
    } else if(g_show_word == 0 && g_show_meaning == 1) {
        oled_show_string(60, 0, (uint8_t *)"W0M1", OLED_FONT_7X12);
    } else if(g_show_word == 1 && g_show_meaning == 0) {
        oled_show_string(60, 0, (uint8_t *)"W1M0", OLED_FONT_7X12);
    } else {
        oled_show_string(60, 0, (uint8_t *)"W1M1", OLED_FONT_7X12);
    }
    
    // 时间显示
    oled_printf(128 - 40, 0, OLED_FONT_7X12, "%02d:%02d", rtc_time.hour, rtc_time.min);

    oled_update_all();
}
