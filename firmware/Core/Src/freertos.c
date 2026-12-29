/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Task.h"
#include "semphr.h"
#include "OLED.h"
#include "Menu.h"
#include "Tasks.h"
#include "Key.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
typedef StaticTask_t osStaticThreadDef_t;
typedef StaticSemaphore_t osStaticMutexDef_t;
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
//TaskHandle_t Task3_Handle;
/* USER CODE END Variables */
/* Definitions for Menu */
osThreadId_t MenuHandle;
uint32_t MenuBuffer[ 300 ];
osStaticThreadDef_t MenuControlBlock;
const osThreadAttr_t Menu_attributes = {
  .name = "Menu",
  .cb_mem = &MenuControlBlock,
  .cb_size = sizeof(MenuControlBlock),
  .stack_mem = &MenuBuffer[0],
  .stack_size = sizeof(MenuBuffer),
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for Events */
osThreadId_t EventsHandle;
uint32_t EventsBuffer[ 128 ];
osStaticThreadDef_t EventsControlBlock;
const osThreadAttr_t Events_attributes = {
  .name = "Events",
  .cb_mem = &EventsControlBlock,
  .cb_size = sizeof(EventsControlBlock),
  .stack_mem = &EventsBuffer[0],
  .stack_size = sizeof(EventsBuffer),
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for Key */
osThreadId_t KeyHandle;
uint32_t KeyBuffer[ 128 ];
osStaticThreadDef_t KeyControlBlock;
const osThreadAttr_t Key_attributes = {
  .name = "Key",
  .cb_mem = &KeyControlBlock,
  .cb_size = sizeof(KeyControlBlock),
  .stack_mem = &KeyBuffer[0],
  .stack_size = sizeof(KeyBuffer),
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for FlashLight */
osThreadId_t FlashLightHandle;
const osThreadAttr_t FlashLight_attributes = {
  .name = "FlashLight",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Temperature */
osThreadId_t TemperatureHandle;
const osThreadAttr_t Temperature_attributes = {
  .name = "Temperature",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for SetLight */
osThreadId_t SetLightHandle;
const osThreadAttr_t SetLight_attributes = {
  .name = "SetLight",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for PulseSensor */
osThreadId_t PulseSensorHandle;
const osThreadAttr_t PulseSensor_attributes = {
  .name = "PulseSensor",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for AutoLight */
osThreadId_t AutoLightHandle;
const osThreadAttr_t AutoLight_attributes = {
  .name = "AutoLight",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for mx_OLED_C */
osMutexId_t mx_OLED_CHandle;
osStaticMutexDef_t myMutex01ControlBlock;
const osMutexAttr_t mx_OLED_C_attributes = {
  .name = "mx_OLED_C",
  .cb_mem = &myMutex01ControlBlock,
  .cb_size = sizeof(myMutex01ControlBlock),
};
/* Definitions for mx_OLED_W */
osMutexId_t mx_OLED_WHandle;
osStaticMutexDef_t mx_OLED_WControlBlock;
const osMutexAttr_t mx_OLED_W_attributes = {
  .name = "mx_OLED_W",
  .cb_mem = &mx_OLED_WControlBlock,
  .cb_size = sizeof(mx_OLED_WControlBlock),
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);
void StartTask02(void *argument);
void StartTask03(void *argument);
void StartTask04(void *argument);
void StartTask05(void *argument);
void StartTask06(void *argument);
void StartTask07(void *argument);
void StartTask08(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of mx_OLED_C */
  mx_OLED_CHandle = osMutexNew(&mx_OLED_C_attributes);

  /* creation of mx_OLED_W */
  mx_OLED_WHandle = osMutexNew(&mx_OLED_W_attributes);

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
  /* creation of Menu */
  MenuHandle = osThreadNew(StartDefaultTask, NULL, &Menu_attributes);

  /* creation of Events */
  EventsHandle = osThreadNew(StartTask02, NULL, &Events_attributes);

  /* creation of Key */
  KeyHandle = osThreadNew(StartTask03, NULL, &Key_attributes);

  /* creation of FlashLight */
//  FlashLightHandle = osThreadNew(StartTask04, NULL, &FlashLight_attributes);

//  /* creation of Temperature */
//  TemperatureHandle = osThreadNew(StartTask05, NULL, &Temperature_attributes);

//  /* creation of SetLight */
//  SetLightHandle = osThreadNew(StartTask06, NULL, &SetLight_attributes);

//  /* creation of PulseSensor */
//  PulseSensorHandle = osThreadNew(StartTask07, NULL, &PulseSensor_attributes);

//  /* creation of AutoLight */
//  AutoLightHandle = osThreadNew(StartTask08, NULL, &AutoLight_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */

  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartDefaultTask */
/**
  * @brief  Function implementing the Menu thread.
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
		if(xSemaphoreTake(mx_OLED_WHandle,portMAX_DELAY)==pdTRUE)
		{
			Task1();
			xSemaphoreGive(mx_OLED_WHandle);
		}
		osDelay(1);
	}
  /* USER CODE END StartDefaultTask */
}

/* USER CODE BEGIN Header_StartTask02 */
/**
* @brief Function implementing the LED thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask02 */
void StartTask02(void *argument)
{
  /* USER CODE BEGIN StartTask02 */
  /* Infinite loop */
  for(;;)
  {
		Task2();
    osDelay(1);
  }
  /* USER CODE END StartTask02 */
}

/* USER CODE BEGIN Header_StartTask03 */
/**
* @brief Function implementing the Key thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask03 */
void StartTask03(void *argument)
{
  /* USER CODE BEGIN StartTask03 */
  /* Infinite loop */
  for(;;)
  {
		Task3();
    osDelay(1);
  }
  /* USER CODE END StartTask03 */
}

/* USER CODE BEGIN Header_StartTask04 */
/**
* @brief Function implementing the Temperature thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask04 */
void StartTask04(void *argument)
{
  /* USER CODE BEGIN StartTask04 */
  /* Infinite loop */
  for(;;)
  {
		Task4();
    osDelay(1);
  }
  /* USER CODE END StartTask04 */
}

/* USER CODE BEGIN Header_StartTask05 */
/**
* @brief Function implementing the Key thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask05 */
void StartTask05(void *argument)
{
  /* USER CODE BEGIN StartTask05 */
  /* Infinite loop */
  for(;;)
  {
		Task5();
    osDelay(1);
  }
  /* USER CODE END StartTask05 */
}

/* USER CODE BEGIN Header_StartTask06 */
/**
* @brief Function implementing the SetLight thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask06 */
void StartTask06(void *argument)
{
  /* USER CODE BEGIN StartTask06 */
  /* Infinite loop */
  for(;;)
  {
		Task6();
    osDelay(1);
  }
  /* USER CODE END StartTask06 */
}

/* USER CODE BEGIN Header_StartTask07 */
/**
* @brief Function implementing the AutoLight thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask07 */
void StartTask07(void *argument)
{
  /* USER CODE BEGIN StartTask07 */
  /* Infinite loop */
  for(;;)
  {
		Task7();
    osDelay(1);
  }
  /* USER CODE END StartTask07 */
}

/* USER CODE BEGIN Header_StartTask08 */
/**
* @brief Function implementing the AutoLight thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartTask08 */
void StartTask08(void *argument)
{
  /* USER CODE BEGIN StartTask08 */
  /* Infinite loop */
	for(;;)
	{
		if(xSemaphoreTake(mx_OLED_WHandle,portMAX_DELAY)==pdTRUE)
		{
			Task8();
			xSemaphoreGive(mx_OLED_WHandle);
		}
		osDelay(1);
	}
  /* USER CODE END StartTask08 */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
//void Task3(void *argument)
//{
//	//xEventGroupWaitBits(myEventHandle,FL_ON,pdFALSE,pdTRUE,portMAX_DELAY);
//	//xEventGroupWaitBits(myEventHandle,FL_ON,pdFALSE,pdFALSE,portMAX_DELAY);
//	for(;;)
//	{
//		
//		osDelay(1);
//	}
//	//xEventGroupSetBits(myEventHandle,LED_OFF);
//}
/* USER CODE END Application */

