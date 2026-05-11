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
/* Definitions for Task_uart */
osThreadId_t Task_uartHandle;
const osThreadAttr_t Task_uart_attributes = {
        .name = "Task_uart",
        .stack_size = 256 * 4,
        .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Task_tim */
osThreadId_t Task_timHandle;
const osThreadAttr_t Task_tim_attributes = {
        .name = "Task_tim",
        .stack_size = 256 * 4,
        .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for BinSem_uart */
osSemaphoreId_t BinSem_uartHandle;
const osSemaphoreAttr_t BinSem_uart_attributes = {
        .name = "BinSem_uart"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void AppTask_uart(void *argument);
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
    /* creation of BinSem_uart */
    BinSem_uartHandle = osSemaphoreNew(1, 1, &BinSem_uart_attributes);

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
    /* creation of Task_uart */
    Task_uartHandle = osThreadNew(AppTask_uart, NULL, &Task_uart_attributes);

    /* creation of Task_tim */
    Task_timHandle = osThreadNew(AppTask_tim, NULL, &Task_tim_attributes);

    /* USER CODE BEGIN RTOS_THREADS */
    /* add threads, ... */
    /* USER CODE END RTOS_THREADS */

    /* USER CODE BEGIN RTOS_EVENTS */
    /* add events, ... */
    /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_AppTask_uart */
/**
  * @brief  Function implementing the Task_uart thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_AppTask_uart */
void AppTask_uart(void *argument)
{
    /* USER CODE BEGIN AppTask_uart */
    TickType_t xLastWakeTime = xTaskGetTickCount();
    char str[100];
    /* Infinite loop */
    for(;;)
    {
        if (xSemaphoreTake(BinSem_uartHandle, portMAX_DELAY) == pdTRUE) {
            HAL_UART_Transmit(&huart1, (uint8_t*) "Hello World!\r\n", sizeof("Hello World!\r\n"), 1000);
        }
//        osDelay(1);
//        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(500));
    }
    /* USER CODE END AppTask_uart */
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
    BaseType_t xResult = pdFALSE;
    /* Infinite loop */
    for(;;)
    {
        if (BinSem_uartHandle != NULL) {
            xSemaphoreGiveFromISR(BinSem_uartHandle, &xResult);
            portYIELD_FROM_ISR(xResult);
        }
//        osDelay(1);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(1400));
    }
    /* USER CODE END AppTask_tim */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

