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
/* Definitions for Task_Uart1 */
osThreadId_t Task_Uart1Handle;
const osThreadAttr_t Task_Uart1_attributes = {
        .name = "Task_Uart1",
        .stack_size = 256 * 4,
        .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Timer_Uart */
osTimerId_t Timer_UartHandle;
const osTimerAttr_t Timer_Uart_attributes = {
        .name = "Timer_Uart"
};
/* Definitions for Timer_Uart2 */
osTimerId_t Timer_Uart2Handle;
const osTimerAttr_t Timer_Uart2_attributes = {
        .name = "Timer_Uart2"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void Start_Task_Uart1(void *argument);

void Timer_Uart_Callback(void *argument);

void Timer_Uart2_Callback(void *argument);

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

    /* Create the timer(s) */
    /* creation of Timer_Uart */
    Timer_UartHandle = osTimerNew(Timer_Uart_Callback, osTimerPeriodic, NULL, &Timer_Uart_attributes);

    /* creation of Timer_Uart2 */
    Timer_Uart2Handle = osTimerNew(Timer_Uart2_Callback, osTimerOnce, NULL, &Timer_Uart2_attributes);

    /* USER CODE BEGIN RTOS_TIMERS */
    /* start timers, add new ones, ... */
    /* USER CODE END RTOS_TIMERS */

    /* USER CODE BEGIN RTOS_QUEUES */
    /* add queues, ... */
    /* USER CODE END RTOS_QUEUES */

    /* Create the thread(s) */
    /* creation of Task_Uart1 */
    Task_Uart1Handle = osThreadNew(Start_Task_Uart1, NULL, &Task_Uart1_attributes);

    /* USER CODE BEGIN RTOS_THREADS */
    /* add threads, ... */
    /* USER CODE END RTOS_THREADS */

    /* USER CODE BEGIN RTOS_EVENTS */
    /* add events, ... */
    /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_Start_Task_Uart1 */
/**
  * @brief  Function implementing the Task_Uart1 thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_Start_Task_Uart1 */
void Start_Task_Uart1(void *argument) {
    /* USER CODE BEGIN Start_Task_Uart1 */
    xTimerChangePeriod(Timer_UartHandle, pdMS_TO_TICKS(1000), portMAX_DELAY);
    xTimerChangePeriod(Timer_Uart2Handle, pdMS_TO_TICKS(5000), portMAX_DELAY);
    char str[] = "Task_Uart1 is running\r\n";
    HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
    xTimerStart(Timer_UartHandle, portMAX_DELAY);
    xTimerStart(Timer_Uart2Handle, portMAX_DELAY);
    TickType_t xLastWakeTime = xTaskGetTickCount();
    /* Infinite loop */
    for (;;) {
        if (xTimerIsTimerActive(Timer_Uart2Handle) == pdFALSE) {
            HAL_UART_Transmit(&huart1, (uint8_t*)"Timer_Uart2 is not active\r\n", strlen("Timer_Uart2 is not active\r\n"), 1000);
            xTimerReset(Timer_Uart2Handle, portMAX_DELAY);
        }
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(1000));
//        osDelay(1);
    }
    /* USER CODE END Start_Task_Uart1 */
}

/* Timer_Uart_Callback function */
void Timer_Uart_Callback(void *argument) {
    /* USER CODE BEGIN Timer_Uart_Callback */
    HAL_UART_Transmit(&huart1, (uint8_t*)"Timer_Uart is triggered\r\n", strlen("Timer_Uart is triggered\r\n"), 1000);
    /* USER CODE END Timer_Uart_Callback */
}

/* Timer_Uart2_Callback function */
void Timer_Uart2_Callback(void *argument) {
    /* USER CODE BEGIN Timer_Uart2_Callback */
    HAL_UART_Transmit(&huart1, (uint8_t*)"Timer_Uart2 is triggered\r\n", strlen("Timer_Uart2 is triggered\r\n"), 1000);
    /* USER CODE END Timer_Uart2_Callback */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

