/**
 ******************************************************************************
 * @file    data-user.h
 * @author  BBBBB & AF26 BMS Team
 * @date    2022-03-03
 * @brief   BMS 全局数据类型定义
 * @note    更换电池方案时需同步修改 BMS_PKL 宏
 ******************************************************************************
 */

#ifndef DATA_DATA_H_
#define DATA_DATA_H_

/* Includes ------------------------------------------------------------------*/
#include "stdint.h"

/* 通用宏 -------------------------------------------------------------------*/
#ifndef TRUE
#define TRUE  1
#endif

#ifndef FAULT
#define FAULT 0
#endif

/* ---------------类型别名 — volatile 版本用于中断共享变量------------------*/
typedef volatile uint8_t  vu8;
typedef volatile uint16_t vu16;
typedef volatile uint32_t vu32;

/* 标准类型 */
typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;

typedef volatile int32_t vs32;
typedef volatile int16_t vs16;
typedef volatile int8_t  vs8;

/* ----------------------------BMS 工程常量----------------------------------*/
#define BMS_START_ID  0x100  /**< BMS CAN 报文起始 ID */
#define BMS_PKL       96     /**< 电池包总串数 */

/* ---- BMS 子结构体定义 ---- */

/**
 * @brief BMS 运行状态
 * @note  成员顺序按 CAN 发送字节偏移排列
 */
typedef struct
{
	vs32 TotalCurrent;      /**< 霍尔总电流，单位 mA，正:放电，负:充电 */
	vu16 TotalVoltage_cal;  /**< 累加总压，单位 0.1 V，如 435→43.5 V */
	vu16 TotalVoltage;      /**< 霍尔总压，单位 0.1 V */
	vu16 PrechargeVoltage;  /**< 预充电压，单位 0.1 V */
	vu16 SOC;               /**< 荷电状态，0～1000（0.1% 分辨率） */
	vu16 RTC_Time;          /**< 上次下电 RTC 计时 后续改成实时时钟 */
	vu8  BMS_State;         /**< BMS当前状态 */
	vu8  Init_flag;         /**< 阈值初始化标志，0=默认值，1=已从 Flash 加载 */
	//charge_flag该变量仅作为BMS充电部分内部判别使用，并不会通过CAN发给上位机，也不用担心会影响到CAN发送的地址偏移问题，因为state的发送刚好偏移到上一个byte就结束了，不会到这个来
}BMS_State;
	vu8  Charge_flag;       /**< 充电机在线标志，0=离线，1=已收到 CAN 数据 */
} BMS_State;

/**
 * @brief 电芯状态
 */
typedef struct
{
	vu16 Vol[144];     /**< 单体电压数组，单位 mV，索引=串序号 */
	vu16 Temp[48];     /**< 电芯温度数组，单位 0.1°C */
	vu16 MaxVol;       /**< 最高单体电压，单位 mV */
	vu16 MinVol;       /**< 最低单体电压，单位 mV */
	vu16 MaxTemp;      /**< 最高单体温度，单位 0.1°C */
	vu16 MinTemp;      /**< 最低单体温度，单位 0.1°C */
	vu8  DCC[18];      /**< 均衡控制位图，每 bit 对应一个放电通道 0:不开启, 1:开启 如主负往上数的第一和第二块电池开了均衡, 就是DCC[0]=0x03*/
	vu8  MaxVol_No;    /**< 最高电压电芯序号 (0-based) */
	vu8  MinVol_No;    /**< 最低电压电芯序号 (0-based) */
	vu8  MaxTemp_No;   /**< 最高温度传感器序号 (0-based) */
	vu8  MinTemp_No;   /**< 最低温度传感器序号 (0-based) */
} Cell_State;

/**
 * @brief 继电器状态（只读，由硬件 GPIO 读取刷新）
 */
typedef struct
{
<<<<<<< Updated upstream
	vu8 AIRP_State;
	vu8 AIRN_State;
	vu8 PrechargeAIR_State;
	vu8 Fans_State;
}Relay_State;
/*
=======
	vu8 AIRP_State;         /**< 主正继电器状态 */
	vu8 AIRN_State;         /**< 主负继电器状态 */
	vu8 PrechargeAIR_State; /**< 预充继电器状态 */
} Relay_State;
>>>>>>> Stashed changes

/**
 * @brief 充电通信参数
 */
typedef struct
{
	vu16 ChargeVol_rx;      /**< 充电机当前电压，单位 0.1 V */
	vu16 ChargeCur_rx;      /**< 充电机当前电流，单位 0.1 A */
	vu8  ChargeStatus_rx;   /**< 充电机状态码 */

	vu16 ChargeVol_tx;      /**< BMS 请求充电电压，单位 0.1 V */
	vu16 ChargeCur_tx;      /**< BMS 请求充电电流，单位 0.1 A */
} Charge_State;

/**
 * @brief 故障状态
 * @note  默认 0=无故障，非零=告警等级（LV1 最严重，触发故障保护）
 *        error_mute 位图可独立屏蔽任意告警项
 */
typedef struct
{
	u32  error_mute;            /**< 告警屏蔽位图，bit0=OV ... bit19=Openwire_Temp */

	vu8  OV;                    /**< 单体过压告警等级 */
	vu8  UV;                    /**< 单体欠压告警等级 */
	vu8  OT;                    /**< 单体超温告警等级 */
	vu8  UT;                    /**< 单体低温告警等级 */
	vu8  Vol_Openwires;         /**< 电压采集断线告警等级 */
	vu8  Temp_Openwires;        /**< 温度采集断线告警等级 */
	vu8  ODV;                   /**< 单体压差过大告警等级 */
	vu8  ODT;                   /**< 单体温差过大告警等级 */
	vu8  StaticDischarge_OC;    /**< 放电过流告警等级 */
	vu8  StaticCharge_OC;       /**< 充电过流告警等级 */
	vu8  Chargemachine_Error;   /**< 充电机故障告警等级 */
	vu8  IMD_Error;             /**< IMD 绝缘检测故障告警等级 */
	vu8  Hall_Openwires;        /**< 霍尔传感器离线告警等级 */
	vu8  Hall_Error;            /**< 霍尔传感器硬件故障告警等级 */
	vu8  Daisy_Openwires;       /**< 菊花链通信断线告警等级 */
	vu8  Precharge_Fail;        /**< 预充失败告警等级 */
	vu8  Relay_Error;           /**< 继电器动作异常告警等级 */
	vu8  Vol_Error;             /**< 高压异常告警等级 */

	/**
	 * @brief 单体电压采样线断线位图
	 * @note  Openwire_Vol[18] 为菊花链 C0 通信故障标志
	 */
	vu8  Openwire_Vol[19];

	/** @brief 温度采样线断线位图，48 位对应 48 路 NTC */
	vu8  Openwire_Temp[6];
} Alarm_State;

/**
 * @brief 告警阈值配置
 * @note  电压阈值单位 mV，温度单位 0.1°C
 *        LV1=最严重（触发故障保护），LV4=最轻（仅预警）
 */
typedef struct
{
	/* 单体过压 (mV) */
	vu16 OTV_LV1; vu16 OTV_LV2; vu16 OTV_LV3; vu16 OTV_LV4;

	/* 单体欠压 (mV) */
	vu16 UTV_LV1; vu16 UTV_LV2; vu16 UTV_LV3; vu16 UTV_LV4;

	/* 放电过流 (0.1A) */
	vu16 StaticDischarge_OC_LV1; vu16 StaticDischarge_OC_LV2;
	vu16 StaticDischarge_OC_LV3; vu16 StaticDischarge_OC_LV4;

	/* 充电过流 (0.1A) */
	vu16 StaticCharge_OC_LV1; vu16 StaticCharge_OC_LV2;
	vu16 StaticCharge_OC_LV3; vu16 StaticCharge_OC_LV4;

	/* SOC 上限 (0.1%) */
	vu16 SOC_High_LV1; vu16 SOC_High_LV2; vu16 SOC_High_LV3; vu16 SOC_High_LV4;

	/* SOC 下限 (0.1%) */
	vu16 SOC_Low_LV1;  vu16 SOC_Low_LV2;  vu16 SOC_Low_LV3;  vu16 SOC_Low_LV4;

	/* 单体过压 (mV) */
	vu16 Cell_OV_LV1; vu16 Cell_OV_LV2; vu16 Cell_OV_LV3; vu16 Cell_OV_LV4;

	/* 单体欠压 (mV) */
	vu16 Cell_UV_LV1; vu16 Cell_UV_LV2; vu16 Cell_UV_LV3; vu16 Cell_UV_LV4;

	/* 电芯压差 (mV) */
	vu16 Cell_ODV_LV1; vu16 Cell_ODV_LV2; vu16 Cell_ODV_LV3; vu16 Cell_ODV_LV4;

	/* 过温 (0.1°C) */
	vu8  Cell_OT_LV1;  vu8  Cell_OT_LV2;  vu8  Cell_OT_LV3;  vu8  Cell_OT_LV4;

	/* 低温 (0.1°C) */
	vu8  Cell_UT_LV1;  vu8  Cell_UT_LV2;  vu8  Cell_UT_LV3;  vu8  Cell_UT_LV4;

	/* 温差 (0.1°C) */
	vu8  Cell_ODT_LV1; vu8  Cell_ODT_LV2; vu8  Cell_ODT_LV3; vu8  Cell_ODT_LV4;

	/* 菊花链通信断线 */
	vu8  Daisy_Openwires_LV1; vu8 Daisy_Openwires_LV2;
	vu8  Daisy_Openwires_LV3; vu8 Daisy_Openwires_LV4;

	/* 电压采集断线 */
	vu8  Cell_Vol_Openwires_LV1; vu8 Cell_Vol_Openwires_LV2;
	vu8  Cell_Vol_Openwires_LV3; vu8 Cell_Vol_Openwires_LV4;

	/* 温度采集断线 */
	vu8  Cell_Temp_Openwires_LV1; vu8 Cell_Temp_Openwires_LV2;
	vu8  Cell_Temp_Openwires_LV3; vu8 Cell_Temp_Openwires_LV4;

	/* 霍尔传感器离线 */
	vu8  Hall_Openwires_LV1; vu8 Hall_Openwires_LV2;
	vu8  Hall_Openwires_LV3; vu8 Hall_Openwires_LV4;

	/* 高压异常 */
	vu8  Vol_Error_LV1; vu8 Vol_Error_LV2; vu8 Vol_Error_LV3; vu8 Vol_Error_LV4;

<<<<<<< Updated upstream
	vu8 Fans_Start_OT;
	vu8 Fans_End_OT;
	vu8 Fans_Start_ODT;
	vu8 Fans_End_ODT;
=======
	/* 均衡控制 (mV) */
	vu8  Balance_Start_DV;          /**< 均衡开启压差阈值，单位 mV */
	vu8  Balance_End_DV;            /**< 均衡关闭压差阈值，单位 mV */
>>>>>>> Stashed changes

	/* 预充控制 */
	vu8  Precharge_End_Vol_Percent; /**< 预充完成电压百分比，如 95→95% */
	vu8  Precharge_Time;            /**< 预充超时时间，单位 100ms */
} Threshold_Value;

/**
 * @brief 工装/手动模式控制字
 */
typedef struct
{
<<<<<<< Updated upstream
	vu8 AIRP_Ctrl;
	vu8 AIRN_Ctrl;
	vu8 PrechargeAIR_Ctrl;
	vu8 Error_Ctrl;
	vu8 Fans_Ctrl;
	vu8 Manual_Enable;
	vu8 Active_onHV;
}Tooling_Mode;
=======
	vu8 AIRP_Ctrl;         /**< 主正继电器手动控制 */
	vu8 AIRN_Ctrl;         /**< 主负继电器手动控制 */
	vu8 PrechargeAIR_Ctrl; /**< 预充继电器手动控制 */
	vu8 Error_Ctrl;        /**< 故障输出手动控制 */
	vu8 Manual_Enable;     /**< 工装模式使能 */
	vu8 Active_onHV;       /**< 上高压使能 */
} Tooling_Mode;
>>>>>>> Stashed changes

/**
 * @brief LTC6813 原始 ADC 寄存器值（调试/诊断用）
 */
typedef struct
{
	u16 A_CODES_GPIO[48];   /**< GPIO 通道 ADC 原始值 */
	u16 A_CODES_REF[8];     /**< VREF2 参考电压 ADC 原始值 */
	u16 B_CODES_DELTA[144]; /**< 电芯电压 ADC 原始值 */
} CODES;

/**
 * @brief BMS 全局数据结构体
 * @note  系统唯一实例 AF，所有任务通过 AFMutexHandle 互斥访问
 */
typedef struct
{
	BMS_State       State;      /**< 运行状态 */
	Cell_State      Cell;       /**< 电芯数据 */
	Relay_State     Relay;      /**< 继电器状态 */
	Charge_State    charge;     /**< 充电通信参数 */
	Alarm_State     Alarm;      /**< 故障状态 */
	Threshold_Value Threshold;  /**< 告警阈值配置 */
	Tooling_Mode    Tooling;    /**< 工装模式控制字 */
	CODES           Codes;      /**< LTC6813 原始 ADC 值 */
} BMS;

/* ---- CAN 协议常量 ---- */

/* BMS 状态 */
#define CAN_ID_BMS_state  0x100
#define CAN_PL_BMS_state  2       /**< 数据载荷长度 (byte) */

/* 电芯数据 */
#define CAN_ID_CELL_Vol   0x104
#define CAN_PL_CELL_Vol   36
#define CAN_ID_CELL_Tem   0x128
#define CAN_PL_CELL_Tem   12
#define CAN_ID_CELL_MVol  0x134
#define CAN_PL_CELL_MVol  1
#define CAN_ID_CELL_Dcc   0x135
#define CAN_PL_CELL_Dcc   3
#define CAN_ID_CELL_MVolNo 0x138
#define CAN_PL_CELL_MVolNo 1

/* 继电器状态 */
#define ADDR_RELAY_STATE   400     /**< BMS 协议寄存器地址（参考） */
#define CAN_ID_RELAY_STATE 0x139
#define CAN_PL_RELAY_STATE 1

/* 充电状态 */
#define ADDR_CHARGE_STATE   408    /**< BMS 协议寄存器地址（参考） */
#define CAN_ID_CHARGE_STATE 0x140
#define CAN_PL_CHARGE_STATE 1

/* 告警 */
#define CAN_ID_ALARM      0x141
#define CAN_PL_ALARM      3
#define CAN_ID_OpenVol    0x144
#define CAN_PL_OpenVol    3
#define CAN_ID_OpenTem    0x147
#define CAN_PL_OpenTem    1

/* 阈值 */
#define CAN_ID_THRESHOLD  0x150
#define CAN_PL_THRESHOLD  14

/* 充电参数 */
#define CAN_ID_CHARGE_PARA 0x15F
#define CAN_PL_CHARGE_PARA 1

/* 工装模式 */
#define CAN_ID_TOOLING    0x160
#define CAN_PL_TOOLING    1

/* ---- 故障屏蔽位定义 ---- */
#define OV_mute                   (1 << 0)   /**< 单体过压 */
#define UV_mute                   (1 << 1)   /**< 单体欠压 */
#define OT_mute                   (1 << 2)   /**< 过温 */
#define UT_mute                   (1 << 3)   /**< 低温 */
#define Vol_Openwires_mute        (1 << 4)   /**< 电压采集断线 */
#define Temp_Openwires_mute       (1 << 5)   /**< 温度采集断线 */
#define ODV_mute                  (1 << 6)   /**< 压差过大 */
#define ODT_mute                  (1 << 7)   /**< 温差过大 */
#define StaticDischarge_OC_mute   (1 << 8)   /**< 放电过流 */
#define StaticCharge_OC_mute      (1 << 9)   /**< 充电过流 */
#define Chargemachine_Error_mute  (1 << 10)  /**< 充电机故障 */
#define IMD_Error_mute            (1 << 11)  /**< IMD 绝缘故障 */
#define Hall_Openwires_mute       (1 << 12)  /**< 霍尔传感器离线 */
#define Hall_Error_mute           (1 << 13)  /**< 霍尔传感器硬件故障 */
#define Daisy_Openwires_mute      (1 << 14)  /**< 菊花链通信断线 */
#define Precharge_Fail_mute       (1 << 15)  /**< 预充失败 */
#define Relay_Error_mute          (1 << 16)  /**< 继电器异常 */
#define Vol_Error_mute            (1 << 17)  /**< 高压异常 */
#define Openwire_Vol_mute         (1 << 18)  /**< 电芯采样线断线 */
#define Openwire_Temp_mute        (1 << 19)  /**< 温度采样线断线 */
#define ALL_Error_mute            0x3DFFF    /**< 全部有效告警位掩码 */
#define ALL_Error_mute_Abnormal   0xFFFFFFFF /**< 全位掩码 */

/* ---- 充电控制参数 ---- */

/** @brief 充电目标电压，单位 0.1 V */
#define Charge_Vol        6000

/** @brief 充电电流阶梯 */
#define Charge_Cur_State1 15      /**< 第 1 阶段：1.5 A */
#define Charge_Cur_State2 25      /**< 第 2 阶段：2.5 A */
#define Charge_Cur_State3 35      /**< 第 3 阶段：3.5 A */
#define Charge_Cur_State4 40      /**< 第 4 阶段：4.0 A (目标) */

/** @brief 充电关闭时最低电流，单位 0.1 A */
#define Charge_Trip_Cur   1

/* ---- 外部变量声明 ---- */
extern BMS AF;
extern vu8 Charge_Flag;

/* ---- 函数声明 ---- */
void Data_Init(void);

#endif /* DATA_DATA_H_ */
