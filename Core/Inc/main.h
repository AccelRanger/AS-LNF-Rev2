/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "stm32h7xx_hal.h"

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

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define LED1_Pin GPIO_PIN_3
#define LED1_GPIO_Port GPIOE
#define LED2_Pin GPIO_PIN_4
#define LED2_GPIO_Port GPIOE
#define LED3_Pin GPIO_PIN_5
#define LED3_GPIO_Port GPIOE
#define OBS1_Pin GPIO_PIN_0
#define OBS1_GPIO_Port GPIOC
#define OBS2_Pin GPIO_PIN_1
#define OBS2_GPIO_Port GPIOC
#define OBS3_Pin GPIO_PIN_2
#define OBS3_GPIO_Port GPIOC
#define OBS4_Pin GPIO_PIN_3
#define OBS4_GPIO_Port GPIOC
#define LNF1_Pin GPIO_PIN_2
#define LNF1_GPIO_Port GPIOA
#define LNF2_Pin GPIO_PIN_3
#define LNF2_GPIO_Port GPIOA
#define LNF3_Pin GPIO_PIN_4
#define LNF3_GPIO_Port GPIOA
#define LNF4_Pin GPIO_PIN_5
#define LNF4_GPIO_Port GPIOA
#define LNF5_Pin GPIO_PIN_6
#define LNF5_GPIO_Port GPIOA
#define LNF6_Pin GPIO_PIN_7
#define LNF6_GPIO_Port GPIOA
#define LNF9_Pin GPIO_PIN_4
#define LNF9_GPIO_Port GPIOC
#define LNF10_Pin GPIO_PIN_5
#define LNF10_GPIO_Port GPIOC
#define LNF7_Pin GPIO_PIN_0
#define LNF7_GPIO_Port GPIOB
#define LNF8_Pin GPIO_PIN_1
#define LNF8_GPIO_Port GPIOB
#define LEFT_IN1_Pin GPIO_PIN_9
#define LEFT_IN1_GPIO_Port GPIOE
#define LEFT_IN2_Pin GPIO_PIN_11
#define LEFT_IN2_GPIO_Port GPIOE
#define RIGHT_IN1_Pin GPIO_PIN_13
#define RIGHT_IN1_GPIO_Port GPIOE
#define RIGHT_IN2_Pin GPIO_PIN_14
#define RIGHT_IN2_GPIO_Port GPIOE
#define OLED_SDA_Pin GPIO_PIN_11
#define OLED_SDA_GPIO_Port GPIOD
#define OLED_SCL_Pin GPIO_PIN_12
#define OLED_SCL_GPIO_Port GPIOD
#define key2_Pin GPIO_PIN_0
#define key2_GPIO_Port GPIOD
#define key1_Pin GPIO_PIN_1
#define key1_GPIO_Port GPIOD
#define tof_SCL_Pin GPIO_PIN_8
#define tof_SCL_GPIO_Port GPIOB
#define tof_SDA_Pin GPIO_PIN_9
#define tof_SDA_GPIO_Port GPIOB
#define TOF_XSHUT1_Pin GPIO_PIN_0
#define TOF_XSHUT1_GPIO_Port GPIOE
#define TOF_XSHUT2_Pin GPIO_PIN_1
#define TOF_XSHUT2_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
