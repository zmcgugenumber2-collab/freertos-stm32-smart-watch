/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define En_B_Pin GPIO_PIN_1
#define En_B_GPIO_Port GPIOA
#define En_B_EXTI_IRQn EXTI1_IRQn
#define En_A_Pin GPIO_PIN_2
#define En_A_GPIO_Port GPIOA
#define En_A_EXTI_IRQn EXTI2_IRQn
#define Forward_Pin GPIO_PIN_3
#define Forward_GPIO_Port GPIOA
#define Back_Pin GPIO_PIN_4
#define Back_GPIO_Port GPIOA
#define LED_Pin GPIO_PIN_5
#define LED_GPIO_Port GPIOA
#define Light_Pin GPIO_PIN_6
#define Light_GPIO_Port GPIOA
#define Pulse_Pin GPIO_PIN_7
#define Pulse_GPIO_Port GPIOA
#define Pulse_Switch_Pin GPIO_PIN_0
#define Pulse_Switch_GPIO_Port GPIOB
#define DQ_Pin GPIO_PIN_1
#define DQ_GPIO_Port GPIOB
#define SPI2_NSS_Pin GPIO_PIN_10
#define SPI2_NSS_GPIO_Port GPIOB
#define SPI2_SCK_Pin GPIO_PIN_11
#define SPI2_SCK_GPIO_Port GPIOB
#define SPI2_MISO_Pin GPIO_PIN_12
#define SPI2_MISO_GPIO_Port GPIOB
#define SPI2_MOSI_Pin GPIO_PIN_13
#define SPI2_MOSI_GPIO_Port GPIOB
#define GT_HOLD_Pin GPIO_PIN_14
#define GT_HOLD_GPIO_Port GPIOB
#define SD_CS_Pin GPIO_PIN_15
#define SD_CS_GPIO_Port GPIOA
#define I2C1_SCL_Pin GPIO_PIN_8
#define I2C1_SCL_GPIO_Port GPIOB
#define I2C1_SDA_Pin GPIO_PIN_9
#define I2C1_SDA_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
