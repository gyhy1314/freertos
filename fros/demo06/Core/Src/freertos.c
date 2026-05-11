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
/* Definitions for Task_UART1 */
osThreadId_t Task_UART1Handle;
const osThreadAttr_t Task_UART1_attributes = {
  .name = "Task_UART1",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Task_UART2 */
osThreadId_t Task_UART2Handle;
const osThreadAttr_t Task_UART2_attributes = {
  .name = "Task_UART2",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityLow,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void App_Task_UART1(void *argument);
void App_Task_UART2(void *argument);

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
  /* creation of Task_UART1 */
  Task_UART1Handle = osThreadNew(App_Task_UART1, NULL, &Task_UART1_attributes);

  /* creation of Task_UART2 */
  Task_UART2Handle = osThreadNew(App_Task_UART2, NULL, &Task_UART2_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
    /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
    /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_App_Task_UART1 */
/**
  * @brief  Function implementing the Task_UART1 thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_App_Task_UART1 */
void App_Task_UART1(void *argument)
{
  /* USER CODE BEGIN App_Task_UART1 */
    TickType_t  xLastWakeTime = xTaskGetTickCount();
    uint8_t data = 0;
    char str[20];
    /* Infinite loop */
    for(;;)
    {
        data++;
        sprintf(str, "UART1: %d\r\n", data);
        HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
//    osDelay(1);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(1000));
    }
  /* USER CODE END App_Task_UART1 */
}

/* USER CODE BEGIN Header_App_Task_UART2 */
/**
* @brief Function implementing the Task_UART2 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_App_Task_UART2 */
void App_Task_UART2(void *argument)
{
  /* USER CODE BEGIN App_Task_UART2 */
    TickType_t  xLastWakeTime = xTaskGetTickCount();
    TaskHandle_t xHandle = Task_UART1Handle;
    TaskStatus_t xStatus;
    BaseType_t xAbortStatus = pdTRUE;
    eTaskState eState = eInvalid;
    vTaskGetInfo(xHandle, &xStatus, pdFALSE, eState);
    taskENTER_CRITICAL();
    char str[40];
    sprintf(str, "Task Name: %s\r\n", xStatus.pcTaskName);
    HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
    sprintf(str, "Task Number: %lu\r\n", xStatus.xTaskNumber);
    HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
    sprintf(str, "Task State: %d\r\n", xStatus.eCurrentState);
    HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
    sprintf(str, "Task Priority: %lu\r\n", xStatus.uxCurrentPriority);
    HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
    sprintf(str, "Task Stack High Water Mark: %hu\r\n", xStatus.usStackHighWaterMark);
    HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);

    HAL_UART_Transmit(&huart1, (uint8_t*)"\r\n", 2, 1000);

    xHandle = xTaskGetIdleTaskHandle();
    sprintf(str, "Idle Task Handle: %lu\r\n", uxTaskGetStackHighWaterMark(xHandle));
    HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
    sprintf(str, "Task_UART1Handle: %lu\r\n", uxTaskGetStackHighWaterMark(Task_UART1Handle));
    HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
    sprintf(str, "Task_UART2Handle: %lu\r\n", uxTaskGetStackHighWaterMark(Task_UART2Handle));
    HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);

    HAL_UART_Transmit(&huart1, (uint8_t*)"\r\n", 2, 1000);

    sprintf(str, "uxTaskGetNumberOfTasks(): %lu\r\n", uxTaskGetNumberOfTasks());
    HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);

    char c[300];
    vTaskList(c);
    HAL_UART_Transmit(&huart1, (uint8_t*)c, strlen(c), 1000);

    HAL_UART_Transmit(&huart1, (uint8_t*)"\r\n", 2, 1000);


    taskEXIT_CRITICAL();
    /* Infinite loop */
//    for(;;)
//    {
////        data++;
////        sprintf(str, "UART2: %d\r\n", data);
////        HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
////    osDelay(1);
//        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(500));
//    }
    vTaskDelete(NULL);
  /* USER CODE END App_Task_UART2 */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

