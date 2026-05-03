#ifndef RTOS_TASKS_H
#define RTOS_TASKS_H

#include "cmsis_os.h"

/* CAN1 消息类型（内部BDU，标准帧） */
typedef struct {
    uint32_t StdId;
    uint8_t  Data[8];
} Can1Msg_t;

/* CAN2 消息类型（充电机/整车，扩展帧） */
typedef struct {
    uint32_t ExtId;
    uint8_t  Data[8];
} Can2Msg_t;

/* ---- 同步对象 ---- */
extern osMutexId_t AFMutexHandle;       /* 递归互斥量 - 保护 BMS AF 全局结构体 */
extern osMutexId_t SPI1MutexHandle;     /* 互斥量 - 保护 SPI1 (LTC6813 菊花链) */
extern osMutexId_t SPI3MutexHandle;     /* 互斥量 - 保护 SPI3 (外部 Flash) */
extern osMessageQueueId_t Can1RxQueueHandle; /* CAN1 接收队列 (长度32) */
extern osMessageQueueId_t Can2RxQueueHandle; /* CAN2 接收队列 (长度16) */

/* ---- 任务句柄（需要动态操作的）---- */
extern osThreadId_t PrechargeHandle;

/* ---- 任务函数声明 ---- */
void vStateMachineTask(void *pvParameters);
void vPrechargeTask(void *pvParameters);
void vStateUpgradeTask(void *pvParameters);
void vCan1ProcessTask(void *pvParameters);
void vCan2ProcessTask(void *pvParameters);
void vChargeIngTask(void *pvParameters);
void vSlaveMeasureTask(void *pvParameters);
void vCanSendTask(void *pvParameters);
void vHallTimeoutTask(void *pvParameters);
void vIMDDetectTask(void *pvParameters);
void vSlaveBalanceTask(void *pvParameters);

#endif /* RTOS_TASKS_H */
