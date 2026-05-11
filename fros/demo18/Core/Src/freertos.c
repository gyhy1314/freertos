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
#define MESSAGE_BUFFER_SIZE     100

#define MESSAGE_MAX_SIZE        100
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
MessageBufferHandle_t xMessageBuffer1;
/* USER CODE END Variables */
/* Definitions for Task_Uart2 */
osThreadId_t Task_Uart2Handle;
const osThreadAttr_t Task_Uart2_attributes = {
        .name = "Task_Uart2",
        .stack_size = 256 * 4,
        .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Task_Uart1 */
osThreadId_t Task_Uart1Handle;
const osThreadAttr_t Task_Uart1_attributes = {
        .name = "Task_Uart1",
        .stack_size = 256 * 4,
        .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

_Noreturn void Start_Task_Uart2(void *argument);

_Noreturn void Start_Task_Uart1(void *argument);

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
    /* creation of Task_Uart2 */
    Task_Uart2Handle = osThreadNew(Start_Task_Uart2, NULL, &Task_Uart2_attributes);

    /* creation of Task_Uart1 */
    Task_Uart1Handle = osThreadNew(Start_Task_Uart1, NULL, &Task_Uart1_attributes);

    /* USER CODE BEGIN RTOS_THREADS */
    /* add threads, ... */
    xMessageBuffer1 = xMessageBufferCreate(MESSAGE_BUFFER_SIZE);
    /* USER CODE END RTOS_THREADS */

    /* USER CODE BEGIN RTOS_EVENTS */
    /* add events, ... */
    /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_Start_Task_Uart2 */
/**
  * @brief  Function implementing the Task_Uart2 thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_Start_Task_Uart2 */
_Noreturn void Start_Task_Uart2(void *argument) {
    /* USER CODE BEGIN Start_Task_Uart2 */
    TickType_t xLastWakeTime = xTaskGetTickCount();
    char str[MESSAGE_MAX_SIZE];
    /* Infinite loop */
    for (;;) {
        uint16_t len = xMessageBufferReceive(xMessageBuffer1, str, MESSAGE_BUFFER_SIZE, portMAX_DELAY);
        HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);


//        osDelay(1);
    }
    /* USER CODE END Start_Task_Uart2 */
}

/* USER CODE BEGIN Header_Start_Task_Uart1 */
/**
* @brief Function implementing the Task_Uart1 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start_Task_Uart1 */
_Noreturn void Start_Task_Uart1(void *argument) {
    /* USER CODE BEGIN Start_Task_Uart1 */
    TickType_t xLastWakeTime = xTaskGetTickCount();
    uint8_t ucData = 0;
    char str[100];
    BaseType_t xStatus = pdFALSE;
    /* Infinite loop */
    for (;;) {
        ucData++;
        sprintf(str, "Task_Uart1: %d\r\n", ucData);
        if (xMessageBuffer1 != NULL) {
            uint16_t len = xMessageBufferSendFromISR(xMessageBuffer1, str, strlen(str) + 1, &xStatus);
//            sprintf(str, "Task_Uart1: len=%d\r\n", len);
//            HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
            portYIELD_FROM_ISR(xStatus);
        }
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(1000));
//        osDelay(1);
    }
    /* USER CODE END Start_Task_Uart1 */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

