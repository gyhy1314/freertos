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
/* Definitions for Task_Uart */
osThreadId_t Task_UartHandle;
const osThreadAttr_t Task_Uart_attributes = {
        .name = "Task_Uart",
        .stack_size = 256 * 4,
        .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Task_Add */
osThreadId_t Task_AddHandle;
const osThreadAttr_t Task_Add_attributes = {
        .name = "Task_Add",
        .stack_size = 256 * 4,
        .priority = (osPriority_t) osPriorityHigh,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

_Noreturn void App_Task_Uart(void *argument);

_Noreturn void App_Task_Add(void *argument);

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
    /* creation of Task_Uart */
    Task_UartHandle = osThreadNew(App_Task_Uart, NULL, &Task_Uart_attributes);

    /* creation of Task_Add */
    Task_AddHandle = osThreadNew(App_Task_Add, NULL, &Task_Add_attributes);

    /* USER CODE BEGIN RTOS_THREADS */
    /* add threads, ... */
    /* USER CODE END RTOS_THREADS */

    /* USER CODE BEGIN RTOS_EVENTS */
    /* add events, ... */
    /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_App_Task_Uart */
/**
  * @brief  Function implementing the Task_Uart thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_App_Task_Uart */
_Noreturn void App_Task_Uart(void *argument) {
    /* USER CODE BEGIN App_Task_Uart */
    TickType_t xLastWakeTime = xTaskGetTickCount();
    uint32_t ulBitsToClearOnEntry = 0x00000000;
    uint32_t ulBitsToClearOnExit = 0xFFFFFFFF;
    uint32_t num = 0;
    char str[100];
    /* Infinite loop */
    for (;;) {
        if (xTaskNotifyWait(ulBitsToClearOnEntry, ulBitsToClearOnExit, &num, portMAX_DELAY) == pdPASS) {
            sprintf(str, "Task_Uart: %lu\r\n", num);
            HAL_UART_Transmit(&huart1, (uint8_t*)str, strlen(str), 1000);
        }

//        osDelay(1);
    }
    /* USER CODE END App_Task_Uart */
}

/* USER CODE BEGIN Header_App_Task_Add */
/**
* @brief Function implementing the Task_Add thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_App_Task_Add */
_Noreturn void App_Task_Add(void *argument) {
    /* USER CODE BEGIN App_Task_Add */
    TickType_t xLastWakeTime = xTaskGetTickCount();
    uint32_t num = 0;
    BaseType_t xStatus = pdFALSE;
    /* Infinite loop */
    for (;;) {
        num++;
        xTaskNotifyFromISR(Task_UartHandle, num, eSetValueWithOverwrite, &xStatus);
        portYIELD_FROM_ISR(&xStatus);
//        osDelay(1);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(100));
    }
    /* USER CODE END App_Task_Add */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

