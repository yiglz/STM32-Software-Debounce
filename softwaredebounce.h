#ifndef INC_SOFTWAREDEBOUNCE_H_
#define INC_SOFTWAREDEBOUNCE_H_

#include "main.h"



typedef enum {
	PULL_DOWN_ACTIVATED = 0,
	PULL_UP_ACTIVATED
} PullUp_PullDown_Select_t;




/*Button Return States*/
typedef enum {
	BUTTON_IS_IDLE,    /*!< Button is currently not pressed or waiting for debounce */
	BUTTON_IS_PRESSED  /*!< Button is pressed and validated (One-shot trigger) */
} ButtonState_Return_t;






/* Button Object Structure */
typedef struct {
	GPIO_TypeDef* GPIOx;                   /*!< GPIO Port. e.g., GPIOA */
	uint16_t GPIO_Pin;                     /*!< GPIO Pin. e.g., GPIO_PIN_0 */
	uint8_t current_state;                 /*!< Internal: Last physical read */
	PullUp_PullDown_Select_t idle_status;  /*!< Physical idle logic level */
	uint32_t debounce_timeout;             /*!< Debounce delay in ms */
	uint32_t last_pressed_tick;            /*!< Internal: Timer tick memory */
	uint8_t trigger_lock;                  /*!< Internal: Edge-trigger lock */
} MyButton_t;





/* Function Prototypes -------------------------------------------------------*/
void ButtonInit(MyButton_t* button, GPIO_TypeDef* GPIOPort, uint16_t GPIOPin, PullUp_PullDown_Select_t select, uint32_t timeout);
ButtonState_Return_t is_Button_Pressed(MyButton_t* button);

#endif /* INC_SOFTWAREDEBOUNCE_H_ */
