/*
 * RTCtime.c
 *
 *  Created on: 2026年6月20日
 *      Author: yybcy
 */


#include "RTCtime.h"

// 辅助函数：BCD <-> 十进制
static uint8_t bcd2dec(uint8_t bcd) {
    return ((bcd >> 4) * 10) + (bcd & 0x0F);
}
static uint8_t dec2bcd(uint8_t dec) {
    return ((dec / 10) << 4) | (dec % 10);
}

// 内部函数：等待 EEPROM 忙结束
static HAL_StatusTypeDef RV3028_WaitEEBusy(I2C_HandleTypeDef *hi2c, uint32_t timeout_ms) {
    uint8_t status;
    while (timeout_ms--) {
        if (HAL_I2C_Mem_Read(hi2c, RV3028_I2C_ADDR_R, RV3028_REG_STATUS, I2C_MEMADD_SIZE_8BIT, &status, 1, 100) != HAL_OK)
            return HAL_ERROR;
        if ((status & STATUS_EEBUSY) == 0) return HAL_OK;
        HAL_Delay(1);
    }
    return HAL_TIMEOUT;
}

// 内部函数：禁用自动刷新
static HAL_StatusTypeDef RV3028_DisableAutoRefresh(I2C_HandleTypeDef *hi2c) {
    uint8_t ctrl1;
    HAL_StatusTypeDef ret;
    ret = HAL_I2C_Mem_Read(hi2c, RV3028_I2C_ADDR_R, RV3028_REG_CTRL1, I2C_MEMADD_SIZE_8BIT, &ctrl1, 1, 100);
    if (ret != HAL_OK) return ret;
    ctrl1 |= CTRL1_EERD;
    return HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_CTRL1, I2C_MEMADD_SIZE_8BIT, &ctrl1, 1, 100);
}

// 内部函数：启用自动刷新
static HAL_StatusTypeDef RV3028_EnableAutoRefresh(I2C_HandleTypeDef *hi2c) {
    uint8_t ctrl1;
    HAL_StatusTypeDef ret;
    ret = HAL_I2C_Mem_Read(hi2c, RV3028_I2C_ADDR_R, RV3028_REG_CTRL1, I2C_MEMADD_SIZE_8BIT, &ctrl1, 1, 100);
    if (ret != HAL_OK) return ret;
    ctrl1 &= ~CTRL1_EERD;
    return HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_CTRL1, I2C_MEMADD_SIZE_8BIT, &ctrl1, 1, 100);
}

// ==================== 1. 时间读取 ====================
HAL_StatusTypeDef RV3028_ReadTime(I2C_HandleTypeDef *hi2c, uint8_t *sec, uint8_t *min, uint8_t *hour, uint8_t *wday) {
    uint8_t data[4];
    HAL_StatusTypeDef ret;
    // 从秒寄存器连续读取4字节：秒、分、时、星期
    ret = HAL_I2C_Mem_Read(hi2c, RV3028_I2C_ADDR_R, RV3028_REG_SEC, I2C_MEMADD_SIZE_8BIT, data, 4, 100);
    if (ret != HAL_OK) return ret;
    *sec  = bcd2dec(data[0]);
    *min  = bcd2dec(data[1]);
    *hour = bcd2dec(data[2] & 0x3F); // 屏蔽可能的AM/PM位（24小时制默认）
    *wday = data[3] & 0x07;          // 低3位为星期值 0~6
    return HAL_OK;
}

// ==================== 2. 时间写入 ====================
HAL_StatusTypeDef RV3028_WriteTime(I2C_HandleTypeDef *hi2c, uint8_t sec, uint8_t min, uint8_t hour, uint8_t wday) {
    uint8_t data[4];
    data[0] = dec2bcd(sec % 60);
    data[1] = dec2bcd(min % 60);
    data[2] = dec2bcd(hour % 24);   // 假设24小时制
    data[3] = wday & 0x07;          // 只使用低3位
    // 连续写入秒、分、时、星期
    return HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_SEC, I2C_MEMADD_SIZE_8BIT, data, 4, 100);
}

// ==================== 3. 闹钟设置（分、时、星期/日期）====================
HAL_StatusTypeDef RV3028_SetAlarm(I2C_HandleTypeDef *hi2c, uint8_t min, uint8_t hour, uint8_t wday_or_date, uint8_t use_date) {
    uint8_t buf;
    HAL_StatusTypeDef ret;

    // 3.1 写入闹钟分钟（AE_M=0 使能分钟匹配）
    buf = dec2bcd(min % 60) & ~ALM_AE_M;
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_ALM_MIN, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // 3.2 写入闹钟小时（AE_H=0）
    buf = dec2bcd(hour % 24) & ~ALM_AE_H;
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_ALM_HOUR, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // 3.3 写入星期/日期闹钟
    // 若 use_date=1 则日期匹配，否则星期匹配（需要设置 WADA 位）
    // WADA 位在 Control 1 的 bit5
    ret = HAL_I2C_Mem_Read(hi2c, RV3028_I2C_ADDR_R, RV3028_REG_CTRL1, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;
    if (use_date) buf |= (1 << 5);   // WADA=1 日期
    else          buf &= ~(1 << 5);  // WADA=0 星期
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_CTRL1, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // 写入闹钟值（AE_WD=0 使能匹配）
    if (use_date) {
        // 日期值 1~31，BCD
        buf = dec2bcd(wday_or_date % 32) & ~ALM_AE_WD;
    } else {
        // 星期值 0~6，直接二进制（低3位）
        buf = (wday_or_date & 0x07) & ~ALM_AE_WD;
    }
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_ALM_WD, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // 3.4 清除旧闹钟标志 AF
    ret = HAL_I2C_Mem_Read(hi2c, RV3028_I2C_ADDR_R, RV3028_REG_STATUS, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;
    buf &= ~STATUS_AF;
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_STATUS, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // 3.5 使能闹钟中断（AIE=1）
    ret = HAL_I2C_Mem_Read(hi2c, RV3028_I2C_ADDR_R, RV3028_REG_CTRL2, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;
    buf |= CTRL2_AIE;
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_CTRL2, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    return ret;
}

/**
 * @brief 设置每日闹钟（每天固定时、分触发）
 * @param hi2c   I2C 句柄
 * @param min    分钟 (0~59)
 * @param hour   小时 (0~23, 24小时制)
 * @retval HAL_OK 成功
 * @note 该函数自动使能闹钟中断（AIE=1），并清除旧标志。
 *       每日闹钟忽略星期和日期，每天指定时间都会触发。
 */
HAL_StatusTypeDef RV3028_SetDailyAlarm(I2C_HandleTypeDef *hi2c, uint8_t min, uint8_t hour) {
    uint8_t buf;
    HAL_StatusTypeDef ret;

    // 1. 写入闹钟分钟（AE_M=0 使能分钟匹配）
    buf = dec2bcd(min % 60) & ~ALM_AE_M;
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_ALM_MIN, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // 2. 写入闹钟小时（AE_H=0）
    buf = dec2bcd(hour % 24) & ~ALM_AE_H;
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_ALM_HOUR, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // 3. 写入星期/日期闹钟寄存器：设置 AE_WD=1（禁用星期/日期匹配）
    //    WADA 位（Control 1 的 bit5）在此无效，因为 AE_WD 已禁用匹配。
    //    只需保留 AE_WD=1，其余位（低6位）任意（建议写0）。
    buf = ALM_AE_WD;   // 仅 bit7=1，其余为0
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_ALM_WD, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // 4. 清除旧的闹钟标志 AF（释放 INT 引脚）
    ret = HAL_I2C_Mem_Read(hi2c, RV3028_I2C_ADDR_R, RV3028_REG_STATUS, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;
    buf &= ~STATUS_AF;
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_STATUS, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // 5. 使能闹钟中断（AIE=1）
    ret = HAL_I2C_Mem_Read(hi2c, RV3028_I2C_ADDR_R, RV3028_REG_CTRL2, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;
    buf |= CTRL2_AIE;
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_CTRL2, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);

    return ret;
}

// 在 rv3028.c 中添加函数实现

/**
 * @brief 清除闹钟中断标志（并可选禁用中断）
 * @param hi2c                I2C 句柄
 * @param disable_interrupt   0：仅清除 AF 标志（释放 INT 引脚）
 *                            1：清除 AF 标志，同时将 AIE 置 0（禁止后续闹钟触发中断）
 * @retval HAL_OK 成功
 * @note  无论 AIE 为何值，只要 AF=1，INT 引脚就会持续拉低。
 *        清除 AF (写0) 是释放 INT 引脚的必要条件。
 */
HAL_StatusTypeDef RV3028_ClearAlarm(I2C_HandleTypeDef *hi2c, uint8_t disable_interrupt) {
    uint8_t buf;
    HAL_StatusTypeDef ret;

    // ========== 1. 读取当前状态寄存器 (0x0E) ==========
    ret = HAL_I2C_Mem_Read(hi2c, RV3028_I2C_ADDR_R, RV3028_REG_STATUS, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // ========== 2. 清除 AF 位 (Bit 3) ==========
    buf &= ~STATUS_AF;  // STATUS_AF 已在头文件中定义为 (1 << 3)

    // ========== 3. 写回状态寄存器（此操作立即释放 INT 引脚） ==========
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_STATUS, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // ========== 4. (可选) 禁用闹钟中断使能位 AIE ==========
    if (disable_interrupt) {
        ret = HAL_I2C_Mem_Read(hi2c, RV3028_I2C_ADDR_R, RV3028_REG_CTRL2, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
        if (ret != HAL_OK) return ret;
        buf &= ~CTRL2_AIE;  // AIE = 0，后续闹钟匹配不再触发 INT 低电平
        ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_CTRL2, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    }

    return ret;
}

// ==================== 4. 涓流充电永久写入 ====================
HAL_StatusTypeDef RV3028_WriteTrickleCharger_Permanent(I2C_HandleTypeDef *hi2c, uint8_t enable, uint8_t resistor_code) {
    uint8_t buf;
    HAL_StatusTypeDef ret;

    // 禁用自动刷新
    ret = RV3028_DisableAutoRefresh(hi2c);
    if (ret != HAL_OK) return ret;

    // 读取备份寄存器
    ret = HAL_I2C_Mem_Read(hi2c, RV3028_I2C_ADDR_R, RV3028_REG_EEPROM_BACKUP, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // 修改 TCE 和 TCR
    if (enable) buf |= EEPROM_BACKUP_TCE;
    else        buf &= ~EEPROM_BACKUP_TCE;
    buf &= ~EEPROM_BACKUP_TCR_MASK;
    buf |= (resistor_code & 0x03);

    // 写回 RAM
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_EEPROM_BACKUP, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // 执行 UPDATE 命令
    buf = 0x00;
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_EE_CMD, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;
    buf = 0x11;
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_EE_CMD, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // 等待烧录完成
    ret = RV3028_WaitEEBusy(hi2c, 100);
    if (ret != HAL_OK) return ret;

    // 重新启用自动刷新
    return RV3028_EnableAutoRefresh(hi2c);
}

// ==================== 5. 永久关闭 CLKOUT ====================
HAL_StatusTypeDef RV3028_DisableCLKOUT_Permanent(I2C_HandleTypeDef *hi2c) {
    uint8_t buf;
    HAL_StatusTypeDef ret;

    // 禁用自动刷新
    ret = RV3028_DisableAutoRefresh(hi2c);
    if (ret != HAL_OK) return ret;

    // 读取 CLKOUT 寄存器
    ret = HAL_I2C_Mem_Read(hi2c, RV3028_I2C_ADDR_R, RV3028_REG_EEPROM_CLKOUT, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // 清除 CLKOE，设置 FD=111
    buf &= ~EEPROM_CLKOUT_CLKOE;
    buf &= ~EEPROM_CLKOUT_FD_MASK;
    buf |= EEPROM_CLKOUT_FD_LOW;

    // 写回 RAM
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_EEPROM_CLKOUT, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // UPDATE
    buf = 0x00;
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_EE_CMD, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;
    buf = 0x11;
    ret = HAL_I2C_Mem_Write(hi2c, RV3028_I2C_ADDR_W, RV3028_REG_EE_CMD, I2C_MEMADD_SIZE_8BIT, &buf, 1, 100);
    if (ret != HAL_OK) return ret;

    // 等待
    ret = RV3028_WaitEEBusy(hi2c, 100);
    if (ret != HAL_OK) return ret;

    // 恢复自动刷新
    return RV3028_EnableAutoRefresh(hi2c);
}
