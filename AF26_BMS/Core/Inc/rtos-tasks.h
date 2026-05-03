#ifndef RTOS_TASKS_H
#define RTOS_TASKS_H

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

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
extern SemaphoreHandle_t xA03Mutex;   /* 递归互斥量 - 保护 BMS A03 全局结构体 */
extern SemaphoreHandle_t xSPI1Mutex;  /* 互斥量 - 保护 SPI1 (LTC6813 菊花链) */
extern SemaphoreHandle_t xSPI3Mutex;  /* 互斥量 - 保护 SPI3 (外部 Flash) */
extern QueueHandle_t     xCan1RxQueue; /* CAN1 接收队列 (长度32) */
extern QueueHandle_t     xCan2RxQueue; /* CAN2 接收队列 (长度16) */

/* ---- 任务句柄（需要动态操作的）---- */
extern TaskHandle_t hPrechargeTask;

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
