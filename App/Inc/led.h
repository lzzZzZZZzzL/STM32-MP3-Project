#ifndef __LED_H_
#define __LED_H_

/* =========================== 用户配置 =========================== */
// clang-format off
#define LED_OFF         0      
#define LED_ON          1       
#define LED_TOGGLE      2       
/* 用户配置：头文件,LED数量,LED端口,引脚,极性配置,LED变量实例（这个不用修改） */
#include "main.h"
#define LED_NUM             3        
#define LED_PORT            GPIOB,GPIOB,GPIOB,          
#define LED_PIN             GPIO_PIN_7,GPIO_PIN_8,GPIO_PIN_9,   
#define LED_POLARITY        0,0,0                       
static const GPIO_TypeDef   *led_port[LED_NUM]       = {LED_PORT};        
static const uint32_t       led_pin[LED_NUM]        = {LED_PIN};      
static const uint8_t        led_polarity[LED_NUM]   = {LED_POLARITY};
// clang-format on
static void LED_GPIO_PIN_WRITE(uint8_t led, uint8_t state) /* 用户gpio写接口 */
{
    HAL_GPIO_WritePin((GPIO_TypeDef *)led_port[led], led_pin[led], (GPIO_PinState)(state ? led_polarity[led] : !led_polarity[led]));
}
static void LED_GPIO_PIN_TOGGLE(uint8_t led) /* 用户gpio翻转接口 */
{
    HAL_GPIO_TogglePin((GPIO_TypeDef *)led_port[led], led_pin[led]);
}
// clang-format on

/* =========================== 外部声明 =========================== */

#include "stdint.h"

/**
 * @brief       LED初始化
 * @param       无
 * @retval      无
 */
void led_init(void);

/**
 * @brief       设置LED状态
 * @param       led: LED编号
 * @param       state: LED状态 (LED_ON or LED_OFF or LED_TOGGLE)
 * @retval      无
 */
void led_set_state(uint8_t led, uint8_t state);

/**
 * @brief       切换LED状态
 * @param       led: LED编号
 * @retval      无
 */
void led_toggle(uint8_t led);

#endif
