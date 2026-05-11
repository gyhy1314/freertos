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
/* Definitions for Task_UART */
osThreadId_t Task_UARTHandle;
const osThreadAttr_t Task_UART_attributes = {
  .name = "Task_UART",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal,
};
/* Definitions for Task_Scan */
osThreadId_t Task_ScanHandle;
const osThreadAttr_t Task_Scan_attributes = {
  .name = "Task_Scan",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Queue_Uart */
osMessageQueueId_t Queue_UartHandle;
const osMessageQueueAttr_t Queue_Uart_attributes = {
  .name = "Queue_Uart"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void AppTask_UART(void *argument);
void AppTask_Scan(void *argument);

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

  /* Create the queue(s) */
  /* creation of Queue_Uart */
  Queue_UartHandle = osMessageQueueNew (10, sizeof(uint8_t), &Queue_Uart_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
    /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of Task_UART */
  Task_UARTHandle = osThreadNew(AppTask_UART, NULL, &Task_UART_attributes);

  /* creation of Task_Scan */
  Task_ScanHandle = osThreadNew(AppTask_Scan, NULL, &Task_Scan_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
    /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
    /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_AppTask_UART */
/**
  * @brief  Function implementing the Task_UART thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_AppTask_UART */
void AppTask_UART(void *argument)
{
  /* USER CODE BEGIN AppTask_UART */
    TickType_t xLastWakeTime = xTaskGetTickCount();
    char str[100];
    sprintf(str, "Queue Name: %s\r\n", pcQueueGetName(Queue_UartHandle));
    HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
    sprintf(str, "Queue Size: %lu\r\n", uxQueueSpacesAvailable(Queue_UartHandle));
    HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
    uint8_t data;
    /* Infinite loop */
    for(;;)
    {
        sprintf(str,"Task High Priority: %lu\r\n", uxTaskGetStackHighWaterMark(Task_UARTHandle));
        HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);

        sprintf(str, "Task High Priority: %lu\r\n", uxTaskGetStackHighWaterMark(Task_ScanHandle));
        HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);

        sprintf(str, "uxQueueMessagesWaiting: %lu\r\n", uxQueueMessagesWaiting(Queue_UartHandle));
        HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);

        sprintf(str, "Queue Size: %lu\r\n", uxQueueSpacesAvailable(Queue_UartHandle));
        HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);

        if (xQueueReceive(Queue_UartHandle, &data, pdMS_TO_TICKS(50)) == pdTRUE) {
            sprintf(str, "Received data: %d\r\n", data);
            HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);

        }
        vTaskDelayUntil (&xLastWakeTime, pdMS_TO_TICKS(1000));

//    osDelay(1);

    }

  /* USER CODE END AppTask_UART */
}

/* USER CODE BEGIN Header_AppTask_Scan */
/**
* @brief Function implementing the Task_Scan thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_AppTask_Scan */
void AppTask_Scan(void *argument)
{
  /* USER CODE BEGIN AppTask_Scan */
    uint8_t data = 0;
    /* Infinite loop */
    for(;;)
    {
        data++;
        BaseType_t err = xQueueSendToBack(Queue_UartHandle, &data, pdMS_TO_TICKS(50));
        if (err == errQUEUE_FULL) {
            xQueueReset(Queue_UartHandle);
        }
        osDelay(2000);
    }
  /* USER CODE END AppTask_Scan */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

