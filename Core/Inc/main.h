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
#include "stm32l0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
extern I2C_HandleTypeDef hi2c1;

extern uint8_t m_sec, m_min, m_hour, m_wday;
extern uint8_t alarm_wday, alarm_hour, alarm_min;
extern uint8_t displayTypeSelect;
extern uint8_t alarmMode;
extern uint8_t usrInputMode;
extern uint8_t RV3028Mode;
extern uint16_t mainCount;

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define HIGH_2_Pin GPIO_PIN_14
#define HIGH_2_GPIO_Port GPIOC
#define HIGH_3_Pin GPIO_PIN_15
#define HIGH_3_GPIO_Port GPIOC
#define HOUR_LOW_3_Pin GPIO_PIN_1
#define HOUR_LOW_3_GPIO_Port GPIOA
#define HOUR_LOW_2_Pin GPIO_PIN_3
#define HOUR_LOW_2_GPIO_Port GPIOA
#define HOUR_LOW_1_Pin GPIO_PIN_4
#define HOUR_LOW_1_GPIO_Port GPIOA
#define MIN_LOW_1_Pin GPIO_PIN_5
#define MIN_LOW_1_GPIO_Port GPIOA
#define MIN_LOW_2_Pin GPIO_PIN_6
#define MIN_LOW_2_GPIO_Port GPIOA
#define MIN_LOW_3_Pin GPIO_PIN_7
#define MIN_LOW_3_GPIO_Port GPIOA
#define HIGH_4_Pin GPIO_PIN_0
#define HIGH_4_GPIO_Port GPIOB
#define MIN_LED_1_Pin GPIO_PIN_1
#define MIN_LED_1_GPIO_Port GPIOB
#define MIN_LED_2_Pin GPIO_PIN_8
#define MIN_LED_2_GPIO_Port GPIOA
#define MIN_LED_3_Pin GPIO_PIN_3
#define MIN_LED_3_GPIO_Port GPIOB
#define MIN_LED_4_Pin GPIO_PIN_6
#define MIN_LED_4_GPIO_Port GPIOB
#define HIGH_1_Pin GPIO_PIN_7
#define HIGH_1_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
