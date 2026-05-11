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
#define UART1 (0X01 << 1)
#define UART2 (0X01 << 2)
#define UART (UART1 | UART2)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for Task_uart1 */
osThreadId_t Task_uart1Handle;
const osThreadAttr_t Task_uart1_attributes = {
  .name = "Task_uart1",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Task_uart2 */
osThreadId_t Task_uart2Handle;
const osThreadAttr_t Task_uart2_attributes = {
  .name = "Task_uart2",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for Task_Scankeys */
osThreadId_t Task_ScankeysHandle;
const osThreadAttr_t Task_Scankeys_attributes = {
  .name = "Task_Scankeys",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for eventgroup */
osEventFlagsId_t eventgroupHandle;
const osEventFlagsAttr_t eventgroup_attributes = {
  .name = "eventgroup"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

_Noreturn void Start_Task_uart1(void *argument);

_Noreturn void Start_Task_uart2(void *argument);
void Star_Task_Scankeys(void *argument);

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
  /* creation of Task_uart1 */
  Task_uart1Handle = osThreadNew(Start_Task_uart1, NULL, &Task_uart1_attributes);

  /* creation of Task_uart2 */
  Task_uart2Handle = osThreadNew(Start_Task_uart2, NULL, &Task_uart2_attributes);

  /* creation of Task_Scankeys */
  Task_ScankeysHandle = osThreadNew(Star_Task_Scankeys, NULL, &Task_Scankeys_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
    /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* Create the event(s) */
  /* creation of eventgroup */
  eventgroupHandle = osEventFlagsNew(&eventgroup_attributes);

  /* USER CODE BEGIN RTOS_EVENTS */
    /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_Start_Task_uart1 */
/**
  * @brief  Function implementing the Task_uart1 thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_Start_Task_uart1 */
_Noreturn void Start_Task_uart1(void *argument)
{
  /* USER CODE BEGIN Start_Task_uart1 */
    TickType_t xLastWakeTime = xTaskGetTickCount();
    /* Infinite loop */
    for (;;) {
//        xClearOnExit = pdFALSE;是不会清空标志位的；xWaitForAllBits = pdTRUE;是会等待所有位都被设置的；
        if (HAL_GPIO_ReadPin(key3_GPIO_Port, key3_Pin) == GPIO_PIN_SET) {
            vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(50));
            continue;
        }
        xEventGroupSync(eventgroupHandle, UART1, UART, portMAX_DELAY);
        while (1) {
            HAL_UART_Transmit(&huart1, (uint8_t *) "Task_uart1\r\n", strlen("Task_uart1\r\n"), 1000);
//        osDelay(1);
            vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(1000));
        }
    }
  /* USER CODE END Start_Task_uart1 */
}

/* USER CODE BEGIN Header_Start_Task_uart2 */
/**
* @brief Function implementing the Task_uart2 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Start_Task_uart2 */
_Noreturn void Start_Task_uart2(void *argument)
{
  /* USER CODE BEGIN Start_Task_uart2 */
    TickType_t xLastWakeTime = xTaskGetTickCount();
    /* Infinite loop */
    for (;;) {
//        xEventGroupWaitBits(eventgroupHandle, 0x01, pdFALSE, pdTRUE, portMAX_DELAY);
        if (HAL_GPIO_ReadPin(key2_GPIO_Port, key2_Pin) == GPIO_PIN_SET) {
            vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(50));
            continue;
        }
        xEventGroupSync(eventgroupHandle, UART2, UART, portMAX_DELAY);
        while (1) {
            HAL_UART_Transmit(&huart1, (uint8_t *) "Task_uart2\r\n", strlen("Task_uart2\r\n"), 1000);
//        osDelay(1);
            vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(1000));
        }
    }
  /* USER CODE END Start_Task_uart2 */
}

/* USER CODE BEGIN Header_Star_Task_Scankeys */
/**
* @brief Function implementing the Task_Scankeys thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_Star_Task_Scankeys */
void Star_Task_Scankeys(void *argument)
{
  /* USER CODE BEGIN Star_Task_Scankeys */
    TickType_t xLastWakeTime = xTaskGetTickCount();
    char str[100];
    /* Infinite loop */
    for (;;) {
//        sprintf(str, "Current event bits: 0x%02lx\r\n", xEventGroupGetBits(eventgroupHandle));
//        HAL_UART_Transmit(&huart1, (uint8_t *) str, strlen(str), 1000);
////    osDelay(1);
//        if (HAL_GPIO_ReadPin(key2_GPIO_Port, key2_Pin) == GPIO_PIN_RESET) {
//            HAL_UART_Transmit(&huart1, (uint8_t *) "Key2 pressed\r\n", strlen("Key2 pressed\r\n"), 1000);
//            xEventGroupSetBits(eventgroupHandle, 0x01);
//        }
//        if (HAL_GPIO_ReadPin(key3_GPIO_Port, key3_Pin) == GPIO_PIN_RESET) {
//            HAL_UART_Transmit(&huart1, (uint8_t *) "Key3 pressed\r\n", strlen("Key3 pressed\r\n"), 1000);
//            xEventGroupClearBits(eventgroupHandle, 0x01);
//        }
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(100));
    }
  /* USER CODE END Star_Task_Scankeys */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

