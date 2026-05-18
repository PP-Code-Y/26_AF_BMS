<<<<<<< Updated upstream
/*
 *  Created on: 2022年3月4日
 *  Author: BBBBB
=======
/**
 ******************************************************************************
 * @file    ltc681x-user.c
 * @author  AF26 BMS Team
 * @date    2022-03-04
 * @brief   LTC6813 电池监控芯片底层驱动
 * @note    基于 LTC6813 Datasheet，支持菊花链级联（8片）
 *          - isoSPI 全双工 SPI 通信
 *          - PEC15 CRC 校验码
 *          - ADC 命令编码（ADCV/ADAX/ADOW/ADSTAT 等）
 *          - 配置寄存器读写（CFGA/CFGB）
 *          - 被动均衡 DCC 位控制
 ******************************************************************************
>>>>>>> Stashed changes
 */

#include "ltc681x-user.h"
#include "spi.h"
#include "stdlib.h"

<<<<<<< Updated upstream
// PEC计算的相关参数
int16_t pec15Table[256];
int16_t CRC15_POLY = 0x4599;
int16_t re, address; // re本来是remainder的，但是VS里面有个remainder函数所以改成re了

/*
* @brief: 初始化SPI片选 
* @param: 无参数
* @return: 无返回值
* @note: 
* @date: 2026-03-12
*/
=======
/* ---- PEC15 全局参数 -------------------------------------------------------*/
int16_t pec15Table[256];       /**< PEC15 查表（256 个预计算值） */
int16_t CRC15_POLY = 0x4599;  /**< PEC15 生成多项式（Datasheet PEC 章节） */
int16_t re, address;           /**< PEC15 计算中间变量 */

/* ---- SPI 物理层 -----------------------------------------------------------*/

/**
 * @brief 片选使能（NSS 拉低，选中菊花链）
 */
>>>>>>> Stashed changes
void cs_low(void)
{
    //LTC681X_NSS_Enable(); 	  // 片选低电平
}

<<<<<<< Updated upstream
/*
* @brief: 取消SPI片选
* @param: 无参数
* @return: 无返回值
* @note: Cubemx配置中CPOL为High，即时钟空闲时为高电平
* @date: 2026-03-12
*/
=======
/**
 * @brief 片选释放（NSS 拉高）
 */
>>>>>>> Stashed changes
void cs_high(void)
{
   //LTC681X_NSS_Disable();   // 片选高电平
}

<<<<<<< Updated upstream


/* 
 * @brief: SPI读写函数, 适合于LTC681X芯片的读写操作
 * @param: u8 tx_Data[] 	 //发送数据
 *         u8 tx_len	     //发送数据长度
 *         u8 *rx_data	     //接收数据数组
 *         u8 rx_len	     //接收数据长度
 * @return: 无返回值
 * @note: 目前是轮询模式，改为DMA模式后可以提高效率(尝试)
 * @date: 2026-03-12
 */
void spi_write_read(u8 *tx_data, u8 tx_len, u8 *rx_data, u8 rx_len)
{
    /*轮询模式*/
     HAL_SPI_Transmit(&hspi1, tx_data, tx_len, 1000); // 发送数据
     HAL_SPI_Receive(&hspi1, rx_data, rx_len, 1000); // 接收数据

    /* DMA模式  未测试 */
    //	u16 time_out=0;
    //	for(u8 i=0; i<tx_len; i++){
    //		while((HAL_SPI_Transmit_DMA(&hspi1, &tx_data[i], 1)!=HAL_OK) && (time_out<2000)){	//while循环读取处理结果, 保证发送完成, 否则会有丢包
    //			time_out++;	 //超时判断
    //		}
    //	}

    //	for(u8 i=0; i<rx_len; i++){
    //		while((HAL_SPI_Receive_DMA(&hspi1, &rx_data[i], 1)!=HAL_OK) && (time_out<2000)){
    //			time_out++;	 //超时判断
    //		}
    //	}
    
}

/* 
 * @brief: 从SPI端口中读取字节数组，并发送数组
 * @param: 	len: 数组长度
 * 			data：接收到的数据数组
 * @return: 无返回值
 * @note: 
 * @date: 2026-03-12
=======
/**
 * @brief SPI 全双工传输
 * @param tx_data  发送缓冲区
 * @param tx_len   发送字节数
 * @param rx_data  接收缓冲区
 * @param rx_len   接收字节数
 * @note  isoSPI 协议：MOSI 发命令同时 MISO 读回数据
 */
void spi_write_read(u8 *tx_data, u8 tx_len, u8 *rx_data, u8 rx_len)
{
    HAL_SPI_Transmit(&hspi1, tx_data, tx_len, 1000);
    HAL_SPI_Receive(&hspi1, rx_data, rx_len, 1000);
}

/**
 * @brief SPI 单工发送（只写不读）
 * @param len   数据字节数
 * @param data  待发送数据
>>>>>>> Stashed changes
 */
void spi_write_array(u8 len, u8 data[])
{
    HAL_SPI_Transmit(&hspi1, data, len, 1000);
}

<<<<<<< Updated upstream
/* 
 * @brief: 用于LTC681X芯片的唤醒函数: Wake isoSPI up from IDLE STATE
 * @param: 	total_ic: 总的芯片数量
 * @return: 无返回值
 * @note: P53的“isoSPI Idle/Wake-Up Specifications”表格
 *        isoSPI 接口状态：IDLE State->READY State(芯片处于STANDBY State) 唤醒时间 $t_{READY}$ 仅需 10µs
 *        在调试时需要每条指令之前都要加这句话, 不确定是不是调试的问题还是芯片的问题 能优化wakeup还是要优化的, 因为太多wake不是太好
 * @date: 226-03-12
=======
/**
 * @brief isoSPI IDLE 态唤醒 — 发送 0xFF 负脉冲
 * @param total_ic  菊花链芯片总数
 * @note  当前项目使用 wakeup_sleep，本函数保留备用
>>>>>>> Stashed changes
 */
void wakeup_idle(u8 total_ic)
{
    u8 temp = 0xff;
    for (u8 i = 0; i < total_ic; i++)
    {
<<<<<<< Updated upstream
        cs_low(); 
        //		while((HAL_SPI_Transmit_DMA(&hspi1, &temp, 1)!=HAL_OK) && (time_out<2000)){	//确保唤醒
        //			time_out++;	//超时判断
        //		}
        HAL_SPI_Transmit(&hspi1, &temp, 1, 1000);
        cs_high(); 
    }
}

/*
 * @brief: 用于LTC681X芯片的唤醒函数: Wake isoSPI up from SLEEP STATE
 * @param: 	total_ic: 总的芯片数量
 * @return: 无返回值
 * @note: P53的“isoSPI Idle/Wake-Up Specifications”表格
 *        LTC681X芯片电路状态:SLEEP状态 -> STANDBY状态,稳压器和基准电源启动时间$t_{WAKE}$ 最大为 400µs
 *        表格规定了isoSPI端口空闲状态->唤醒状态 必须满足转换后的长差分脉冲必须在通信线上保持至少240ns($t_{DWELL}$)
 *        这里的1ms延时是否能够进行优化？total_ic是8，就需要耗费8ms, 才能唤醒整个链条
 * @date: 2026-03-12
=======
        cs_low();
        HAL_SPI_Transmit(&hspi1, &temp, 1, 1000);
        cs_high();
    }
}

/**
 * @brief isoSPI SLEEP 态唤醒 — 片选拉低 ≥240ns
 * @param total_ic  菊花链芯片总数
 * @note  SLEEP 态功耗最低（6μA），唤醒信号时长 ≥240ns（Datasheet P53）
 *        1ms 远大于要求，留足余量
>>>>>>> Stashed changes
 */
void wakeup_sleep(u8 total_ic)
{
    for (int i = 0; i < total_ic; i++)
    {
        cs_low();
<<<<<<< Updated upstream
        HAL_Delay(1);   
=======
        HAL_Delay(1); /* 1ms >> 240ns */
>>>>>>> Stashed changes
        cs_high();
    }
}

/* ---- PEC15 错误检测 -------------------------------------------------------*/

/**
 * @brief 初始化 PEC15 查找表（系统上电时调用一次）
 * @note  预计算 256 个 15-bit CRC 中间值，后续 SPI 通信时查表即可
 *        算法源自 Datasheet，多项式 0x4599
 */
void init_PEC15_Table()
{
    int i, bit;
    for (i = 0; i < 256; i++)
    {
        re = i << 7;
        for (bit = 8; bit > 0; --bit)
        {
            if (re & 0x4000)
            {
                re = (re << 1);
                re = (re ^ CRC15_POLY);
            }
            else
            {
                re = (re << 1);
            }
        }
        pec15Table[i] = re & 0xffff;
    }
}

<<<<<<< Updated upstream
/* @brief: 	计算cmd的PEC校验码函数
 * @param: 	data：一般为CMD[]，即包含命令的数组
 * 			len：数组长度
 * @return: 返回PEC校验码
 * @note: 	由数据手册直接得来的PEC校验码计算算法
 * */
u16 pec15_calc(u8 *data, u8 len) // 
=======
/**
 * @brief 计算任意字节数组的 PEC15 校验码
 * @param data  待校验数据
 * @param len   数据长度
 * @return 16-bit PEC 值（实际有效 15 位）
 * @note  查表法：re = (re<<8) ^ pec15Table[((re>>7) ^ data[i]) & 0xFF]
 */
u16 pec15_calc(u8 *data, u8 len)
>>>>>>> Stashed changes
{
    int i;
    re = 16;
    for (i = 0; i < len; i++)
    {
        address = ((re >> 7) ^ data[i]) & 0xff;
        re = (re << 8) ^ pec15Table[address];
    }
    return (re * 2);
}

/**
 * @brief 累积记录 PEC 错误统计
 * @param total_ic  IC 总数
 * @param reg       寄存器类型（cfgr/CFGRB/CELL/AUX/STAT）
 * @param ic        IC 数据数组
 * @note  将本次的 rx_pec_match 累加到 crc_count，用于通信质量监控
 */
void LTC681x_check_pec(u8 total_ic, u8 reg, cell_asic *ic)
{
    int current_ic, i;
    switch (reg)
    {
    case cfgr:
        for (current_ic = 0; current_ic < total_ic; current_ic++)
        {
            ic[current_ic].crc_count.pec_count = ic[current_ic].crc_count.pec_count + ic[current_ic].config.rx_pec_match;
            ic[current_ic].crc_count.cfgr_pec = ic[current_ic].crc_count.cfgr_pec + ic[current_ic].config.rx_pec_match;
        }
        break;

    case CFGRB:
        for (current_ic = 0; current_ic < total_ic; current_ic++)
        {
            ic[current_ic].crc_count.pec_count = ic[current_ic].crc_count.pec_count + ic[current_ic].configb.rx_pec_match;
            ic[current_ic].crc_count.cfgr_pec = ic[current_ic].crc_count.cfgr_pec + ic[current_ic].configb.rx_pec_match;
        }
        break;

    case CELL:
        for (current_ic = 0; current_ic < total_ic; current_ic++)
        {
            for (i = 0; i < ic[0].ic_reg.num_cv_reg; i++)
            {
                ic[current_ic].crc_count.pec_count = ic[current_ic].crc_count.pec_count + ic[current_ic].cells.pec_match[i];
                ic[current_ic].crc_count.cell_pec[i] = ic[current_ic].crc_count.cell_pec[i] + ic[current_ic].cells.pec_match[i];
            }
        }
        break;
    case AUX:
        for (current_ic = 0; current_ic < total_ic; current_ic++)
        {
            for (i = 0; i < ic[0].ic_reg.num_gpio_reg; i++)
            {
                ic[current_ic].crc_count.pec_count = ic[current_ic].crc_count.pec_count + (ic[current_ic].aux.pec_match[i]);
                ic[current_ic].crc_count.aux_pec[i] = ic[current_ic].crc_count.aux_pec[i] + (ic[current_ic].aux.pec_match[i]);
            }
        }
        break;

    case STAT:
        for (current_ic = 0; current_ic < total_ic; current_ic++)
        {
            for (i = 0; i < ic[0].ic_reg.num_stat_reg - 1; i++)
            {
                ic[current_ic].crc_count.pec_count = ic[current_ic].crc_count.pec_count + ic[current_ic].stat.pec_match[i];
                ic[current_ic].crc_count.stat_pec[i] = ic[current_ic].crc_count.stat_pec[i] + ic[current_ic].stat.pec_match[i];
            }
        }
        break;

    default:
        break;
    }
}

<<<<<<< Updated upstream
/* @brief: 输入一个二维数组，写入输出数组的1-2位，
 * @param: 	tx_cmd[2] 包含要发送的BMS命令的2字节数组
 * @return: 无返回值
 * @note: 	将要发送的2字节命令tx_cmd[2]打包成4字节的数组cmd[4]
 * 			并为命令计算PEC并附在数组的3-4位，并发送出去到BMS的IC
 * 			将两个两个命令与其PEC码打包在一起，并发送出去
 */
void cmd_68(u8 tx_cmd[2]) // 写2字节命令用
=======
/* ---- 菊花链命令打包 -------------------------------------------------------*/

/**
 * @brief 发送 2 字节命令（自动附 PEC15 校验码）
 * @param tx_cmd  2 字节命令数组（如 {0x00, 0x01} = WRCFGA）
 * @note  打包为 4 字节：[CMD0][CMD1][PEC高][PEC低] 后通过 SPI 发送
 */
void cmd_68(u8 tx_cmd[2])
>>>>>>> Stashed changes
{
    u8 cmd[4];
    u16 cmd_pec;

    cmd[0] = tx_cmd[0];
    cmd[1] = tx_cmd[1];
    cmd_pec = pec15_calc(cmd, 2); /* 对 2 字节命令计算 PEC */
    cmd[2] = (u8)(cmd_pec >> 8);
    cmd[3] = (u8)(cmd_pec);
    cs_low();
    spi_write_array(4, cmd);
    cs_high();
}

<<<<<<< Updated upstream
 /* 
 * @brief:  向菊花链中的所有 LTC681x 芯片广播写入寄存器数据（如配置寄存器 CFGA/CFGB）。
 * @param:  total_ic: 菊花链中级联的采样芯片总数
 *          tx_cmd:   包含写操作命令码的 2 字节数组 (例如 WRCFGA: 0x00, 0x01)
 *          data:     准备写入的数据数组。按芯片物理顺序正序排列，每个芯片占6个字节
 * @return: 无返回值
 * @note:  【移位寄存器原理】“ 先进远出（写）”和“近者先出（读）”
 *          在 isoSPI 菊花链架构中，数据是以“移位寄存器”的方式传输的
 *          MCU 最先发送的数据，会被推送到物理链路的最末端（最后一个 IC）进行接收
 *          因此，组装发送缓冲区时，必须将【最后一个 IC 的数据】放在最前面优先发送
 * @date: 2026-03-15
 */
void write_68(u8 total_ic, u8 tx_cmd[2], u8 data[]) 
{
    vu8 BYTES_IN_REG = 6;     // 每个寄存器组固定包含 6 字节数据

    /* 
     * 计算通信帧总长度：
     * 4 字节指令头 (2 Byte CMD + 2 Byte CMD_PEC) 
     * + 每个芯片 8 字节数据包 (6 Byte Data + 2 Byte Data_PEC) * 芯片总数
     */
    const u8 CMD_LEN = 4 + (8 * total_ic); 
=======
/**
 * @brief 菊花链批量写入（命令 + 每 IC 6字节数据 + PEC）
 * @param total_ic  IC 总数
 * @param tx_cmd    2 字节命令
 * @param data      待写入数据数组（长度 = 6 * total_ic）
 * @note  协议格式：[CMD4字节] + [IC(last)data6字节+PEC2字节] + ... + [IC(first)data+PEC]
 *        写入的第一个配置由菊花链上最后一个 IC 接收（降序写入）
 *        使用 malloc 动态分配，发送后 free 释放
 */
void write_68(u8 total_ic, u8 tx_cmd[2], u8 data[])
{
    vu8 BYTES_IN_REG = 6;
    const u8 CMD_LEN = 4 + (8 * total_ic); /* 4字节命令 + 8字节/IC */
>>>>>>> Stashed changes
    u8 *cmd;
    u16 data_pec, cmd_pec;
    u8 cmd_index;

    cmd = (u8 *)malloc(CMD_LEN * sizeof(u8));
    cmd[0] = tx_cmd[0];
    cmd[1] = tx_cmd[1];
    cmd_pec = pec15_calc(cmd, 2);
    cmd[2] = (u8)(cmd_pec >> 8);
    cmd[3] = (u8)(cmd_pec);
<<<<<<< Updated upstream
    cmd_index = 4; // 记录当前cmd走到哪个字节用

=======
    cmd_index = 4;

    /* 降序写入：IC(total-1) → IC(0) */
>>>>>>> Stashed changes
    for (u8 current_ic = total_ic; current_ic > 0; current_ic--)
    {
        for (u8 current_byte = 0; current_byte < BYTES_IN_REG; current_byte++)
        {
            cmd[cmd_index] = data[((current_ic - 1) * 6) + current_byte];
<<<<<<< Updated upstream

            /* 举个例子,比如说我要写第二个ic的命令,因此current_ic=2,
             * 所以得到6是为了把写第一个寄存器组的数据跳过,
             * current byte就是为了定位我要写哪个寄存器*/
            cmd_index = cmd_index + 1; // 每写一个byte都应该自增一个1
=======
            cmd_index = cmd_index + 1;
>>>>>>> Stashed changes
        }
        data_pec = (u16)pec15_calc(&data[(current_ic - 1) * 6], BYTES_IN_REG);
        cmd[cmd_index] = (u8)(data_pec >> 8);
        cmd[cmd_index + 1] = (u8)data_pec;
        cmd_index = cmd_index + 2;
    }
    cs_low();
    spi_write_array(CMD_LEN, cmd);
    cs_high();
    free(cmd);
}

<<<<<<< Updated upstream
/* brief: 	读函数:读取菊花链上IC的数据然后读回来 6*total_ic 大小的数据储存在rx_data
 * 			这个数组里面会返回一个错误标志, 而且是-1
 * param: 	total_ic 采样芯片总数
 * 			txcmd 要发送的指令
 * 			data 要发送的数据 */
=======
/**
 * @brief 菊花链批量读取
 * @param total_ic  IC 总数
 * @param tx_cmd    2 字节读命令
 * @param rx_data   接收缓冲区（长度 = 8 * total_ic）
 * @return 0=成功, -1=某 IC 的 PEC 校验不匹配
 * @note  每 IC 返回 8 字节（6字节数据 + 2字节PEC），逐个验证 PEC
 */
>>>>>>> Stashed changes
int8_t read_68(u8 total_ic, u8 tx_cmd[2], u8 *rx_data)
{
    vu8 BYTES_IN_REG = 8; /* 6字节数据 + 2字节PEC */
    u8 cmd[4];
    u8 data[256];
    int8_t pec_error = 0;
    u16 cmd_pec, data_pec, received_pec;

    cmd[0] = tx_cmd[0];
    cmd[1] = tx_cmd[1];
    cmd_pec = pec15_calc(cmd, 2);
    cmd[2] = (u8)(cmd_pec >> 8);
    cmd[3] = (u8)(cmd_pec);
    cs_low();
    spi_write_read(cmd, 4, data, (BYTES_IN_REG * total_ic));
    cs_high();

    for (u8 current_ic = 0; current_ic < total_ic; current_ic++)
    {
        for (u8 current_byte = 0; current_byte < BYTES_IN_REG; current_byte++)
        {
            rx_data[(current_ic * 8) + current_byte] = data[current_byte + (current_ic * BYTES_IN_REG)];
        }
        received_pec = (rx_data[(current_ic * 8) + 6] << 8) + rx_data[(current_ic * 8) + 7];
        data_pec = pec15_calc(&rx_data[current_ic * 8], 6);
        if (received_pec != data_pec)
        {
            pec_error = -1;
        }
    }
    return (pec_error);
}

/* ---- CFGA 配置寄存器操作（Datasheet P63）--------------------------------*/

/**
 * @brief 初始化 CFGA 默认值
 * @note  tx_data[0]=0xFE：GPIO1-5=1, REFON=1
 *        其他字节清零（DCC、UV、OV、DCTO 均为 0）
 *        配置后需 write_68/LTC6813_wrcfg 写入硬件
 */
void LTC681x_init_cfg(u8 total_ic, cell_asic *ic)
{
    u8 current_ic;
    int j;
    for (current_ic = 0; current_ic < total_ic; current_ic++)
    {
        for (j = 1; j < 6; j++)
        {
            ic[current_ic].config.tx_data[j] = 0;
        }
        ic[current_ic].config.tx_data[0] = 0xFE; /* GPIO1-5=1, REFON=1 */
    }
}

<<<<<<< Updated upstream
/* brief: 	辅助函数, 用于初始化CFGR各个值
 * param: 	nic 采样芯片总数
 * 			下面一大堆的变量都是寄存器组的东西, 详情请看数据手册 */
=======
/**
 * @brief 完整设置 CFGA 所有字段
 */
>>>>>>> Stashed changes
void LTC681x_set_cfgr(u8 nIC, cell_asic *ic, bool refon, bool adcopt,
                      bool gpio[5], bool dcc[12], bool dcto[4], u16 uv, u16 ov)
{
    LTC681x_set_cfgr_refon(nIC, ic, refon);
    LTC681x_set_cfgr_adcopt(nIC, ic, adcopt);
    LTC681x_set_cfgr_gpio(nIC, ic);
    LTC681x_set_cfgr_dis(nIC, ic, dcc);
    LTC681x_set_cfgr_dcto(nIC, ic, dcto);
    LTC681x_set_cfgr_uv(nIC, ic, uv);
    LTC681x_set_cfgr_ov(nIC, ic, ov);
}

/**
 * @brief 设置 REFON 位（CFGAR0 bit2）
 * @note  REFON=1：保持参考电压常开
 */
void LTC681x_set_cfgr_refon(u8 nIC, cell_asic *ic, bool refon)
{
    if (refon)
        ic[nIC].config.tx_data[0] = ic[nIC].config.tx_data[0] | 0x04;
    else
        ic[nIC].config.tx_data[0] = ic[nIC].config.tx_data[0] & 0xFB;
}

/**
 * @brief 设置 ADCOPT 位（CFGAR0 bit0）
 * @note  与 ADC 命令中的 MD[1:0] 组合决定采样滤波模式
 */
void LTC681x_set_cfgr_adcopt(u8 nIC, cell_asic *ic, bool adcopt)
{
    if (adcopt)
        ic[nIC].config.tx_data[0] = ic[nIC].config.tx_data[0] | 0x01;
    else
        ic[nIC].config.tx_data[0] = ic[nIC].config.tx_data[0] & 0xFE;
}

/**
 * @brief 设置 GPIO1-5 全部为输出模式（CFGAR0 bit[7:3]）
 */
void LTC681x_set_cfgr_gpio(u8 nIC, cell_asic *ic)
{
    int i;
    for (i = 0; i < 5; i++)
    {
        ic[nIC].config.tx_data[0] = ic[nIC].config.tx_data[0] | (0x01 << (i + 3));
    }
}

/**
 * @brief 设置 DCC1-12 位（放电均衡控制位）
 * @note  DCC[0..7] → tx_data[4], DCC[8..11] → tx_data[5] bit[3:0]
 */
void LTC681x_set_cfgr_dis(u8 nIC, cell_asic *ic, bool dcc[12])
{
    int i;
    for (i = 0; i < 8; i++)
    {
        if (dcc[i])
            ic[nIC].config.tx_data[4] = ic[nIC].config.tx_data[4] | (0x01 << i);
        else
            ic[nIC].config.tx_data[4] = ic[nIC].config.tx_data[4] & (~(0x01 << i));
    }
    for (i = 0; i < 4; i++)
    {
        if (dcc[i + 8])
            ic[nIC].config.tx_data[5] = ic[nIC].config.tx_data[5] | (0x01 << i);
        else
            ic[nIC].config.tx_data[5] = ic[nIC].config.tx_data[5] & (~(0x01 << i));
    }
}

/**
 * @brief 设置 DCTO 位（放电超时定时器，CFGAR5 bit[7:4]）
 */
void LTC681x_set_cfgr_dcto(u8 nIC, cell_asic *ic, bool dcto[4])
{
    int i;
    for (i = 0; i < 4; i++)
    {
        if (dcto[i])
            ic[nIC].config.tx_data[5] = ic[nIC].config.tx_data[5] | (0x01 << (i + 4));
        else
            ic[nIC].config.tx_data[5] = ic[nIC].config.tx_data[5] & (~(0x01 << (i + 4)));
    }
}

/**
 * @brief 设置欠压阈值 VUV（Datasheet P68）
 * @note  VUV = (tmp+1) * 16 * 100μV，tmp = vu/16 - 1
 */
void LTC681x_set_cfgr_uv(u8 nIC, cell_asic *ic, u16 uv)
{
    u16 tmp = (uv / 16) - 1;
    ic[nIC].config.tx_data[1] = 0x00FF & tmp;            /* VUV[7:0] */
    ic[nIC].config.tx_data[2] = ic[nIC].config.tx_data[2] & 0xF0;
    ic[nIC].config.tx_data[2] = ic[nIC].config.tx_data[2] | ((0x0F00 & tmp) >> 8); /* VUV[11:8] */
}

/**
 * @brief 设置过压阈值 VOV（Datasheet P68）
 * @note  VOV = tmp * 16 * 100μV，tmp = ov / 16
 */
void LTC681x_set_cfgr_ov(u8 nIC, cell_asic *ic, u16 ov)
{
    u16 tmp = (ov / 16);
    ic[nIC].config.tx_data[3] = 0x00FF & (tmp >> 4);     /* VOV[11:4] */
    ic[nIC].config.tx_data[2] = ic[nIC].config.tx_data[2] & 0x0F;
    ic[nIC].config.tx_data[2] = ic[nIC].config.tx_data[2] | ((0x000F & tmp) << 4);  /* VOV[3:0] */
}

/* ---- ADC 命令编码（Datasheet Command Byte Bit Map）-------------------------*/

/**
 * @brief ADCV — 采集电芯电压（Datasheet Table 34）
 * @param MD   ADC 模式（MD_7KHZ_3KHZ 等 8 种）
 * @param DCP  均衡放电许可（DCP_DISABLED/DCP_ENABLED）
 * @param CH   通道选择（CH_ALL = 全部 18 通道）
 * @note  命令码 [10:0] = 000 001 MD[1:0] 1 1 DCP CH[2:0]
 */
void LTC681x_adcv(u8 MD, u8 DCP, u8 CH)
{
    u8 cmd[2];
    u8 md_bits;
    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits + 0x02;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits + 0x60 + (DCP << 4) + CH;
    cmd_68(cmd);
}

/**
 * @brief ADAX — 采集 GPIO 电压 + VREF2（Datasheet Table 37）
 * @param MD   ADC 模式
 * @param CHG  GPIO 通道
 */
void LTC681x_adax(u8 MD, u8 CHG)
{
    u8 cmd[2];
    u8 md_bits;
    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits + 0x04;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits + 0x60 + CHG;
    cmd_68(cmd);
}

/**
 * @brief ADSTAT — 测量内部参数 SC/ITMP/VA/VD（Datasheet Table 40）
 */
void LTC681x_adstat(u8 MD, u8 CHST)
{
    u8 cmd[2];
    u8 md_bits;
    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits + 0x04;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits + 0x68 + CHST;
    cmd_68(cmd);
}

/**
 * @brief ADOW — 开路检测（Datasheet P32, Table 42）
 * @param MD   ADC 模式
 * @param PUP  pull-up(1) / pull-down(0) 电流注入
 * @param CH   通道
 * @param DCP  均衡放电许可
 */
void LTC681x_adow(u8 MD, u8 PUP, u8 CH, u8 DCP)
{
    u8 cmd[2];
    u8 md_bits;
    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits + 0x02;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits + 0x28 + (PUP << 6) + CH + (DCP << 4);
    cmd_68(cmd);
}

/**
 * @brief ADCVSC — 测电芯电压 + 所有电芯总和 SC（Datasheet P28）
 */
void LTC681x_adcvsc(u8 MD, u8 DCP)
{
    u8 cmd[2];
    u8 md_bits;
    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits | 0x04;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits | 0x60 | (DCP << 4) | 0x07;
    cmd_68(cmd);
}

/**
 * @brief ADCVAX — 测 18 电芯电压 + GPIO1/2（Datasheet P25）
 */
void LTC681x_adcvax(u8 MD, u8 DCP)
{
    u8 cmd[2];
    u8 md_bits;
    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits | 0x04;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = (md_bits | ((DCP & 0x01) << 4)) + 0x6F;
    cmd_68(cmd);
}

/**
 * @brief ADOL — 冗余 ADC 比较
 */
void LTC681x_adol(u8 MD, u8 DCP)
{
    u8 cmd[2];
    u8 md_bits;
    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits + 0x02;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits + (DCP << 4) + 0x01;
    cmd_68(cmd);
}

/* ---- 自检命令 -------------------------------------------------------------*/

/**
 * @brief CVST — 电芯电压寄存器自检测（Datasheet Table 14）
 */
void LTC681x_cvst(u8 MD, u8 ST)
{
    u8 cmd[2];
    u8 md_bits;
    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits + 0x02;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits + ((ST) << 5) + 0x07;
    cmd_68(cmd);
}

/**
 * @brief AXST — GPIO 辅助寄存器自检测
 */
void LTC681x_axst(u8 MD, u8 ST)
{
    u8 cmd[2];
    u8 md_bits;
    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits + 0x04;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits + ((ST & 0x03) << 5) + 0x07;
    cmd_68(cmd);
}

/**
 * @brief STATST — 状态寄存器自检测
 */
void LTC681x_statst(u8 MD, u8 ST)
{
    u8 cmd[2];
    u8 md_bits;
    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits + 0x04;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits + ((ST & 0x03) << 5) + 0x0F;
    cmd_68(cmd);
}

/**
 * @brief PLADC — 轮询 ADC 转换完成状态
 * @return 等待步数（调试用）
 * @note  发送 PLADC 命令（0x0714）后循环读取 SPI 返回值
 *        返回 0x00 = 仍在转换中，返回 >0 = 转换完成
 *        上限 200000 次（约 200ms 超时保护）
 */
u32 LTC681x_pollAdc()
{
    u32 counter = 0;
    u8 finished = 0;
    u8 current_time = 0;
    u8 cmd[4];
    u16 cmd_pec;

    cmd[0] = 0x07;
    cmd[1] = 0x14;
    cmd_pec = pec15_calc(cmd, 2);
    cmd[2] = (u8)(cmd_pec >> 8);
    cmd[3] = (u8)(cmd_pec);

    cs_low();
    spi_write_array(4, cmd);
    while ((counter < 200000) && (finished == 0))
    {
        HAL_SPI_Receive(&hspi1, &current_time, 1, 1000);
        if (current_time > 0)
            finished = 1;
        else
            counter = counter + 10;
    }
    cs_high();
    return (counter);
}

/**
 * @brief DIAGN — 诊断多路复用器测试（Datasheet P31）
 */
void LTC681x_diagn()
{
    u8 cmd[2] = {0x07, 0x15};
    cmd_68(cmd);
}

/* ---- 数据解码 -------------------------------------------------------------*/

/**
 * @brief 解析单个 CV 寄存器组为 3 节电芯电压
 * @param current_ic   当前 IC 序号
 * @param cell_reg     寄存器组编号（1-6）
 * @param cell_data    原始 8 字节数据（6 字节电压 + 2 字节 PEC）
 * @param cell_codes   输出：电压数组（0.1mV/LSB）
 * @param ic_pec       输出：PEC 匹配标志位
 * @return 0=通过, 1=PEC不匹配
 * @note  每寄存器组存储 3 节电芯电压（每节 16-bit 小端序）
 */
int8_t parse_cells(u8 current_ic, u8 cell_reg, u8 cell_data[], u16 *cell_codes, u8 *ic_pec)
{
    vu8 BYT_IN_REG = 6;
    vu8 CELL_IN_REG = 3; /* 一个寄存器组存储 3 节电芯 */
    int8_t pec_error = 0;
    u16 parsed_cell;
    u16 received_pec;
    u16 data_pec;
    u8 current_cell;
    u8 data_counter = current_ic * NUM_RX_BYT;

    for (current_cell = 0; current_cell < CELL_IN_REG; current_cell++)
    {
        /* 每节电压 = byte[0] + byte[1]<<8（16-bit 小端） */
        parsed_cell = cell_data[data_counter] + (cell_data[data_counter + 1] << 8);
        cell_codes[current_cell + ((cell_reg - 1) * CELL_IN_REG)] = parsed_cell;
        data_counter = data_counter + 2;
    }
    /* 验证 PEC */
    received_pec = (cell_data[data_counter] << 8) | cell_data[data_counter + 1];
    data_pec = pec15_calc(&cell_data[(current_ic) * NUM_RX_BYT], BYT_IN_REG);
    if (received_pec != data_pec)
    {
        pec_error = 1;
        ic_pec[cell_reg - 1] = 1;
    }
    else
    {
        ic_pec[cell_reg - 1] = 0;
    }
    data_counter = data_counter + 2;
    return (pec_error);
}

/* ---- CV 寄存器读取（Datasheet P24, Table 32）---------------------------*/

/**
 * @brief 读取单个 CV 寄存器组（RDCVA-F）
 * @param reg  寄存器组编号（1-6）
 * @note  命令码：RDCVA=0x0004, RDCVB=0x0006, RDCVC=0x0008,
 *                RDCVD=0x000A, RDCVE=0x0009, RDCVF=0x000B
 */
void LTC681x_rdcv_reg(u8 reg, u8 total_ic, u8 *data)
{
    vu8 REG_LEN = 8; /* 6 字节数据 + 2 字节 PEC */
    u8 cmd[4];
    u16 cmd_pec;

    if (reg == 1)       { cmd[1] = 0x04; cmd[0] = 0x00; }       /* RDCVA */
    else if (reg == 2)  { cmd[1] = 0x06; cmd[0] = 0x00; }       /* RDCVB */
    else if (reg == 3)  { cmd[1] = 0x08; cmd[0] = 0x00; }       /* RDCVC */
    else if (reg == 4)  { cmd[1] = 0x0A; cmd[0] = 0x00; }       /* RDCVD */
    else if (reg == 5)  { cmd[1] = 0x09; cmd[0] = 0x00; }       /* RDCVE */
    else if (reg == 6)  { cmd[1] = 0x0B; cmd[0] = 0x00; }       /* RDCVF */

    cmd_pec = pec15_calc(cmd, 2);
    cmd[2] = (u8)(cmd_pec >> 8);
    cmd[3] = (u8)(cmd_pec);
    cs_low();
    spi_write_read(cmd, 4, data, (REG_LEN * total_ic));
    cs_high();
}

<<<<<<< Updated upstream
/*
这个函数读stat  register and存储在 *data 作为一个字节长度的数据.
除了在 LTC6811_rdstat() command，其余地方很少用到
*/
/* brief: 	这个函数读stat  register and存储在 *data 作为一个字节长度的数据.
 * 			除了在 LTC6811_rdstat() command，其余地方很少用到
 * param:   reg 寄存器
 * 			total_ic IC总数
 * 			u8* data 储存数据的数组*/
void LTC681x_rdstat_reg(u8 reg, u8 total_ic, u8 *data)
{
    vu8 REG_LEN = 8; // 6byte寄存器 + 2bytes PEC
    u8 cmd[4];
    u16 cmd_pec;

    if (reg == 1)
    { // Read back statiliary group A
        cmd[1] = 0x10;
        cmd[0] = 0x00;
    }
    else if (reg == 2)
    { // Read back statiliary group B
        cmd[1] = 0x12;
        cmd[0] = 0x00;
    }
    else
    { // Read back statiliary group A
        cmd[1] = 0x10;
        cmd[0] = 0x00;
    }
    cmd_pec = pec15_calc(cmd, 2);
    cmd[2] = (u8)(cmd_pec >> 8);
    cmd[3] = (u8)(cmd_pec);

    cs_low();
    spi_write_read(cmd, 4, data, (REG_LEN * total_ic));
    cs_high();
}

/* @brief: 清除电池电压寄存器并将所有值初始化为1
 * @param: 无参数值
 * @return: 无返回值
 * @note: P61表格
 *        发送清除单元电压寄存器组命令111 0001 0001
 *        发送命令后，寄存器将读回0xFF（65535，这是出于安全考虑）
 */
void LTC681x_clrcell(void)
{
    u8 cmd[2] = {0x07, 0x11}; 
    cmd_68(cmd);
}

/* @brief: 	该命令清除辅助寄存器（ the Auxiliary registers）并将所有值初始化为1。
 * @param: 无参数值
 * @return: 无返回值
 * @note: P61表格
 *        发送命令后，寄存器将读回0xFF（65535，这是出于安全考虑）
 */
void LTC681x_clraux(void)
{
    u8 cmd[2] = {0x07, 0x12};
    cmd_68(cmd);
}

/* @brief：该命令清除状态寄存器（the Stat registers）并将所有值初始化为1。
 * @param：无参数值
 * @return: 无返回值
 * @note: P61表格
 *        发送命令后，寄存器将读回0xFF（65535，这是出于安全考虑）
 */
void LTC681x_clrstat(void)
{
    u8 cmd[2] = {0x07, 0x13};
    cmd_68(cmd);
}

/* brief: 	Reads and parses the LTC681x cell voltage registers.根据想要读取的电池串参数reg， 去读取电压。
 * 			逻辑：每一次循环循环一个寄存器组(Register Group)，通过parse_cells函数，把电压数据处理打包好放入ic[]结构体中。
 * 			数据保存在: ic[c_ic].cells.c_codes之中
 * 			返回: ERROR数
 * param:   reg 寄存器
 * 			total_ic IC总数
 * 			u8* data 储存数据的数组*/
=======
/**
 * @brief 读取全部电芯电压
 * @param reg       REG_ALL 读全部，或指定寄存器组
 * @param total_ic  IC 总数
 * @param ic        输出目标数组
 * @return PEC 错误计数
 * @note  分配临时 buffer，循环调 LTC681x_rdcv_reg + parse_cells，最后 free
 */
>>>>>>> Stashed changes
u8 LTC681x_rdcv(u8 reg, u8 total_ic, cell_asic *ic)
{
    int8_t pec_error = 0;
    u8 *cell_data;
    u8 c_ic = 0;
    cell_data = (u8 *)malloc((NUM_RX_BYT * total_ic) * sizeof(u8));

    if (reg == REG_ALL)
    {
        for (u8 cell_reg = 1; cell_reg < (chip_num_cv_reg + 1); cell_reg++)
        {
            LTC681x_rdcv_reg(cell_reg, total_ic, cell_data);
            for (int current_ic = 0; current_ic < total_ic; current_ic++)
            {
                c_ic = current_ic;
                pec_error = pec_error + parse_cells(current_ic, cell_reg, cell_data,
                                                    &ic[c_ic].cells.c_codes[0],
                                                    &ic[c_ic].cells.pec_match[0]);
            }
        }
    }
    else
    {
        LTC681x_rdcv_reg(reg, total_ic, cell_data);
        for (int current_ic = 0; current_ic < total_ic; current_ic++)
        {
            c_ic = current_ic;
            pec_error = pec_error + parse_cells(current_ic, reg, &cell_data[8 * c_ic],
                                                &ic[c_ic].cells.c_codes[0],
                                                &ic[c_ic].cells.pec_match[0]);
        }
    }
    LTC681x_check_pec(total_ic, CELL, ic);
    free(cell_data);
    return (pec_error);
}

/* ---- AUX 寄存器读取（Datasheet P65, Table 44）--------------------------*/

/**
 * @brief 读取单个 AUX 寄存器组（AUX A-D）
 * @note  AUXA=0x000C, AUXB=0x000E, AUXC=0x000D, AUXD=0x000F
 *        注意：GPIO5 和 GPIO6 之间夹有 VREF2 值（Datasheet P65）
 */
void LTC681x_rdaux_reg(u8 reg, u8 total_ic, u8 *data)
{
    const u8 REG_LEN = 8;
    u8 cmd[4];
    u16 cmd_pec;

    if (reg == 1)       { cmd[1] = 0x0C; cmd[0] = 0x00; }       /* AUXA */
    else if (reg == 2)  { cmd[1] = 0x0E; cmd[0] = 0x00; }       /* AUXB */
    else if (reg == 3)  { cmd[1] = 0x0D; cmd[0] = 0x00; }       /* AUXC */
    else if (reg == 4)  { cmd[1] = 0x0F; cmd[0] = 0x00; }       /* AUXD */
    else                { cmd[1] = 0x0C; cmd[0] = 0x00; }       /* 默认 AUXA */

    cmd_pec = pec15_calc(cmd, 2);
    cmd[2] = (u8)(cmd_pec >> 8);
    cmd[3] = (u8)(cmd_pec);
    cs_low();
    spi_write_read(cmd, 4, data, (REG_LEN * total_ic));
    cs_high();
}

/**
 * @brief 读取全部 GPIO 辅助寄存器的值
 */
int8_t LTC681x_rdaux(u8 reg, u8 total_ic, cell_asic *ic)
{
    u8 *data;
    int8_t pec_error = 0;
    u8 c_ic = 0;
    data = (u8 *)malloc((NUM_RX_BYT * total_ic) * sizeof(u8));

    if (reg == REG_ALL)
    {
        for (uint8_t gpio_reg = 1; gpio_reg < (chip_num_gpio_reg + 1); gpio_reg++)
        {
            LTC681x_rdaux_reg(gpio_reg, total_ic, data);
            for (int current_ic = 0; current_ic < total_ic; current_ic++)
            {
                c_ic = current_ic;
                pec_error = parse_cells(current_ic, gpio_reg, data,
                                        &ic[c_ic].aux.a_codes[0],
                                        &ic[c_ic].aux.pec_match[0]);
            }
        }
    }
    else
    {
        LTC681x_rdaux_reg(reg, total_ic, data);
        for (int current_ic = 0; current_ic < total_ic; current_ic++)
        {
            c_ic = current_ic;
            pec_error = parse_cells(current_ic, reg, data,
                                    &ic[c_ic].aux.a_codes[0],
                                    &ic[c_ic].aux.pec_match[0]);
        }
    }
    LTC681x_check_pec(total_ic, AUX, ic);
    free(data);
    return (pec_error);
}

/* ---- STAT 寄存器读取（Datasheet P26-27）-------------------------------*/

/**
 * @brief 读取单个 STAT 寄存器组
 * @note  STAT A（SC/ITMP）=0x0010, STAT B（VA/VD）=0x0012
 */
void LTC681x_rdstat_reg(u8 reg, u8 total_ic, u8 *data)
{
    vu8 REG_LEN = 8;
    u8 cmd[4];
    u16 cmd_pec;

    if (reg == 1)       { cmd[1] = 0x10; cmd[0] = 0x00; }       /* STAT A */
    else                { cmd[1] = 0x10; cmd[0] = 0x00; }       /* 默认 STAT A */

    cmd_pec = pec15_calc(cmd, 2);
    cmd[2] = (u8)(cmd_pec >> 8);
    cmd[3] = (u8)(cmd_pec);
    cs_low();
    spi_write_read(cmd, 4, data, (REG_LEN * total_ic));
    cs_high();
}

/* ---- 寄存器清除命令（Datasheet P61）------------------------------------*/

/**
 * @brief CLRCELL — 清除电芯电压寄存器（全部置 0xFF）
 */
void LTC681x_clrcell()
{
    u8 cmd[2] = {0x07, 0x11};
    cmd_68(cmd);
}

/**
 * @brief CLRAUX — 清除 GPIO 辅助寄存器
 */
void LTC681x_clraux()
{
    u8 cmd[2] = {0x07, 0x12};
    cmd_68(cmd);
}

/**
 * @brief CLRSTAT — 清除状态寄存器
 */
void LTC681x_clrstat()
{
    u8 cmd[2] = {0x07, 0x13};
    cmd_68(cmd);
}

/* ---- LTC6813 专属功能 -----------------------------------------------------*/

/**
 * @brief 清除所有 IC 的 DCC 放电位 + 关闭放电定时器
 * @note  DCC1-12 → CFGA, DCC0/13-18 → CFGB
 *        DTMEN = 0 关闭放电监控
 */
void LTC681x_clear_discharge(u8 total_ic, cell_asic *ic)
{
    for (int i = 0; i < total_ic; i++)
    {
        ic[i].config.tx_data[4] = 0;                                  /* DCC1-8 = 0 */
        ic[i].config.tx_data[5] = 0;                                  /* DCC9-12 = 0, DCTO = 0 */
        ic[i].configb.tx_data[0] = ic[i].configb.tx_data[0] & (0x0F); /* DCC13-16 = 0 */
        ic[i].configb.tx_data[1] = ic[i].configb.tx_data[1] & (0xF0); /* DCC0/17/18/DTMEN = 0 */
    }
}

/**
 * @brief 初始化 CFGB 默认值
 * @note  tx_data[0]=0x0F：GPIO6-9 全部输出模式，其余位清零
 */
void LTC6813_init_cfgb(u8 total_ic, cell_asic *ic)
{
    for (u8 current_ic = 0; current_ic < total_ic; current_ic++)
    {
        for (int j = 0; j < 6; j++)
        {
            ic[current_ic].configb.tx_data[j] = 0;
        }
        ic[current_ic].configb.tx_data[0] = 0X0F; /* GPIO6-9 = 1 */
    }
}

/**
 * @brief 简化版 CFGA 设置（REFON + GPIO + UV/OV 清零）
 */
void LTC6813_set_cfgr(u8 nIC, cell_asic *ic, bool refon)
{
    LTC681x_set_cfgr_refon(nIC, ic, refon);
    LTC681x_set_cfgr_adcopt(nIC, ic, False);
    LTC681x_set_cfgr_gpio(nIC, ic);
    LTC681x_set_cfgr_uv(nIC, ic, 0);
    LTC681x_set_cfgr_ov(nIC, ic, 0);
}

/**
 * @brief 完整设置 CFGB
 */
void LTC6813_set_cfgrb(u8 nIC, cell_asic *ic, bool dtmen, bool gpiobits[4], bool dccbits[7])
{
    LTC6813_set_cfgrb_fdrf(nIC, ic, False);
    LTC6813_set_cfgrb_dtmen(nIC, ic, dtmen);
    LTC6813_set_cfgrb_ps(nIC, ic, 0);
    LTC6813_set_cfgrb_gpio_b(nIC, ic);
    LTC6813_set_cfgrb_dcc_b(nIC, ic, dccbits);
}

/**
 * @brief 设置 FDRF 位（CFGB1 bit6）— 强制数字冗余比较故障
 */
void LTC6813_set_cfgrb_fdrf(u8 nIC, cell_asic *ic, bool fdrf)
{
    if (fdrf)
        ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] | 0x40;
    else
        ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] & 0xBF;
}

/**
 * @brief 设置 DTMEN 位（CFGB1 bit3）— 放电定时器监控使能
 */
void LTC6813_set_cfgrb_dtmen(u8 nIC, cell_asic *ic, bool dtmen)
{
    if (dtmen)
        ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] | 0x08;
    else
        ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] & 0xF7;
}

/**
 * @brief 设置 PS[1:0] 位（CFGB1 bit[5:4]）— 数字冗余路径选择
 */
void LTC6813_set_cfgrb_ps(u8 nIC, cell_asic *ic, bool ps[])
{
    for (int i = 0; i < 2; i++)
    {
        if (ps[i])
            ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] | (0x01 << (i + 4));
        else
            ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] & (~(0x01 << (i + 4)));
    }
}

/**
 * @brief 设置 GPIO6-9 全部为输出模式（CFGB0 bit[3:0]）
 */
void LTC6813_set_cfgrb_gpio_b(u8 nIC, cell_asic *ic)
{
    for (int i = 0; i < 4; i++)
    {
        ic[nIC].configb.tx_data[0] = ic[nIC].configb.tx_data[0] | (0x01 << i);
    }
}

/**
 * @brief 设置 CFGB 扩展 DCC 位（DCC0, 13-18）
 * @note  DCC0      → CFGB1 bit2
 *        DCC13-16  → CFGB0 bit[7:4]
 *        DCC17-18  → CFGB1 bit[1:0]
 */
void LTC6813_set_cfgrb_dcc_b(u8 nIC, cell_asic *ic, bool dccbits[])
{
    for (int i = 0; i < 7; i++)
    {
        if (i == 0)
        { /* DCC0 → bit2 */
            if (dccbits[i])
                ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] | 0x04;
            else
                ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] & 0xFB;
        }
        if (i > 0 && i < 5)
        { /* DCC13-16 → bit[7:4] */
            if (dccbits[i])
                ic[nIC].configb.tx_data[0] = ic[nIC].configb.tx_data[0] | (0x01 << (i + 3));
            else
                ic[nIC].configb.tx_data[0] = ic[nIC].configb.tx_data[0] & (~(0x01 << (i + 3)));
        }
        if (i > 4 && i < 7)
        { /* DCC17-18 → bit[1:0] */
            if (dccbits[i])
                ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] | (0x01 << (i - 5));
            else
                ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] & (~(0x01 << (i - 5)));
        }
    }
}

/**
 * @brief 设置指定电芯的 DCC 位为 1
 * @param i     IC 序号
 * @param Cell  电芯编号（0-17，0 = 最低电位电芯）
 * @param ic    IC 数据数组
 * @note  Cell 0-7   → CFGA tx_data[4]
 *        Cell 8-11  → CFGA tx_data[5] bit[3:0]
 *        Cell 12-15 → CFGB tx_data[0] bit[7:4]
 *        Cell 16-17 → CFGB tx_data[1] bit[1:0]
 */
void LTC6813_set_discharge(u8 i, u8 Cell, cell_asic *ic)
{
    if (Cell < 8)
    {
        ic[i].config.tx_data[4] = ic[i].config.tx_data[4] | (1 << (Cell));
    }
    else if (Cell < 12)
    {
        ic[i].config.tx_data[5] = ic[i].config.tx_data[5] | (1 << (Cell - 8));
    }
    else if (Cell < 16)
    {
        ic[i].configb.tx_data[0] = ic[i].configb.tx_data[0] | (1 << (Cell - 8));
    }
    else if (Cell < 18)
    {
        ic[i].configb.tx_data[1] = ic[i].configb.tx_data[1] | (1 << (Cell - 16));
    }
}

/**
 * @brief MUTE — 暂停所有 DCC 放电
 * @note  ADC 测量前调用，防止均衡电流干扰电压采集
 */
void LTC6813_mute()
{
    u8 cmd[2] = {0x00, 0x28};
    cmd_68(cmd);
}

/**
 * @brief UNMUTE — 恢复 DCC 放电
 */
void LTC6813_unmute()
{
    u8 cmd[2] = {0x00, 0x29};
    cmd_68(cmd);
}

/* ---- CFGA/CFGB 读写 -------------------------------------------------------*/

/**
 * @brief 写 CFGA — 将 ic[].config.tx_data[] 批量写入硬件寄存器
 * @note  调用前需先配置好 tx_data（通过 LTC681x_init_cfg / LTC6813_set_cfgr 等）
 */
void LTC6813_wrcfg(u8 total_ic, cell_asic ic[])
{
    u8 cmd[2] = {0x00, 0x01}; /* WRCFGA */
    u8 write_buffer[256];
    u8 write_count = 0;
    u8 c_ic = 0;
    for (u8 current_ic = 0; current_ic < total_ic; current_ic++)
    {
        c_ic = current_ic;
        for (u8 data = 0; data < 6; data++)
        {
            write_buffer[write_count] = ic[c_ic].config.tx_data[data];
            write_count++;
        }
    }
    write_68(total_ic, cmd, write_buffer);
}

/**
 * @brief 写 CFGB — 将 ic[].configb.tx_data[] 批量写入硬件寄存器
 */
void LTC6813_wrcfgb(u8 total_ic, cell_asic ic[])
{
    u8 cmd[2] = {0x00, 0x24}; /* WRCFGB */
    u8 write_buffer[256];
    u8 write_count = 0;
    u8 c_ic = 0;
    for (u8 current_ic = 0; current_ic < total_ic; current_ic++)
    {
        c_ic = current_ic;
        for (u8 data = 0; data < 6; data++)
        {
            write_buffer[write_count] = ic[c_ic].configb.tx_data[data];
            write_count++;
        }
    }
    write_68(total_ic, cmd, write_buffer);
}

/**
 * @brief 读 CFGA — 读回硬件寄存器值存入 ic[].config.rx_data[]
 * @return PEC 错误数
 */
int8_t LTC6813_rdcfg(u8 total_ic, cell_asic ic[])
{
    u8 cmd[2] = {0x00, 0x02}; /* RDCFGA */
    u8 read_buffer[256];
    int8_t pec_error = 0;
    u16 data_pec;
    u16 calc_pec;
    u8 c_ic = 0;
    pec_error = read_68(total_ic, cmd, read_buffer);
    for (u8 current_ic = 0; current_ic < total_ic; current_ic++)
    {
        c_ic = current_ic;
        for (int byte = 0; byte < 8; byte++)
        {
            ic[c_ic].config.rx_data[byte] = read_buffer[byte + (8 * current_ic)];
        }
        calc_pec = pec15_calc(&read_buffer[8 * current_ic], 6);
        data_pec = read_buffer[7 + (8 * current_ic)] | (read_buffer[6 + (8 * current_ic)] << 8);
        if (calc_pec != data_pec)
            ic[c_ic].config.rx_pec_match = 1;
        else
            ic[c_ic].config.rx_pec_match = 0;
    }
    LTC681x_check_pec(total_ic, cfgr, ic);
    return (pec_error);
}

/**
 * @brief 读 CFGB — 读回硬件寄存器值存入 ic[].configb.rx_data[]
 * @return PEC 错误数
 */
int8_t LTC681x_rdcfgb(u8 total_ic, cell_asic ic[])
{
    u8 cmd[2] = {0x00, 0x26}; /* RDCFGB */
    u8 read_buffer[256];
    int8_t pec_error = 0;
    u16 data_pec;
    u16 calc_pec;
    u8 c_ic = 0;
    pec_error = read_68(total_ic, cmd, read_buffer);
    for (u8 current_ic = 0; current_ic < total_ic; current_ic++)
    {
        c_ic = current_ic;
        for (int byte = 0; byte < 8; byte++)
        {
            ic[c_ic].configb.rx_data[byte] = read_buffer[byte + (8 * current_ic)];
        }
        calc_pec = pec15_calc(&read_buffer[8 * current_ic], 6);
        data_pec = read_buffer[7 + (8 * current_ic)] | (read_buffer[6 + (8 * current_ic)] << 8);
        if (calc_pec != data_pec)
            ic[c_ic].configb.rx_pec_match = 1;
        else
            ic[c_ic].configb.rx_pec_match = 0;
    }
    LTC681x_check_pec(total_ic, CFGRB, ic);
    return (pec_error);
}
