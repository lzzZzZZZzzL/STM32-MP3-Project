#include "app_state.h"

#include "debug.h"
#include "my_rtc.h"
#include "system.h"

#include "FreeRTOS.h"
#include "task.h"

#include "led.h"
#include "battery.h"

#include "usb_device.h"

static uint16_t adc_value[ADC_NUM];

static uint8_t is_app_state_task_start = 0;

static char task_log_buf[256]; //256



void adc_init(void)
{
  HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_value, ADC_NUM);
  while (HAL_ADC_GetState(&hadc1) == HAL_ADC_STATE_BUSY);
}

/**
 * @brief       获取ADC值
 * @param       index:ADC引脚索引
 * @retval      adc值
 */
uint16_t adc_get_value(uint8_t index)
{
  HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_value, ADC_NUM);
  while (HAL_ADC_GetState(&hadc1) == HAL_ADC_STATE_BUSY);
  return adc_value[index];
}


/**
 * @brief       状态监测任务
 * @param       arg: 传入的参数
 * @retval      无
 */
static void app_state_task(void *arg)
{
    TickType_t tick = xTaskGetTickCount();
    uint8_t task_tick = 0;
    uint8_t usb_sta;
    uint8_t device_sta;
    uint8_t usb_cnt = 0;
    is_app_state_task_start = 1;
    while (is_app_state_task_start)
    {
        vTaskDelayUntil(&tick, 100);

        if (task_tick % 2 == 0)
        {
            led_toggle(0);
        }

        if (task_tick % 2 == 0)
        {
            if (usb_sta != usb_get_state(1)) /* USB状态改变 */
            {
                if (usb_get_state(1) & 0x01)
                {
                    debug_printf("USB Writing...\r\n");
                }
                if (usb_get_state(1) & 0x02)
                {
                    debug_printf("USB Reading...\r\n");
                }

                usb_sta = usb_get_state(1);
            }

            if (device_sta != usb_get_state(0)) /* USB设备状态改变 */
            {
                if (usb_get_state(0) == 1)
                {
                    debug_printf("USB Connected\r\n");
                }
                else
                {
                    debug_printf("USB Disconnected\r\n");
                }

                device_sta = usb_get_state(0);
            }

            if (usb_cnt++ == 10)
            {
                usb_cnt = 0;
                usb_set_state(1, 0);
            }
        }

        if (task_tick % 5 == 0)
        {
            iwdg_feed();
        }

        if (task_tick % 10 == 0)
        {
            rtc_get_time(&rtc_time);
        }

        if (task_tick % 100 == 0)
        {
            debug_printf("系统频率 :%d HZ\r\n", system_get_freq());
            debug_printf("系统电压 :%.2fV\r\n", battery_get_voltage());
            debug_printf("日期 :%04d-%02d-%02d, week:%d\r\n", rtc_time.year, rtc_time.month, rtc_time.day, rtc_time.week);
            debug_printf("时间 :%02d:%02d:%02d\r\n", rtc_time.hour, rtc_time.min, rtc_time.sec);
        }


        if (task_tick % 100 == 0)
        {
            debug_printf("\r\n");
            my_printf("********************************************\r\n");

            my_printf("系统总堆大小 :%d Byte\r\n", configTOTAL_HEAP_SIZE);
            uint32_t heap_size = xPortGetFreeHeapSize();
            my_printf("系统空闲堆大小 :%d Byte\r\n", heap_size);
            my_printf("系统内存占用率 :%.2f%%\r\n", (1 - (float)heap_size / configTOTAL_HEAP_SIZE) * 100);

            vTaskList(task_log_buf);
            my_printf("B:阻塞  R:就绪  D:删除  S:暂停  X:运行 \r\n");
            my_printf("任务名\t\t\t状态\t优先级\t剩余栈\t序号\r\n");
            my_printf("%s", task_log_buf);

            my_printf("********************************************\r\n");
        }

        if (task_tick++ == 200)
            task_tick = 0;
    }
    vTaskDelete(NULL);
}

/**
 * @brief       启动状态监测任务
 * @param       无
 * @retval      1:失败 0:成功
 */
uint8_t app_state_task_start(void)
{
    if (is_app_state_task_start)
        return 1;

    if (xTaskCreate(app_state_task, "app_state_task", 128 + 64, NULL, 1, NULL) != pdPASS)
    {
        return 1;
    }
    return 0;
}

/**
 * @brief       停止状态监测任务
 * @param       无
 * @retval      1:失败 0:成功
 */
void app_state_task_stop(void)
{
    is_app_state_task_start = 0;
}
