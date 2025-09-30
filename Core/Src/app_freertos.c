/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : app_freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "shell.h"
#include "shell_port.h"
#include "oled_u8g2.h"
#include "u8g2.h"
#include "drv_tps55289.h"
#include "life.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .priority = (osPriority_t) osPriorityNormal,
  .stack_size = 128 * 4
};
/* Definitions for U8g2Task */
osThreadId_t U8g2TaskHandle;
const osThreadAttr_t U8g2Task_attributes = {
  .name = "U8g2Task",
  .priority = (osPriority_t) osPriorityLow,
  .stack_size = 128 * 4
};
/* Definitions for letterShellTask */
osThreadId_t letterShellTaskHandle;
const osThreadAttr_t letterShellTask_attributes = {
  .name = "letterShellTask",
  .priority = (osPriority_t) osPriorityLow,
  .stack_size = 256 * 4
};

/* Definitions for letterShellTask */
osThreadId_t RTCTaskHandle;
const osThreadAttr_t RTCTask_attributes = {
  .name = "RTCTask",
  .priority = (osPriority_t) osPriorityLow,
  .stack_size = 256 * 4
};
/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
void StartRTCTask(void *argument);
/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartU8g2Task(void *argument);
void StartletterShellTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* creation of U8g2Task */
  U8g2TaskHandle = osThreadNew(StartU8g2Task, NULL, &U8g2Task_attributes);

  /* creation of letterShellTask */
  letterShellTaskHandle = osThreadNew(StartletterShellTask, (void*) &shell, &letterShellTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  RTCTaskHandle = osThreadNew(StartRTCTask, NULL, &RTCTask_attributes);
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN StartDefaultTask */
  /* Infinite loop */
  for(;;)
  {
	
	osDelay(1);
  }
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartU8g2Task */
/**
* @brief Function implementing the U8g2Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartU8g2Task */
void StartU8g2Task(void *argument)
{
  /* USER CODE BEGIN StartU8g2Task */
  /* Infinite loop */
//    uint16_t Vout_lsb=5645;
//    uint32_t Vref_ext=450000;
    /*Vref_ext =45mV+0.5645mV*ref_lsb
    **外部电阻比例为十倍
    **ref_lsb=(Vout/10-45mV)/0.5645
    
    ** 使用内部参考
    ** 5V-->ref=0.5V  ref_lsb=0x01A4
    ** 6V-->ref=0.5V  ref_lsb=0x0204
    ** 7V-->ref=0.5V  ref_lsb=0x0268
    ** 8V-->ref=0.5V  ref_lsb=0x02CC
    ** 9V-->ref=0.5V  ref_lsb=0x0332
    **10V-->ref=1.0V  ref_lsb=0x0396
    **11V-->ref=1.1V  ref_lsb=0x0400
    **/
    u8g2_t u8g2; // a structure which will contain all the data for one display
    uint8_t tps55289_status;
    u8g2Init(&u8g2);
    life_init();
    test_u8g2(&u8g2); 
    //init tps55289
    I2C_ADR_SCAN(1);
    TPS55289_Init(&hi2c1);
//    TPS55289_SetVoltage(0x01A4);    //设置为5V
    TPS55289_SetVoltage(0x01A4);        
    TPS55289_SetCurrentLimit(TPS55289_IOUT_LIMIT_MAX);
    
    for(;;)
    {
        life_update();
        life_draw(&u8g2);

        osDelay(100);
        //vTaskDelete(NULL);
    }
  /* USER CODE END StartU8g2Task */
}

/* USER CODE BEGIN Header_StartletterShellTask */
/**
* @brief Function implementing the letterShellTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartletterShellTask */
__weak void StartletterShellTask(void *argument)
{
  /* USER CODE BEGIN StartletterShellTask */
  /* Infinite loop */
  for(;;)
  {
	  //shellTask(&shell);
    osDelay(1);
  }
  /* USER CODE END StartletterShellTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void StartRTCTask(void *argument)
{
	for(;;)
	{
		
		//shellTask(&shell);
		osDelay(500);
	}
}
/* USER CODE END Application */

