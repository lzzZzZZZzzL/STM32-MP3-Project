#ifndef __DEBUG_H_
#define __DEBUG_H_

/* =========================== 用户配置 =========================== */
// clang-format off
#include "main.h"
#include "stdio.h"
#include "string.h"
#include "debug.h"

#define system_log(...)         debug_printf(##__VA_ARGS__)  /* 系统日志输出 */

/* 单个宏判断是否存在对应复位源（非0触发） */
#define SYS_RST_LPWRRST         __HAL_RCC_GET_FLAG(RCC_FLAG_LPWRRST)    /* 低功耗管理复位 */
#define SYS_RST_WWDGRST         __HAL_RCC_GET_FLAG(RCC_FLAG_WWDGRST)    /* 窗口看门狗复位 */
#define SYS_RST_IWDGRST         __HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST)    /* 独立看门狗复位 */
#define SYS_RST_SFTRST          __HAL_RCC_GET_FLAG(RCC_FLAG_SFTRST)     /* 软件复位 */
#define SYS_RST_PORRST          __HAL_RCC_GET_FLAG(RCC_FLAG_PORRST)     /* POR/PDR 复位 */
#define SYS_RST_PINRST          __HAL_RCC_GET_FLAG(RCC_FLAG_PINRST)     /* NRST 引脚复位 */
#define SYS_RST_CLEAR_FLAGS()   __HAL_RCC_CLEAR_RESET_FLAGS()           /* 清除所有复位标志 */

// clang-format on
static inline void DELAY_MS(uint32_t ms) /* 系统延时接口 */
{
    HAL_Delay(ms);
}

static inline void DELAY_US(uint32_t us) /* 系统微秒延时接口 */
{
}

static inline void SOFT_RESET(void) /* 系统软件复位接口 */
{
    NVIC_SystemReset();
}

static inline uint32_t GET_TICK(void) /* 系统时钟获取接口 */
{
    return HAL_GetTick();
}

static inline uint32_t GET_FREQ(void) /* 系统时钟获取接口 */
{
    return HAL_RCC_GetSysClockFreq();
}

static void SET_FREQ(uint32_t freq) /* 系统时钟设置接口 */
{
    /* 第一步先关闭 HSE */
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
    {
        Error_Handler();
    }

    /* 第二步设置 HSE */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;

    if (freq == 80000000)
        RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL10;
    else if (freq == 72000000)
        RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
    else
        RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;

    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }

    MX_USART2_UART_Init();
    MX_I2S3_Init();
}
/* =========================== 外部声明 =========================== */

#include "stdint.h"

/**
 * @brief       系统复位源检测函数
 * @param       无
 * @retval      无
 */
void system_check_rst(void);

/**
 * @brief       系统延时函数
 * @param       ms: 延时时间，单位为毫秒
 * @retval      无
 */
void system_delay_ms(uint32_t ms);

/**
 * @brief       系统微秒延时函数
 * @param       us: 延时时间，单位为微秒
 * @retval      无
 */
void system_delay_us(uint32_t us);

/**
 * @brief       系统软件复位函数
 * @param       无
 * @retval      无
 */
void system_soft_reset(void);

/**
 * @brief       获取系统时钟滴答
 * @param       无
 * @retval      系统时钟滴答，单位为毫秒
 */
uint32_t system_get_tick(void);

/**
 * @brief       获取系统时钟频率
 * @param       无
 * @retval      系统时钟频率，单位为赫兹
 */
uint32_t system_get_freq(void);

/**
 * @brief       设置系统时钟频率
 * @param       freq: 系统时钟频率，单位为赫兹
 * @retval      无
 */
void system_set_freq(uint32_t freq);

#endif
