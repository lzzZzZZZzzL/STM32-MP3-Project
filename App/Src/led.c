#include "led.h"

/**
 * @brief       LED??????
 * @param       ??
 * @retval      ??
 */
void led_init(void)
{
    for (uint8_t i = 0; i < LED_NUM; i++)
    {
        led_set_state(i, LED_OFF);
    }
}

/**
 * @brief       ?¨¨??LED¡Á???
 * @param       led: LED¡À¨¤??
 * @param       state: LED¡Á??? (LED_ON or LED_OFF or LED_TOGGLE)
 * @retval      ??
 */
void led_set_state(uint8_t led, uint8_t state)
{
    if (state != LED_TOGGLE)
        LED_GPIO_PIN_WRITE(led, state);
    else
        LED_GPIO_PIN_TOGGLE(led);
}

/**
 * @brief       ????LED¡Á???
 * @param       led: LED¡À¨¤??
 * @retval      ??
 */
void led_toggle(uint8_t led)
{
    LED_GPIO_PIN_TOGGLE(led);
}
