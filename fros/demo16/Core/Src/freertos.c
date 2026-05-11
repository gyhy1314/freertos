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
/* Definitions for Task_Uart2 */
osThreadId_t Task_Uart2Handle;
const osThreadAttr_t Task_Uart2_attributes = {
        .name = "Task_Uart2",
        .stack_size = 256 * 4,
        .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

_Noreturn void App_Task_Uart1(void *argument);

_Noreturn void App_Task_Uart2(void *argument);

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
    /* creation of Task_Uart1 */
    Task_Uart1Handle = osThreadNew(App_Task_Uart1, NULL, &Task_Uart1_attributes);

    /* creation of Task_Uart2 */
    Task_Uart2Handle = osThreadNew(App_Task_Uart2, NULL, &Task_Uart2_attributes);

    /* USER CODE BEGIN RTOS_THREADS */
    /* add threads, ... */
    /* USER CODE END RTOS_THREADS */

    /* USER CODE BEGIN RTOS_EVENTS */
    /* add events, ... */
    /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_App_Task_Uart1 */
/**
  * @brief  Function implementing the Task_Uart1 thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_App_Task_Uart1 */
_Noreturn void App_Task_Uart1(void *argument) {
    /* USER CODE BEGIN App_Task_Uart1 */
    TickType_t xLastWakeTime = xTaskGetTickCount();
    BaseType_t xStatus = pdFALSE;
    char str[100];
    /* Infinite loop */
    for (;;) {
//        osDelay(1);
        uint32_t ulNotifiedValue = ulTaskNotifyTake(xStatus, portMAX_DELAY);
        sprintf(str, "Task_Uart1: ulNotifiedValue = %lu\r\n", ulNotifiedValue);
        HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(1000));
    }
    /* USER CODE END App_Task_Uart1 */
}

/* USER CODE BEGIN Header_App_Task_Uart2 */
/**
* @brief Function implementing the Task_Uart2 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_App_Task_Uart2 */
_Noreturn void App_Task_Uart2(void *argument) {
    /* USER CODE BEGIN App_Task_Uart2 */
    TickType_t xLastWakeTime = xTaskGetTickCount();
    BaseType_t xStatus = pdFALSE;
    /* Infinite loop */
    for (;;) {
//    osDelay(1);
        vTaskNotifyGiveFromISR(Task_Uart1Handle, &xStatus);
        portYIELD_FROM_ISR(xStatus);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(200));
    }
    /* USER CODE END App_Task_Uart2 */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

