/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "dj_motor.h"
#include "ZDrive.h"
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
/* Definitions for BreathLed */
osThreadId_t BreathLedHandle;
const osThreadAttr_t BreathLed_attributes = {
  .name = "BreathLed",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for zdrive */
osThreadId_t zdriveHandle;
const osThreadAttr_t zdrive_attributes = {
  .name = "zdrive",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for djmotor */
osThreadId_t djmotorHandle;
const osThreadAttr_t djmotor_attributes = {
  .name = "djmotor",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for BEEP */
osThreadId_t BEEPHandle;
const osThreadAttr_t BEEP_attributes = {
  .name = "BEEP",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityLow,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void Breath_Led(void *argument);
void Zdrive(void *argument);
void Djmotor(void *argument);
void Beep(void *argument);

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
  /* creation of BreathLed */
  BreathLedHandle = osThreadNew(Breath_Led, NULL, &BreathLed_attributes);

  /* creation of zdrive */
  zdriveHandle = osThreadNew(Zdrive, NULL, &zdrive_attributes);

  /* creation of djmotor */
  djmotorHandle = osThreadNew(Djmotor, NULL, &djmotor_attributes);

  /* creation of BEEP */
  BEEPHandle = osThreadNew(Beep, NULL, &BEEP_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_Breath_Led */
/**
  * @brief  Function implementing the BreathLed thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_Breath_Led */
void Breath_Led(void *argument)
{
  /* USER CODE BEGIN Breath_Led */
  /* 正常工作时：两个灯交替闪烁 */
  for(;;)
  {
    HAL_GPIO_WritePin(GPIOA, LED_1_Pin, GPIO_PIN_SET);   
    HAL_GPIO_WritePin(GPIOA, LED_2_Pin, GPIO_PIN_RESET); 
    osDelay(500);                                       

    HAL_GPIO_WritePin(GPIOA, LED_1_Pin, GPIO_PIN_RESET); 
    HAL_GPIO_WritePin(GPIOA, LED_2_Pin, GPIO_PIN_SET);   
    osDelay(500);
  }
  /* USER CODE END Breath_Led */
}

/* USER CODE BEGIN Header_Zdrive */
/**
* @brief Function implementing the zdrive thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Zdrive */
void Zdrive(void *argument)
{
  /* USER CODE BEGIN Zdrive */
  for(;;)
  {
    ZdriveFunc();     /* 状态机 */
    osDelay(1);       /* 1ms = 1kHz 控制周期 */
  }
  /* USER CODE END Zdrive */
}

/* USER CODE BEGIN Header_Djmotor */
/**
* @brief Function implementing the djmotor thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Djmotor */
void Djmotor(void *argument)
{
  /* USER CODE BEGIN Djmotor */

  for(;;)
  {
    DJmotor_Func();   /* 状态机 */
    osDelay(1);       /*1kHz控制周期*/
  }
  /* USER CODE END Djmotor */
}

/* USER CODE BEGIN Header_Beep */
/**
* @brief Function implementing the BEEP thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Beep */
void Beep(void *argument)
{
  /* USER CODE BEGIN Beep */
  /* 上电时快速响两下 */
  for(;;)
  {
    HAL_GPIO_WritePin(GPIOA, BEEP_Pin, GPIO_PIN_SET);  
    osDelay(100);
    HAL_GPIO_WritePin(GPIOA, BEEP_Pin, GPIO_PIN_RESET); 

    osDelay(100);

    HAL_GPIO_WritePin(GPIOA, BEEP_Pin, GPIO_PIN_SET);   
    osDelay(100);
    HAL_GPIO_WritePin(GPIOA, BEEP_Pin, GPIO_PIN_RESET); 

    osThreadExit(); 
  }
  /* USER CODE END Beep */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

