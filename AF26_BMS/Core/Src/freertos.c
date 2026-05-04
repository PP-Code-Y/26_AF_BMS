/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityLow,
};
/* Definitions for Precharge */
osThreadId_t PrechargeHandle;
const osThreadAttr_t Precharge_attributes = {
  .name = "Precharge",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal7,
};
/* Definitions for StateUpgrade */
osThreadId_t StateUpgradeHandle;
const osThreadAttr_t StateUpgrade_attributes = {
  .name = "StateUpgrade",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal1,
};
/* Definitions for Can1Process */
osThreadId_t Can1ProcessHandle;
const osThreadAttr_t Can1Process_attributes = {
  .name = "Can1Process",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for Can2Process */
osThreadId_t Can2ProcessHandle;
const osThreadAttr_t Can2Process_attributes = {
  .name = "Can2Process",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for ChargeIng */
osThreadId_t ChargeIngHandle;
const osThreadAttr_t ChargeIng_attributes = {
  .name = "ChargeIng",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal7,
};
/* Definitions for SlaveMeasure */
osThreadId_t SlaveMeasureHandle;
const osThreadAttr_t SlaveMeasure_attributes = {
  .name = "SlaveMeasure",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal3,
};
/* Definitions for CanSend */
osThreadId_t CanSendHandle;
const osThreadAttr_t CanSend_attributes = {
  .name = "CanSend",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for HallTimeout */
osThreadId_t HallTimeoutHandle;
const osThreadAttr_t HallTimeout_attributes = {
  .name = "HallTimeout",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal1,
};
/* Definitions for IMDDetect */
osThreadId_t IMDDetectHandle;
const osThreadAttr_t IMDDetect_attributes = {
  .name = "IMDDetect",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal1,
};
/* Definitions for SlaveBalance */
osThreadId_t SlaveBalanceHandle;
const osThreadAttr_t SlaveBalance_attributes = {
  .name = "SlaveBalance",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityBelowNormal1,
};
/* Definitions for StateMachine */
osThreadId_t StateMachineHandle;
const osThreadAttr_t StateMachine_attributes = {
  .name = "StateMachine",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityHigh,
};
/* Definitions for Can1RxQueue */
osMessageQueueId_t Can1RxQueueHandle;
const osMessageQueueAttr_t Can1RxQueue_attributes = {
  .name = "Can1RxQueue"
};
/* Definitions for Can2RxQueue */
osMessageQueueId_t Can2RxQueueHandle;
const osMessageQueueAttr_t Can2RxQueue_attributes = {
  .name = "Can2RxQueue"
};
/* Definitions for SPI1Mutex */
osMutexId_t SPI1MutexHandle;
const osMutexAttr_t SPI1Mutex_attributes = {
  .name = "SPI1Mutex"
};
/* Definitions for SPI3Mutex */
osMutexId_t SPI3MutexHandle;
const osMutexAttr_t SPI3Mutex_attributes = {
  .name = "SPI3Mutex"
};
/* Definitions for AFMutex */
osMutexId_t AFMutexHandle;
const osMutexAttr_t AFMutex_attributes = {
  .name = "AFMutex",
  .attr_bits = osMutexRecursive,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void vdefaultTask(void *argument);
extern void vPrechargeTask(void *argument);
extern void vStateUpgradeTask(void *argument);
extern void vCan1ProcessTask(void *argument);
extern void vCan2ProcessTask(void *argument);
extern void vChargeIngTask(void *argument);
extern void vSlaveMeasureTask(void *argument);
extern void vCanSendTask(void *argument);
extern void vHallTimeoutTask(void *argument);
extern void vIMDDetectTask(void *argument);
extern void vSlaveBalanceTask(void *argument);
extern void vStateMachineTask(void *argument);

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
  /* creation of SPI1Mutex */
  SPI1MutexHandle = osMutexNew(&SPI1Mutex_attributes);

  /* creation of SPI3Mutex */
  SPI3MutexHandle = osMutexNew(&SPI3Mutex_attributes);

  /* Create the recursive mutex(es) */
  /* creation of AFMutex */
  AFMutexHandle = osMutexNew(&AFMutex_attributes);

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
  /* creation of Can1RxQueue */
  Can1RxQueueHandle = osMessageQueueNew (32, 12, &Can1RxQueue_attributes);

  /* creation of Can2RxQueue */
  Can2RxQueueHandle = osMessageQueueNew (16, 12, &Can2RxQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(vdefaultTask, NULL, &defaultTask_attributes);

  /* creation of Precharge */
  PrechargeHandle = osThreadNew(vPrechargeTask, NULL, &Precharge_attributes);

  /* creation of StateUpgrade */
  StateUpgradeHandle = osThreadNew(vStateUpgradeTask, NULL, &StateUpgrade_attributes);

  /* creation of Can1Process */
  Can1ProcessHandle = osThreadNew(vCan1ProcessTask, NULL, &Can1Process_attributes);

  /* creation of Can2Process */
  Can2ProcessHandle = osThreadNew(vCan2ProcessTask, NULL, &Can2Process_attributes);

  /* creation of ChargeIng */
  ChargeIngHandle = osThreadNew(vChargeIngTask, NULL, &ChargeIng_attributes);

  /* creation of SlaveMeasure */
  SlaveMeasureHandle = osThreadNew(vSlaveMeasureTask, NULL, &SlaveMeasure_attributes);

  /* creation of CanSend */
  CanSendHandle = osThreadNew(vCanSendTask, NULL, &CanSend_attributes);

  /* creation of HallTimeout */
  HallTimeoutHandle = osThreadNew(vHallTimeoutTask, NULL, &HallTimeout_attributes);

  /* creation of IMDDetect */
  IMDDetectHandle = osThreadNew(vIMDDetectTask, NULL, &IMDDetect_attributes);

  /* creation of SlaveBalance */
  SlaveBalanceHandle = osThreadNew(vSlaveBalanceTask, NULL, &SlaveBalance_attributes);

  /* creation of StateMachine */
  StateMachineHandle = osThreadNew(vStateMachineTask, NULL, &StateMachine_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  osThreadSuspend(PrechargeHandle);           /* 预充任务初始挂起，点火后由 BMS_Standby 唤醒 */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_vdefaultTask */
/**
  * @brief  Function implementing the defaultTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_vdefaultTask */
void vdefaultTask(void *argument)
{
  /* USER CODE BEGIN vdefaultTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END vdefaultTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

