/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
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
#include "semphr.h"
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
/* Definitions for Task_uadt */
osThreadId_t Task_uadtHandle;
const osThreadAttr_t Task_uadt_attributes = {
  .name = "Task_uadt",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Task_tim */
osThreadId_t Task_timHandle;
const osThreadAttr_t Task_tim_attributes = {
  .name = "Task_tim",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for CountingSem_uart */
osSemaphoreId_t CountingSem_uartHandle;
const osSemaphoreAttr_t CountingSem_uart_attributes = {
  .name = "CountingSem_uart"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void AppTask_uadt(void *argument);
void AppTask_tim(void *argument);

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

  /* Create the semaphores(s) */
  /* creation of CountingSem_uart */
  CountingSem_uartHandle = osSemaphoreNew(5, 0, &CountingSem_uart_attributes);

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
  /* creation of Task_uadt */
  Task_uadtHandle = osThreadNew(AppTask_uadt, NULL, &Task_uadt_attributes);

  /* creation of Task_tim */
  Task_timHandle = osThreadNew(AppTask_tim, NULL, &Task_tim_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
    /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
    /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_AppTask_uadt */
/**
  * @brief  Function implementing the Task_uadt thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_AppTask_uadt */
void AppTask_uadt(void *argument)
{
  /* USER CODE BEGIN AppTask_uadt */
    char str[100];
    sprintf(str, "Total tasks: %lu\r\n", uxSemaphoreGetCount(CountingSem_uartHandle));
    HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
    /* Infinite loop */
    for(;;)
    {
        if (xSemaphoreTake(CountingSem_uartHandle, pdMS_TO_TICKS(100)) == pdTRUE) {
            HAL_UART_Transmit(&huart1, (uint8_t*)"Task_uadt\r\n", 10, 1000);
        } else {
            HAL_UART_Transmit(&huart1, (uint8_t*)"Task_uadt timeout\r\n", 18, 1000);
        }
        sprintf(str, "Available tasks: %lu\r\n", uxSemaphoreGetCount(CountingSem_uartHandle));
        HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
        osDelay(1000);
    }
  /* USER CODE END AppTask_uadt */
}

/* USER CODE BEGIN Header_AppTask_tim */
/**
* @brief Function implementing the Task_tim thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_AppTask_tim */
void AppTask_tim(void *argument)
{
  /* USER CODE BEGIN AppTask_tim */
    TickType_t xLastWakeTime = xTaskGetTickCount();
    /* Infinite loop */
    for(;;)
    {
        BaseType_t xResult = pdFALSE;
        if (CountingSem_uartHandle!= NULL) {
            xSemaphoreGiveFromISR(CountingSem_uartHandle, &xResult);
            portYIELD_FROM_ISR(xResult);
        }
//        osDelay(1);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(500));
    }
  /* USER CODE END AppTask_tim */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

