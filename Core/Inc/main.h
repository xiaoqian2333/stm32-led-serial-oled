#ifndef MAIN_H
#define MAIN_H

#include "stm32f1xx_hal.h"

#define LED0_Pin GPIO_PIN_0
#define LED0_GPIO_Port GPIOA
#define LED1_Pin GPIO_PIN_1
#define LED1_GPIO_Port GPIOA
#define LED2_Pin GPIO_PIN_2
#define LED2_GPIO_Port GPIOA
#define DIRECTION_KEY_Pin GPIO_PIN_0
#define DIRECTION_KEY_GPIO_Port GPIOB
#define RUN_KEY_Pin GPIO_PIN_1
#define RUN_KEY_GPIO_Port GPIOB
#define OLED_SCL_Pin GPIO_PIN_6
#define OLED_SCL_GPIO_Port GPIOB
#define OLED_SDA_Pin GPIO_PIN_7
#define OLED_SDA_GPIO_Port GPIOB

extern TIM_HandleTypeDef htim2;
extern UART_HandleTypeDef huart1;
extern DMA_HandleTypeDef hdma_usart1_tx;

#endif
