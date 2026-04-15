
#include "softwaredebounce.h"
#include <string.h>

/**
  * @brief  Initializes the Button object with given hardware parameters.
  * @param  button: Pointer to the MyButton_t object to be initialized.
  * @param  GPIOPort: The GPIO Port where the button is connected (e.g., GPIOA).
  * @param  GPIOPin: The GPIO Pin number (e.g., GPIO_PIN_0).
  * @param  select: Pull down or pull-up status of the input pin (PULL_DOWN_ACTIVATED or PULL_UP_ACTIVATED).
  * @param  timeout: Debounce filter time in milliseconds (Recommended: 20-50ms).
  * @retval None
  */
void ButtonInit(MyButton_t *button, GPIO_TypeDef *GPIOPort, uint16_t GPIOPin, PullUp_PullDown_Select_t select, uint32_t timeout) {
	memset(button, 0, sizeof(MyButton_t));
	button->GPIOx = GPIOPort;
	button->GPIO_Pin = GPIOPin;
	button->idle_status = select;
	button->debounce_timeout = timeout;
	button->current_state = button->idle_status;
	button->trigger_lock = 0;
}

/**
  * @brief  Non-blocking code that checks the button's physical state.
  * @param  button: Pointer to the initialized MyButton_t object.
  * @retval ButtonState_Return_t: BUTTON_IS_PRESSED if valid press detected, else BUTTON_IS_IDLE.
  */
ButtonState_Return_t is_Button_Pressed(MyButton_t *button) {


	if (HAL_GPIO_ReadPin(button->GPIOx, button->GPIO_Pin) != button->current_state) {
		button->current_state = HAL_GPIO_ReadPin(button->GPIOx, button->GPIO_Pin);
		button->last_pressed_tick = HAL_GetTick();
	}

  	if ((HAL_GetTick() - button->last_pressed_tick) < button->debounce_timeout) {
		return BUTTON_IS_IDLE;
	}
    else if ((HAL_GetTick() - button->last_pressed_tick) >= button->debounce_timeout) {


		if(HAL_GPIO_ReadPin(button->GPIOx, button->GPIO_Pin) == button->current_state) {

			if(button->current_state != button->idle_status) {
                if(button->trigger_lock == 0) {
                    button->trigger_lock = 1;
			        return BUTTON_IS_PRESSED;
                } else {
                    return BUTTON_IS_IDLE;
                }
            }
            else {
                button->trigger_lock = 0;
			    return BUTTON_IS_IDLE;
            }
		}
		return BUTTON_IS_IDLE;
	}

    return BUTTON_IS_IDLE;
}
