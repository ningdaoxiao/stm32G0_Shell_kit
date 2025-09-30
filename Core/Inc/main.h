/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2022 STMicroelectronics.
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
#include "stm32g0xx_hal.h"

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
#define MCU_VBUSADC_EN_Pin GPIO_PIN_0
#define MCU_VBUSADC_EN_GPIO_Port GPIOC
#define MCU_VBATADC_EN_Pin GPIO_PIN_1
#define MCU_VBATADC_EN_GPIO_Port GPIOC
#define MCU_VBUS_ADC_Pin GPIO_PIN_0
#define MCU_VBUS_ADC_GPIO_Port GPIOA
#define MCU_BAT_ADC_Pin GPIO_PIN_1
#define MCU_BAT_ADC_GPIO_Port GPIOA
#define MCU_OLED_MOSI_Pin GPIO_PIN_7
#define MCU_OLED_MOSI_GPIO_Port GPIOA
#define MCU_UART3_RX_Pin GPIO_PIN_0
#define MCU_UART3_RX_GPIO_Port GPIOB
#define MCU_EEPROM_WP_Pin GPIO_PIN_1
#define MCU_EEPROM_WP_GPIO_Port GPIOB
#define MCU_3AXIS_INT_Pin GPIO_PIN_12
#define MCU_3AXIS_INT_GPIO_Port GPIOB
#define MCU_TOUCH_IRQ_Pin GPIO_PIN_14
#define MCU_TOUCH_IRQ_GPIO_Port GPIOB
#define MCU_TOUCH2_Pin GPIO_PIN_15
#define MCU_TOUCH2_GPIO_Port GPIOB
#define MCU_TOUCH1_Pin GPIO_PIN_8
#define MCU_TOUCH1_GPIO_Port GPIOA
#define MCU_I2C1_SCL_Pin GPIO_PIN_9
#define MCU_I2C1_SCL_GPIO_Port GPIOA
#define MCU_TIMER3_PWM1_Pin GPIO_PIN_6
#define MCU_TIMER3_PWM1_GPIO_Port GPIOC
#define MCU_18B20_DQ_Pin GPIO_PIN_9
#define MCU_18B20_DQ_GPIO_Port GPIOD
#define MCU_I2C1_SDA_Pin GPIO_PIN_10
#define MCU_I2C1_SDA_GPIO_Port GPIOA
#define MCU_OLED_MISO_Pin GPIO_PIN_11
#define MCU_OLED_MISO_GPIO_Port GPIOA
#define MCU_M2_PWM_L3_Pin GPIO_PIN_12
#define MCU_M2_PWM_L3_GPIO_Port GPIOA
#define MCU_M2_PWM_L2_Pin GPIO_PIN_15
#define MCU_M2_PWM_L2_GPIO_Port GPIOA
#define MCU_M2_PWM_H2_Pin GPIO_PIN_0
#define MCU_M2_PWM_H2_GPIO_Port GPIOD
#define MCU_M2_PWM_H1_Pin GPIO_PIN_1
#define MCU_M2_PWM_H1_GPIO_Port GPIOD
#define MCU_OLED_RST_Pin GPIO_PIN_5
#define MCU_OLED_RST_GPIO_Port GPIOD
#define MCU_OLED_CS_Pin GPIO_PIN_6
#define MCU_OLED_CS_GPIO_Port GPIOD
#define MCU_MOSCHE_EN_Pin GPIO_PIN_3
#define MCU_MOSCHE_EN_GPIO_Port GPIOB
#define MCU_MOSCHD_EN_Pin GPIO_PIN_4
#define MCU_MOSCHD_EN_GPIO_Port GPIOB
#define MCU_MOSCHC_EN_Pin GPIO_PIN_5
#define MCU_MOSCHC_EN_GPIO_Port GPIOB
#define MCU_MOSCHB_EN_Pin GPIO_PIN_6
#define MCU_MOSCHB_EN_GPIO_Port GPIOB
#define MCU_MOSCHA_EN_Pin GPIO_PIN_7
#define MCU_MOSCHA_EN_GPIO_Port GPIOB
#define MCU_USBPD_CC1_Pin GPIO_PIN_8
#define MCU_USBPD_CC1_GPIO_Port GPIOB
#define MCU_USBPD_CC2_Pin GPIO_PIN_9
#define MCU_USBPD_CC2_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
