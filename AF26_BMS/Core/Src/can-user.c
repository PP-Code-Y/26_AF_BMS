/*
 * can.c
 *
 *  Created on: 2022年3月6日
 *      Author: BBBBB
 */

#include "can-user.h"
#include "rtos-tasks.h"
#include "state-user.h"
#include "relay-user.h"
#include "flash-user.h"

extern CAN_HandleTypeDef hcan1;
extern CAN_HandleTypeDef hcan2;
extern BMS AF;
vu8 charge_cur_count = 0; // 初值为0, 用于统计充电电流CAN数据发了多少次, 当单体电压充满后会清零

void can1_interal_config()
{
    HAL_StatusTypeDef HAL_Status;                   // 状态
    CAN_FilterTypeDef CAN_Filter;                   // 定义接受过滤器的结构体
    CAN_Filter.FilterBank = 0;                      // 第一个滤波器
    CAN_Filter.FilterMode = CAN_FILTERMODE_IDMASK;  // 过滤器模式选择，当下选择掩码模式
    CAN_Filter.FilterScale = CAN_FILTERSCALE_16BIT; // 开启16位掩码模式
    CAN_Filter.FilterIdHigh = 0xFFFF << 5;          // 电流传感器CAN信号
    CAN_Filter.FilterIdLow = 0x3c3 << 5;            // ID唯一, 必须筛出来
    CAN_Filter.FilterMaskIdHigh = 0;                // 对上位机发进来的先不进行滤波了，置1位为要求一致的位
    CAN_Filter.FilterMaskIdLow = 0;
    CAN_Filter.FilterFIFOAssignment = CAN_FILTER_FIFO0; // 本成员用于设置当报文通过筛选器的匹配后，该报文会被存储到哪一个接收FIFO
    CAN_Filter.FilterActivation = ENABLE;               // 使能过滤器

    if (HAL_OK != HAL_CAN_ConfigFilter(&hcan1, &CAN_Filter))
    { // 配置CAN接收过滤器
        Error_Handler();
    }
    HAL_Status = HAL_CAN_Start(&hcan1); // 开启CAN
    if (HAL_Status != HAL_OK)
    {
        Error_Handler();
    }
    // Activate CAN RX notification (HERE WE attach FIFO0 to CAN1) called "CAN0" in manual
    if (HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING) != HAL_OK)
    {
        Error_Handler();
    }
}

void can2_exteral_config()
{
    HAL_StatusTypeDef HAL_Status;
    CAN_FilterTypeDef CAN_Filter;
    CAN_Filter.FilterBank = 14; // 第14个滤波器, 对于CAN2
    CAN_Filter.FilterMode = CAN_FILTERMODE_IDLIST;
    CAN_Filter.FilterScale = CAN_FILTERSCALE_32BIT; // 开启32位列表模式
    CAN_Filter.FilterIdHigh = 0xC7FA;               // 充电信号:0x18FF50E5, HIGH有公式((0x18FF50E5<<3)>>16)&0xffff
    CAN_Filter.FilterIdLow = 0x872C;                // LOW有公式(0x18FF50E5<<3)&0xffff|CAN_ID_EXT, 其中CAN_ID_EXT=100(二进制)
    CAN_Filter.FilterMaskIdHigh = 0;                // 对上位机发进来的先不进行滤波了
    CAN_Filter.FilterMaskIdLow = 0;
    CAN_Filter.FilterFIFOAssignment = CAN_FILTER_FIFO1;
    CAN_Filter.FilterActivation = ENABLE; // 使能过滤器
    CAN_Filter.SlaveStartFilterBank = 14;

    if (HAL_OK != HAL_CAN_ConfigFilter(&hcan2, &CAN_Filter))
    {
        Error_Handler();
    }
    HAL_Status = HAL_CAN_Start(&hcan2);
    if (HAL_Status != HAL_OK)
    {
        Error_Handler();
    }
    // Activate CAN RX notification (HERE WE attach FIFO1 to CAN2) called "CAN0" in manual
    if (HAL_CAN_ActivateNotification(&hcan2, CAN_IT_RX_FIFO1_MSG_PENDING) != HAL_OK)
    {
        Error_Handler();
    }
}



// CAN1中断回调函数 — 瘦身版：只入队列，不处理业务
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    CAN_RxHeaderTypeDef rxHeader;
    Can1Msg_t msg;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if (hcan == &hcan1) {
        if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &rxHeader, msg.Data) == HAL_OK) {
            msg.StdId = rxHeader.StdId;
            xQueueSendFromISR(Can1RxQueueHandle, &msg, &xHigherPriorityTaskWoken);
            portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
        }
    }
}

/**
 * @brief 计算第一个模组的平均温度信息并通过整车can（can2）发送，CAN ID为401，温度当次的最大变化值为2摄氏度
 *
 */
void CalcAveTemp(void)
{
    uint16_t sumOfTemp = 0, aveTemp;
    for (int i = 0; i < 5; i++)
    {
        sumOfTemp += AF.Cell.Temp[i];
    }
    aveTemp = (uint16_t)(sumOfTemp / 10.0 * 5.0); // 保留一位小数
    uint8_t data[8] = {0};
    data[0] = aveTemp & 0x00FF;
    data[1] = aveTemp & 0xFF00;
    Can_Send_Msg(data, 0x401, DISABLE, ENABLE);
}

/**
 * @brief 计算SOC的函数，SOC变化量达到千分之一时才发生变化
 */
void CalcSOC(void)
{
    static int32_t electricChargeDelta = 0;
    electricChargeDelta += AF.State.TotalCurrent * 16;
    if (electricChargeDelta >= 50400000)
    {
        electricChargeDelta = electricChargeDelta - 50400000;
        AF.State.SOC -= 1;
    }
    else if (electricChargeDelta <= -50400000)
    {
        electricChargeDelta = electricChargeDelta + 50400000;
        AF.State.SOC += 1;
    }
}

// CAN2中断回调函数 — 瘦身版：只入队列，不处理业务
void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    CAN_RxHeaderTypeDef rxHeader;
    Can2Msg_t msg;
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

    if (hcan == &hcan2) {
        if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO1, &rxHeader, msg.Data) == HAL_OK) {
            msg.ExtId = rxHeader.ExtId;
            xQueueSendFromISR(Can2RxQueueHandle, &msg, &xHigherPriorityTaskWoken);
            portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
        }
    }
}

/**
 * CAN数据传输, 只发送一组
 * @param	data   待发送的数据
 * 			ID canID号, 详情请看BMSCAN协议
 * 			can1_state 是否用CAN1发送, ENABLE/DISABLE
 * 			can2_state 是否用CAN2发送, ENABLE/DISABLE
 */
void Can_Send_Msg(u8 *data, u16 ID, u8 can1_state, u8 can2_state) // 依据使能来决定通过哪个CAN进行发送
{
    uint32_t txmailbox1 = CAN_TX_MAILBOX0;
    uint32_t txmailbox2 = CAN_TX_MAILBOX1;
    u16 time_out = 0;

    CAN_TxHeaderTypeDef TxMessage;
    TxMessage.StdId = ID;
    TxMessage.ExtId = ID;
    TxMessage.RTR = CAN_RTR_DATA;
    TxMessage.DLC = 8; // 定义单个数据帧发送8个字节

    TxMessage.IDE = CAN_ID_STD; // BDU使用标准帧
    if (can1_state == ENABLE)
    {
        while ((HAL_CAN_AddTxMessage(&hcan1, &TxMessage, data, &txmailbox1) != HAL_OK) && (time_out < 1000))
        { // 等待发送完成, 否则会丢包
            time_out++;
        }
    }
    TxMessage.IDE = CAN_ID_STD; // 使用拓展帧发送, 因为CANA的主控只能收拓展帧
    time_out = 0;
    if (can2_state == ENABLE)
    {
        while ((HAL_CAN_AddTxMessage(&hcan2, &TxMessage, data, &txmailbox2) != HAL_OK) && (time_out < 1000))
        {
            time_out++;
        }
    }
}

/**
 * CAN数据传输, 发送一个包
 * @param	data   待发送的数据
 * 			ID canID号, 详情请看BMSCAN协议
 * 			num 要发送多少组
 * 			can1_state 是否用CAN1发送, ENABLE/DISABLE
 * 			can2_state 是否用CAN2发送, ENABLE/DISABLE
 */
void Can_Send_Package(u8 *data, u16 ID, u8 num, u8 can1_state, u8 can2_state)
{
    for (u8 count = 0; count < num; count++)
    {
        Can_Send_Msg(data, ID, can1_state, can2_state);
        data += 8; //
        ID++;
    }
}

/**
 * 网上抄下来的, 还挺牛的, 可能不一定用
 * CAN数据传输
 * @param  buf    待发送的数据
 * @param  len    数据长度
 * @param  number CAN编号，=0：CAN1，=1：CAN2
 * @return        0：成功  other：失败
 */
uint8_t CAN_Transmit(const void *buf, uint32_t len, uint8_t number)
{
    uint32_t txmailbox = 0;
    uint32_t offset = 0;
    CAN_TxHeaderTypeDef hdr;

    hdr.IDE = CAN_ID_EXT;   // ID类型：扩展帧
    hdr.RTR = CAN_RTR_DATA; // 帧类型：数据帧
                            //    hdr.StdId = 0;															// 标准帧ID,最大11位，也就是0x7FF
                            //    hdr.ExtId = number == 0 ? CAN1_BASE_ID : CAN2_BASE_ID;					// 扩展帧ID,最大29位，也就是0x1FFFFFFF
    hdr.TransmitGlobalTime = DISABLE;
    while (len != 0)
    {
        hdr.DLC = len > 8 ? 8 : len; // 数据长度
        if (HAL_CAN_AddTxMessage(number == 0 ? &hcan1 : &hcan2, &hdr, ((uint8_t *)buf) + offset, &txmailbox) != HAL_OK)
            return 1;
        offset += hdr.DLC;
        len -= hdr.DLC;
    }
    return 0;
}
/**
 * CAN发送数据, 具体为什么要设置成这样请看BMSCAN手册
 * @param  buf    待发送的数据
 * @param  len    数据长度
 * @param  number CAN编号，=0：CAN1，=1：CAN2
 * @return        0：成功  other：失败
 */
void Can_Send_Data(u8 can1_state, u8 can2_state) // 用在BMS_can
{
    Can_Send_Package((u8 *)&AF.State, CAN_ID_BMS_state, CAN_PL_BMS_state, ENABLE, can2_state); // BMS整体状态
    /*电芯状态*/
    Can_Send_Package((u8 *)&AF.Cell.Vol[0], CAN_ID_CELL_Vol, CAN_PL_CELL_Vol, ENABLE, DISABLE);          // 单体电压
    Can_Send_Package((u8 *)&AF.Cell.Temp[0], CAN_ID_CELL_Tem, CAN_PL_CELL_Tem, ENABLE, DISABLE);         // 单体温度
    Can_Send_Package((u8 *)&AF.Cell.MaxVol, CAN_ID_CELL_MVol, CAN_PL_CELL_MVol, ENABLE, DISABLE);        // 单体极值
    Can_Send_Package((u8 *)&AF.Cell.DCC[0], CAN_ID_CELL_Dcc, CAN_PL_CELL_Dcc, ENABLE, DISABLE);          // 单体均衡状态
    Can_Send_Package((u8 *)&AF.Cell.MaxVol_No, CAN_ID_CELL_MVolNo, CAN_PL_CELL_MVolNo, ENABLE, DISABLE); // 单体极值序号
    Can_Send_Package((u8 *)&AF.Relay, CAN_ID_RELAY_STATE, CAN_PL_RELAY_STATE, ENABLE, DISABLE);          // 继电器状态
    Can_Send_Package((u8 *)&AF.charge, CAN_ID_CHARGE_STATE, CAN_PL_CHARGE_STATE, ENABLE, DISABLE);       // 充电状态
    /*告警*/
    Can_Send_Package((u8 *)&AF.Alarm, CAN_ID_ALARM, CAN_PL_ALARM, ENABLE, DISABLE);
    Can_Send_Package((u8 *)&AF.Alarm.Openwire_Vol[0], CAN_ID_OpenVol, CAN_PL_OpenVol, ENABLE, DISABLE);  // 开路电压
    Can_Send_Package((u8 *)&AF.Alarm.Openwire_Temp[0], CAN_ID_OpenTem, CAN_PL_OpenTem, ENABLE, DISABLE); // 开路温度采集
    /*工装的数据只接受但不发, 阈值等待ID为14E的CAN再发送阈值*/
    //! 发送寄存器 EF250810
    Can_Send_Package((u8 *)&AF.Codes.A_CODES_GPIO[0], 0x170, 12, ENABLE, DISABLE);
    Can_Send_Package((u8 *)&AF.Codes.A_CODES_REF[0], 0x17C, 2, ENABLE, DISABLE);
    Can_Send_Package((u8 *)&AF.Codes.B_CODES_DELTA[0], 0x17E, 36, ENABLE, DISABLE);
}
/**
 * CAN发送充电数据, 具体协议需要看铁城充电机的协议
 */
void Can_Send_Charge(u8 Charge_state) // 用在charge_ing
{
    uint8_t aTxData[8];
    CAN_TxHeaderTypeDef TxMessage;
    u8 i = 0;
    u16 time_out = 0;
    uint32_t txmailbox2 = CAN_TX_MAILBOX2;

    //	TxMessage.StdId = 0x3c3;	//其实应该没有用, 本来就应该以拓展帧发给充电机, 先保留
    TxMessage.ExtId = 0x1806E5F4;
    TxMessage.IDE = CAN_ID_EXT;
    TxMessage.RTR = CAN_RTR_DATA;
    TxMessage.DLC = 8;
    if (Charge_state == ENABLE)
    {
        // 定义好发送的CAN数据
        aTxData[0] = (AF.charge.ChargeVol_tx >> 8);   // 充电电压, 输出电压高字节
        aTxData[1] = (AF.charge.ChargeVol_tx & 0xFF); // 充电电压, 输出电压低字节
        aTxData[4] = 0;                                // ENABLE代表开启充电机
        for (i = 5; i < 8; i++)
        { // 都是保留位, 给没用的数据进行0的初始化,防止数据乱跑
            aTxData[i] = 0;
        }
        if (charge_cur_count < 5)
        {                                            // 第1-5次
            aTxData[2] = (Charge_Cur_State1 >> 8);   // 充电电流, 输出电流高字节
            aTxData[3] = (Charge_Cur_State1 & 0xFF); // 充电电流, 输出电流低字节
            charge_cur_count++;
        }
        else if (charge_cur_count < 10)
        {                                            // 第5-10次
            aTxData[2] = (Charge_Cur_State2 >> 8);   // 充电电流, 输出电流高字节
            aTxData[3] = (Charge_Cur_State2 & 0xFF); // 充电电流, 输出电流低字节
            charge_cur_count++;
        }
        else if (charge_cur_count < 15)
        {                                            // 第10-15次
            aTxData[2] = (Charge_Cur_State3 >> 8);   // 充电电流, 输出电流高字节
            aTxData[3] = (Charge_Cur_State3 & 0xFF); // 充电电流, 输出电流低字节
            charge_cur_count++;
        }
        else
        {                                                  // 第15次以后
            aTxData[2] = (AF.charge.ChargeCur_tx >> 8);   // 充电电流, 输出电流高字节
            aTxData[3] = (AF.charge.ChargeCur_tx & 0xFF); // 充电电流, 输出电流低字节
        }
    }
    else
    {
        // 定义好发送的CAN数据
        aTxData[0] = 0; // 关闭充电机, 电压和电流都给0
        aTxData[1] = 0;
        aTxData[2] = 0;
        aTxData[3] = 0;
        aTxData[4] = 1; // DISABLE代表开启充电机
        for (i = 5; i < 8; i++)
        { // 都是保留位, 给没用的数据进行0的初始化,防止数据乱跑
            aTxData[i] = 0;
        }
    }
    // 发送CAN数据
    while ((HAL_CAN_AddTxMessage(&hcan2, &TxMessage, aTxData, &txmailbox2) != HAL_OK) && (time_out < 1000))
    {
        time_out++;
    }
}
