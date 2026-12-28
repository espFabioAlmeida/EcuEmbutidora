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
#include "stm32f4xx_hal.h"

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
#define GNSS_RESET_Pin GPIO_PIN_4
#define GNSS_RESET_GPIO_Port GPIOA
#define GNSS_JAMMER_Pin GPIO_PIN_5
#define GNSS_JAMMER_GPIO_Port GPIOA
#define LED_CPU_Pin GPIO_PIN_6
#define LED_CPU_GPIO_Port GPIOA
#define LED_COM_Pin GPIO_PIN_7
#define LED_COM_GPIO_Port GPIOA
#define LED_CAN1_Pin GPIO_PIN_12
#define LED_CAN1_GPIO_Port GPIOE
#define LED_CAN2_Pin GPIO_PIN_13
#define LED_CAN2_GPIO_Port GPIOE
#define LED_IHM_Pin GPIO_PIN_14
#define LED_IHM_GPIO_Port GPIOE
#define LED_PLMUG_Pin GPIO_PIN_15
#define LED_PLMUG_GPIO_Port GPIOE
#define IN2_Pin GPIO_PIN_14
#define IN2_GPIO_Port GPIOB
#define IN4_Pin GPIO_PIN_15
#define IN4_GPIO_Port GPIOB
#define IN6_Pin GPIO_PIN_8
#define IN6_GPIO_Port GPIOD
#define IN8_Pin GPIO_PIN_10
#define IN8_GPIO_Port GPIOD
#define IN10_Pin GPIO_PIN_14
#define IN10_GPIO_Port GPIOD
#define IN5_Pin GPIO_PIN_8
#define IN5_GPIO_Port GPIOA
#define IN3_Pin GPIO_PIN_0
#define IN3_GPIO_Port GPIOD
#define IN1_Pin GPIO_PIN_1
#define IN1_GPIO_Port GPIOD
#define IN7_Pin GPIO_PIN_4
#define IN7_GPIO_Port GPIOD
#define IN9_Pin GPIO_PIN_5
#define IN9_GPIO_Port GPIOD
#define RELE1_Pin GPIO_PIN_6
#define RELE1_GPIO_Port GPIOD
#define RELE2_Pin GPIO_PIN_7
#define RELE2_GPIO_Port GPIOD
#define RELE3_Pin GPIO_PIN_4
#define RELE3_GPIO_Port GPIOB
#define RELE4_Pin GPIO_PIN_5
#define RELE4_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
