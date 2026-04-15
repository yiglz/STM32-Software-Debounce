# STM32-Software-Debounce
A lightweight and non-blocking software debounce library for STM32 microcontrollers using the STM32 HAL driver.

## Integration
1. Place `softwaredebounce.h` into your project's `Core/Inc` folder.
2. Place `softwaredebounce.c` into your project's `Core/Src` folder.
3. Include the header file in your `main.c`.

## Quick Start (Usage Example)

Here is a minimal implementation inside your `main.c`:

```c
#include "main.h"
#include "softwaredebounce.h"

// 1. Create a button object
MyButton_t UserButton;

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    // MX_GPIO_Init() etc...

    // 2. Initialize the button
    // Example: GPIOA, Pin 0, Hardware Pull-Down, 50ms debounce timeout
    ButtonInit(&UserButton, GPIOA, GPIO_PIN_0, PULL_DOWN_ACTIVATED, 50);

    while (1)
    {
        // 3. Check button state in the infinite loop
        if (is_Button_Pressed(&UserButton) == BUTTON_IS_PRESSED) 
        {
            // Action to perform on button press (e.g., toggle an LED)
            // HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_12);
        }
        
        // Processor is free to do other tasks here!
    }
}
