#include "main.h"

#include "app_main.h"
#include "app_key.h"
#include "app_ui.h"
#include "app_state.h"

#include "led.h"
#include "key.h"
#include "oled.h"
#include "sdcard.h"

#include "system.h"
#include "debug.h"
#include "timer.h"
#include "flash.h"

#include "mini_ui.h"

#include "mp3play.h"

#include "ff.h"
#include "ff_exfuns.h"

#include "FreeRTOS.h"
#include "task.h"

#include "usb_device.h"

Flash_Config_t flash_config;

void flash_config_init(void)
{
	flash_config.is_frist = 0x55;
	flash_config.oled_ratio = 0;
	flash_config.oled_x_reverse = 0;
	flash_config.oled_y_reverse = 0;
	flash_config.oled_invert = 0;
	flash_config.music_volume = 15;
	flash_config.audio_out_way = 1;
	flash_config.long_press_time = 500;
	flash_config.hold_press_time = 750;
	flash_config.multi_click_timeout = 250;
}

void flash_config_set(void)
{
//	debug_printf("is_frist:%d\r\n", flash_config.is_frist);
//	debug_printf("oled_ratio:%d\r\n", flash_config.oled_ratio);
//	debug_printf("oled_x_reverse:%d\r\n", flash_config.oled_x_reverse);
//	debug_printf("oled_y_reverse:%d\r\n", flash_config.oled_y_reverse);
//	debug_printf("oled_invert:%d\r\n", flash_config.oled_invert);
//	debug_printf("music_volume:%d\r\n", flash_config.music_volume);
//	debug_printf("audio_out_way:%d\r\n", flash_config.audio_out_way);
//  debug_printf("flash_config_set\r\n");

	oled_show_setting(1, flash_config.oled_ratio);
	oled_show_setting(2, flash_config.oled_x_reverse);
	oled_show_setting(3, flash_config.oled_y_reverse);
	oled_show_setting(4, flash_config.oled_invert);
	mp3_play_set_volume(flash_config.music_volume);
	key_period_setting(flash_config.long_press_time, flash_config.hold_press_time, flash_config.multi_click_timeout);
	if (flash_config.audio_out_way == 0)
		amplifier_on();
	else
		amplifier_off();
}

/**
 * @breif   系统初始化
 * @param   无
 * @retval  无
 */
static void system_init(void)
{
	debug_init();
	system_check_rst();
}

/**
 * @breif   板级初始化
 * @param   无
 * @retval  无
 */
static void board_init(void)
{
	power_on();
	usbd_port_config(0);
	led_init();
	key_init();
	sd_init();
	oled_init();

	flash_read(FLASH_BASE_ADDR, (uint32_t *)&flash_config, sizeof(flash_config));
	if (flash_config.is_frist != 0x55)
	{
		flash_config_init();
//		debug_printf("flash_write res %d!\r\n", flash_write(FLASH_BASE_ADDR, (uint32_t *)&flash_config, sizeof(flash_config)));
	}

	flash_config_set();
	

}

/**
 * @breif   应用初始化
 * @param   无
 * @retval  无
 */
static void app_init(void)
{
	if (fs_init() == 0)
  {
		debug_printf("fs_init success!\r\n");
  }
	
	FIL f;
	if(f_open(&f, "0:/SYSTEM/FONT/GBK12.FON", FA_READ) != FR_OK)  /* 如果没有字库文件 */
	{
		while(1)
		{		
			oled_clear_all();  
			oled_update_all();
			oled_show_string(0, 24, (uint8_t *)"Check SD GBK_Font", OLED_FONT_7X12);
			oled_update_all();
			iwdg_feed();
			HAL_Delay(500);
		}
	}

	timer_register(key_tick, KEY_SCAN_PERIOD); // 注册按键扫描定时器
	
	mini_ui_init();
	extern void ui_user_clock(void *arg);
	ui_user_clock(NULL);

	if (app_state_task_start() == 0)
		debug_printf("app_state_task_start success!\r\n");
	else
		debug_printf("app_state_task_start error!\r\n");

	if (app_key_task_start() == 0)
		debug_printf("app_key_task_start success!\r\n");
	else
		debug_printf("app_key_task_start error!\r\n");

	if (app_ui_task_start() == 0)
		debug_printf("app_ui_task_start success!\r\n");
	else
		debug_printf("app_ui_task_start error!\r\n");
}

/**
 * @breif   应用任务初始化
 * @param   无
 * @retval  无
 */
static void app_task_init(void *arg)
{
	system_init();
	board_init();
	app_init();
	vTaskDelete(NULL);
}

/**
 * @breif   主函数
 * @param   无
 * @retval  无
 */
void app_main(void)
{
	if (xTaskCreate(app_task_init, "app_task_init", 1024, NULL, 1, NULL) != pdPASS)
	{
		debug_printf("app_task_init create error!\r\n");
		while (1)
			;
	}
	vTaskStartScheduler();
}
