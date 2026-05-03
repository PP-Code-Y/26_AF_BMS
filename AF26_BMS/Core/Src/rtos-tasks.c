/*
 * rtos-tasks.c
 * FreeRTOS 任务函数 —— 从 os-user.c 提取并适配
 */

#include "rtos-tasks.h"
#include "data-user.h"
#include "adc-user.h"
#include "can-user.h"
#include "daisy-user.h"
#include "relay-user.h"
#include "state-user.h"
#include "ltc681x-user.h"

/* ---- 从 os-user.c 迁移的全局变量 ---- */
vu8 Hall_Count        = 0;
vu8 Precharge_Count   = 0;
vu8 Balance_flag      = 0;
vu8 Trigger_True      = 0;

/* ---- 从 os-user.c 迁移的辅助函数 ---- */

/* 高压异常判断：累积总压与霍尔总压相差过大则报故障 */
static void Vol_deviance(void)
{
    static vu8 Vol_deverror = 0;
    vu16 Delta = 0;
    u8 precent;

    if (AF.State.TotalVoltage > AF.State.TotalVoltage_cal) {
        Delta = AF.State.TotalVoltage - AF.State.TotalVoltage_cal;
        precent = 100.0f * (Delta / AF.State.TotalVoltage);
    } else {
        Delta = AF.State.TotalVoltage_cal - AF.State.TotalVoltage;
        precent = 100.0f * (Delta / AF.State.TotalVoltage_cal);
    }

    if (precent > AF.Threshold.Vol_Error_LV4)
        Vol_deverror++;
    else
        Vol_deverror = 0;

    if (Vol_deverror > 2) {
        if (precent > AF.Threshold.Vol_Error_LV1) {
            AF.Alarm.Vol_Error = 1;
            if ((AF.Alarm.error_mute & Vol_Error_mute) == 0)
                Error();
        } else if (precent > AF.Threshold.Vol_Error_LV2)
            AF.Alarm.Vol_Error = 2;
        else if (precent > AF.Threshold.Vol_Error_LV3)
            AF.Alarm.Vol_Error = 3;
        else if (precent > AF.Threshold.Vol_Error_LV4)
            AF.Alarm.Vol_Error = 4;
    }
}

/* 充放电过流判断 */
static void Current_detect(void)
{
    vs16 temp_cur = AF.State.TotalCurrent / 100;
    if (temp_cur < 0) temp_cur = (-1) * temp_cur;

    if (AF.State.BMS_State == BMS_RUN) {
        if (temp_cur > AF.Threshold.StaticDischarge_OC_LV1) {
            AF.Alarm.StaticDischarge_OC = 1;
            if (!(AF.Alarm.error_mute & StaticDischarge_OC_mute)) { Error(); return; }
        } else if (temp_cur > AF.Threshold.StaticDischarge_OC_LV2) {
            AF.Alarm.StaticDischarge_OC = 2;
            if (!(AF.Alarm.error_mute & StaticDischarge_OC_mute)) { Error(); return; }
        } else if (temp_cur > AF.Threshold.StaticDischarge_OC_LV3) {
            AF.Alarm.StaticDischarge_OC = 3;
            if (!(AF.Alarm.error_mute & StaticDischarge_OC_mute)) { Error(); return; }
        } else if (temp_cur > AF.Threshold.StaticDischarge_OC_LV4) {
            AF.Alarm.StaticDischarge_OC = 4;
            if (!(AF.Alarm.error_mute & StaticDischarge_OC_mute)) { Error(); return; }
        }
    } else if (AF.State.BMS_State == BMS_CHARGE) {
        if (temp_cur > AF.Threshold.StaticCharge_OC_LV1) {
            AF.Alarm.StaticCharge_OC = 1;
            if (!(AF.Alarm.error_mute & StaticCharge_OC_mute)) { Error(); return; }
        } else if (temp_cur > AF.Threshold.StaticCharge_OC_LV2)
            AF.Alarm.StaticCharge_OC = 2;
        else if (temp_cur > AF.Threshold.StaticCharge_OC_LV3)
            AF.Alarm.StaticCharge_OC = 3;
        else if (temp_cur > AF.Threshold.StaticCharge_OC_LV4)
            AF.Alarm.StaticCharge_OC = 4;
    }
}

/* 风扇启停判断 */
static void Fans_control(void)
{
    if (((AF.Cell.MaxTemp > AF.Threshold.Fans_Start_OT) ||
         ((AF.Cell.MaxTemp - AF.Cell.MinTemp) > AF.Threshold.Fans_Start_ODT)) &&
        (AF.State.BMS_State != BMS_Manual_MODE)) {
        Fans_ON();
    } else if (((AF.Cell.MaxTemp < AF.Threshold.Fans_End_OT) &&
                ((AF.Cell.MaxTemp - AF.Cell.MinTemp) < AF.Threshold.Fans_End_ODT)) &&
               (AF.State.BMS_State != BMS_Manual_MODE)) {
        Fans_OFF();
    }
}

/* ---- FreeRTOS 任务函数 ---- */

/* 状态机任务 — 50ms 周期，最高优先级 */
void vStateMachineTask(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;) {
        xSemaphoreTakeRecursive(AFMutexHandle, portMAX_DELAY);
        BMS_StateMachine(NULL);
        xSemaphoreGiveRecursive(AFMutexHandle);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(50));
    }
}

/* 预充判断任务 — 500ms 周期，初始挂起，由 BMS_Standby 唤醒 */
void vPrechargeTask(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;) {
        xSemaphoreTakeRecursive(AFMutexHandle, portMAX_DELAY);

        if (AF.State.BMS_State == BMS_PRECHARGE) {
            AF.State.TotalVoltage = TS_Voltage();
            AF.State.PrechargeVoltage = PRE_Voltage();
            Precharge_Count++;

            if (AF.Alarm.error_mute & Precharge_Fail_mute) {
                if (Precharge_Count >= (6 * 2)) {
                    if ((100.0 * AF.State.PrechargeVoltage / AF.State.TotalVoltage) > 90 &&
                        AF.State.PrechargeVoltage > 5000) {
                        if (AF.State.Charge_flag) {
                            for (u8 i = 0; i < 100; i++) AIRP_ON();
                            for (u8 i = 0; i < 100; i++) AIRN_ON();
                            for (u8 i = 0; i < 100; i++) PrechargeAIR_OFF();
                            HAL_Delay(100);
                            for (u8 i = 0; i < 100; i++) AIRP_ON();
                            for (u8 i = 0; i < 100; i++) AIRN_ON();
                            if (Charge_detect() && (AF.Alarm.Chargemachine_Error == 0))
                                AF.State.BMS_State = BMS_CHARGE;
                        } else {
                            for (u8 i = 0; i < 100; i++) AIRP_ON();
                            for (u8 i = 0; i < 100; i++) AIRN_ON();
                            for (u8 i = 0; i < 100; i++) PrechargeAIR_OFF();
                            HAL_Delay(100);
                            for (u8 i = 0; i < 100; i++) AIRP_ON();
                            for (u8 i = 0; i < 100; i++) AIRN_ON();
                            if (Run_detect())
                                AF.State.BMS_State = BMS_RUN;
                        }
                        Precharge_Count = 0;
                    } else {
                        AF.Alarm.Precharge_Fail = 1;
                        AF.State.BMS_State = BMS_ERROR;
                        Precharge_Count = 0;
                    }
                }
            } else if ((100.0 * AF.State.PrechargeVoltage / AF.State.TotalVoltage) > 95 &&
                       AF.State.PrechargeVoltage > 5000) {
                if (Precharge_Count >= 8) {
                    if (AF.State.Charge_flag) {
                        for (u8 i = 0; i < 100; i++) { AIRP_ON(); AIRN_ON(); PrechargeAIR_OFF(); }
                        HAL_Delay(100);
                        for (u8 i = 0; i < 100; i++) AIRP_ON();
                        for (u8 i = 0; i < 100; i++) AIRN_ON();
                        for (u8 i = 0; i < 100; i++) PrechargeAIR_OFF();
                        HAL_Delay(100);
                        for (u8 i = 0; i < 100; i++) AIRP_ON();
                        for (u8 i = 0; i < 100; i++) AIRN_ON();
                        if (Charge_detect() && (AF.Alarm.Chargemachine_Error == 0))
                            AF.State.BMS_State = BMS_CHARGE;
                    } else {
                        for (u8 i = 0; i < 100; i++) { AIRP_ON(); AIRN_ON(); PrechargeAIR_OFF(); }
                        HAL_Delay(100);
                        for (u8 i = 0; i < 100; i++) AIRP_ON();
                        for (u8 i = 0; i < 100; i++) AIRN_ON();
                        for (u8 i = 0; i < 100; i++) PrechargeAIR_OFF();
                        HAL_Delay(100);
                        for (u8 i = 0; i < 100; i++) AIRP_ON();
                        for (u8 i = 0; i < 100; i++) AIRN_ON();
                        if (Run_detect())
                            AF.State.BMS_State = BMS_RUN;
                    }
                    Precharge_Count = 0;
                }
            } else {
                if ((Precharge_Count >= (10 * 2)) && (AF.State.Charge_flag == 0)) {
                    AF.Alarm.Precharge_Fail = 1;
                    if (!(AF.Alarm.error_mute & Precharge_Fail_mute)) Error();
                    Precharge_Count = 0;
                } else if ((Precharge_Count >= 40) && (AF.State.Charge_flag == 1)) {
                    AF.Alarm.Precharge_Fail = 1;
                    if (!(AF.Alarm.error_mute & Precharge_Fail_mute)) Error();
                    Precharge_Count = 0;
                }
            }
        }

        xSemaphoreGiveRecursive(AFMutexHandle);

        if (AF.State.BMS_State != BMS_PRECHARGE) {
            vTaskSuspend(NULL);
        }
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(500));
    }
}

/* 充电 CAN 发送任务 — 1000ms 周期 */
void vChargeIngTask(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;) {
        xSemaphoreTakeRecursive(AFMutexHandle, portMAX_DELAY);
        if (AF.State.BMS_State == BMS_CHARGE)
            Can_Send_Charge(ENABLE);
        else if (AF.State.BMS_State == BMS_CHARGEDONE)
            Can_Send_Charge(DISABLE);
        else if ((AF.State.BMS_State == BMS_ERROR) && (AF.State.Charge_flag == 1))
            Can_Send_Charge(DISABLE);
        xSemaphoreGiveRecursive(AFMutexHandle);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(1000));
    }
}

/* 状态更新任务 — 50ms 周期：总压/预充电压采集 + 继电器状态 + 高压异常 + 过流检测 */
void vStateUpgradeTask(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;) {
        xSemaphoreTakeRecursive(AFMutexHandle, portMAX_DELAY);
        AF.State.TotalVoltage = TS_Voltage();
        AF.State.PrechargeVoltage = PRE_Voltage();
        AF.Relay.AIRP_State = AIRP_State();
        AF.Relay.AIRN_State = AIRN_State();
        AF.Relay.PrechargeAIR_State = PREAIR_State();
        Vol_deviance();
        Current_detect();
        xSemaphoreGiveRecursive(AFMutexHandle);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(50));
    }
}

/* 从控采集任务 — 200ms 周期：电压 + 温度 + 开路检测 + 温度断线检测 */
void vSlaveMeasureTask(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;) {
        xSemaphoreTake(SPI1MutexHandle, portMAX_DELAY);
        wakeup_sleep(Total_ic);
        DaisyVol();
        DaisyTem();
        xSemaphoreGive(SPI1MutexHandle);

        xSemaphoreTakeRecursive(AFMutexHandle, portMAX_DELAY);
        Openwire_check(&AF, Total_ic, n_Cell, Module);
        save_Openwire_Temp(&AF, Total_ic, n_Cell, Module);
        xSemaphoreGiveRecursive(AFMutexHandle);

        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(200));
    }
}

/* CAN 数据发送任务 — 100ms 周期 */
void vCanSendTask(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;) {
        xSemaphoreTakeRecursive(AFMutexHandle, portMAX_DELAY);
        if (AF.State.Charge_flag)
            Can_Send_Data(DISABLE, ENABLE);
        else
            Can_Send_Data(ENABLE, ENABLE);
        xSemaphoreGiveRecursive(AFMutexHandle);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(100));
    }
}

/* 霍尔电流超时检测任务 — 100ms 周期 */
void vHallTimeoutTask(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;) {
        xSemaphoreTakeRecursive(AFMutexHandle, portMAX_DELAY);
        Hall_Count++;
        if (Hall_Count > 2) {
            AF.Alarm.Hall_Openwires = 1;
            if (!(AF.Alarm.error_mute & Hall_Openwires_mute)) Error();
        } else if (Hall_Count > AF.Threshold.Hall_Openwires_LV2)
            AF.Alarm.Hall_Openwires = 2;
        else if (Hall_Count > AF.Threshold.Hall_Openwires_LV3)
            AF.Alarm.Hall_Openwires = 3;
        else if (Hall_Count > AF.Threshold.Hall_Openwires_LV4)
            AF.Alarm.Hall_Openwires = 4;
        xSemaphoreGiveRecursive(AFMutexHandle);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(100));
    }
}

/* IMD 绝缘检测任务 — 500ms 周期 */
void vIMDDetectTask(void *pvParameters)
{
    static u8 first_in = 1;
    static u8 delay_sec = 0;
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;) {
        xSemaphoreTakeRecursive(AFMutexHandle, portMAX_DELAY);
        if (delay_sec >= 6) {
            if (IMD_State() && first_in) {
                HAL_Delay(5);
                if (IMD_State()) {
                    AF.Alarm.IMD_Error = 1;
                    first_in = 0;
                    if ((AF.Alarm.error_mute & IMD_Error_mute) == 0) Error();
                } else {
                    first_in = 1;
                }
            }
            if (IMD_State() == 0) AF.Alarm.IMD_Error = 0;
        } else {
            delay_sec++;
        }
        xSemaphoreGiveRecursive(AFMutexHandle);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(500));
    }
}

/* 被动均衡控制任务 — 1000ms 周期 */
void vSlaveBalanceTask(void *pvParameters)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    for (;;) {
        xSemaphoreTake(SPI1MutexHandle, portMAX_DELAY);
        xSemaphoreTakeRecursive(AFMutexHandle, portMAX_DELAY);
        Balance();
        xSemaphoreGiveRecursive(AFMutexHandle);
        xSemaphoreGive(SPI1MutexHandle);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(1000));
    }
}

/* CAN1 消息处理任务 — 事件驱动，从队列接收内部CAN消息并处理 */
void vCan1ProcessTask(void *pvParameters)
{
    Can1Msg_t msg;
    for (;;) {
        if (xQueueReceive(Can1RxQueueHandle, &msg, portMAX_DELAY) == pdPASS) {
            xSemaphoreTakeRecursive(AFMutexHandle, portMAX_DELAY);

            switch (msg.StdId) {
            case 0x101: { /* 阈值恢复默认值 */
                AF.State.Init_flag = 0;
                Flash_Write_Init_Flag();
                Threshold_Update();
                Can_Send_Package((u8 *)&AF.Threshold, CAN_ID_THRESHOLD, CAN_PL_THRESHOLD, ENABLE, DISABLE);
                break;
            }
            case 0x132: { /* BDU更改错误位屏蔽 */
                AF.Alarm.error_mute = msg.Data[0] + (msg.Data[1] << 8) +
                                       (msg.Data[2] << 16) + (msg.Data[3] << 24);
                Flash_Write_Errormute();
                break;
            }
            case 0x140: case 0x141: case 0x142: case 0x143:
            case 0x144: case 0x145: case 0x146: case 0x147:
            case 0x148: case 0x149: case 0x14A: case 0x14B:
            case 0x14C: case 0x14D: { /* BDU修改阈值 (0x140-0x14D, 共14组) */
                static vu8 *temp_threshold = (vu8 *)&AF.Threshold;
                static vu16 threshold_id = 0x140;
                if (msg.StdId != threshold_id) {
                    threshold_id = 0x140;
                    temp_threshold = (vu8 *)&AF.Threshold;
                }
                for (u8 i = 0; i < 8; i++) {
                    *temp_threshold = msg.Data[i];
                    temp_threshold++;
                }
                threshold_id++;
                if (threshold_id > 0x14D) {
                    threshold_id = 0x140;
                    temp_threshold = (vu8 *)&AF.Threshold;
                    AF.State.Init_flag = 1;
                    Flash_SE(Flash_Sec_Init_Flag);
                    Flash_Write((u8 *)&AF.State.Init_flag, Flash_Addr_Init_Flag,
                                sizeof(AF.State.Init_flag) / sizeof(vu8));
                    Flash_Write_Threshold();
                }
                break;
            }
            case 0x14E: /* 发送阈值数据 */
                Can_Send_Package((u8 *)&AF.Threshold, CAN_ID_THRESHOLD, CAN_PL_THRESHOLD, ENABLE, DISABLE);
                break;
            case 0x150: { /* 进入工装模式 */
                AF.Tooling.AIRP_Ctrl = msg.Data[0];
                AF.Tooling.AIRN_Ctrl = msg.Data[1];
                AF.Tooling.PrechargeAIR_Ctrl = msg.Data[2];
                AF.Tooling.Error_Ctrl = msg.Data[3];
                AF.Tooling.Fans_Ctrl = msg.Data[4];
                AF.Tooling.Manual_Enable = msg.Data[5];
                AF.Tooling.Active_onHV = msg.Data[6];
                AF.State.BMS_State = BMS_Manual_MODE;
                break;
            }
            case 0x151: { /* 充电参数恢复默认 */
                vu8 temp_charge[8] = {0};
                AF.charge.ChargeVol_tx = 6000;
                AF.charge.ChargeCur_tx = 30;
                temp_charge[0] = (AF.charge.ChargeVol_tx & 0xFF);
                temp_charge[1] = (AF.charge.ChargeVol_tx >> 8);
                temp_charge[2] = (AF.charge.ChargeCur_tx & 0xFF);
                temp_charge[3] = (AF.charge.ChargeCur_tx >> 8);
                Can_Send_Package((u8 *)&temp_charge, CAN_ID_CHARGE_PARA, CAN_PL_CHARGE_PARA, ENABLE, DISABLE);
                break;
            }
            case 0x152: /* 写入充电参数 */
                AF.charge.ChargeVol_tx = msg.Data[0] + (msg.Data[1] << 8);
                AF.charge.ChargeCur_tx = msg.Data[2] + (msg.Data[3] << 8);
                break;
            case 0x153: { /* 更新充电参数 */
                vu8 temp_charge[8] = {0};
                temp_charge[0] = (AF.charge.ChargeVol_tx & 0xFF);
                temp_charge[1] = (AF.charge.ChargeVol_tx >> 8);
                temp_charge[2] = (AF.charge.ChargeCur_tx & 0xFF);
                temp_charge[3] = (AF.charge.ChargeCur_tx >> 8);
                Can_Send_Package((u8 *)&temp_charge, CAN_ID_CHARGE_PARA, CAN_PL_CHARGE_PARA, ENABLE, DISABLE);
                break;
            }
            case 0x154: /* 清除故障位 */
                for (u8 i = 4; i < 22; i++) *((vu8 *)&AF.Alarm + i) = 0;
                break;
            case 0x155: /* 开启均衡 */
                Balance_flag = 1;
                break;
            case 0x156: /* 关闭均衡 */
                Balance_flag = 0;
                break;
            case 0x03c2: { /* 霍尔电流CAN数据 */
                if ((msg.Data[0] << 24) + (msg.Data[1] << 16) + (msg.Data[2] << 8) + msg.Data[3] == 0xffff) {
                    AF.Alarm.Hall_Error = 1;
                } else {
                    AF.State.TotalCurrent = (msg.Data[0] << 24) + (msg.Data[1] << 16) +
                                             (msg.Data[2] << 8) + msg.Data[3] - 0x80000000;
                    Hall_Count = 0;
                    if (AF.State.BMS_State == BMS_RUN || AF.State.BMS_State == BMS_CHARGE)
                        CalcSOC();
                }
                break;
            }
            default:
                break;
            }

            xSemaphoreGiveRecursive(AFMutexHandle);
        }
    }
}

/* CAN2 消息处理任务 — 事件驱动，处理充电机CAN消息 */
void vCan2ProcessTask(void *pvParameters)
{
    Can2Msg_t msg;
    static u8 ChargeCan_count = 0;

    for (;;) {
        if (xQueueReceive(Can2RxQueueHandle, &msg, portMAX_DELAY) == pdPASS) {
            xSemaphoreTakeRecursive(AFMutexHandle, portMAX_DELAY);

            if (msg.ExtId == 0x18FF50E5) {
                AF.charge.ChargeVol_rx = (msg.Data[0] << 8) + msg.Data[1];
                AF.charge.ChargeCur_rx = (msg.Data[2] << 8) + msg.Data[3];
                AF.charge.ChargeStatus_rx = msg.Data[4];
                AF.State.Charge_flag = 1;

                if (ChargeCan_count <= 20)
                    ChargeCan_count++;

                if (AF.charge.ChargeStatus_rx == 0x10) {
                    /* 充电机无错误 */
                } else if (AF.charge.ChargeStatus_rx == 0x00) {
                    /* 正常充电中 */
                } else if (ChargeCan_count >= 20) {
                    AF.Alarm.Chargemachine_Error = 1;
                    if ((AF.Alarm.error_mute & Chargemachine_Error_mute) == 0)
                        Error();
                }
                ChargeMachine_Count = 0;
            }

            xSemaphoreGiveRecursive(AFMutexHandle);
        }
    }
}
