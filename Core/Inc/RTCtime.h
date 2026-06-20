/*
 * RTCtime.h
 *
 *  Created on: 2026年6月20日
 *      Author: yybcy
 */

#ifndef INC_RTCTIME_H_
#define INC_RTCTIME_H_

#include "main.h"  // 根据实际MCU系列替换头文件

#ifndef RV3028_H
#define RV3028_H

#include "main.h"  // 根据实际 MCU 替换

// I2C 地址
#define RV3028_I2C_ADDR_W  0xA4
#define RV3028_I2C_ADDR_R  0xA5

// 寄存器地址
#define RV3028_REG_SEC         0x00
#define RV3028_REG_MIN         0x01
#define RV3028_REG_HOUR        0x02
#define RV3028_REG_WEEKDAY     0x03
#define RV3028_REG_DATE        0x04
#define RV3028_REG_MONTH       0x05
#define RV3028_REG_YEAR        0x06

#define RV3028_REG_ALM_MIN     0x07
#define RV3028_REG_ALM_HOUR    0x08
#define RV3028_REG_ALM_WD      0x09

#define RV3028_REG_STATUS      0x0E
#define RV3028_REG_CTRL1       0x0F
#define RV3028_REG_CTRL2       0x10
#define RV3028_REG_CLKINT_MASK 0x12

#define RV3028_REG_EE_CMD      0x27
#define RV3028_REG_EEPROM_CLKOUT  0x35
#define RV3028_REG_EEPROM_BACKUP  0x37

// 位定义
#define STATUS_AF              (1 << 3)
#define STATUS_EEBUSY          (1 << 7)
#define CTRL1_EERD             (1 << 3)
#define CTRL2_AIE              (1 << 3)
#define CTRL2_UIE              (1 << 5)   // 可选

#define ALM_AE_M               (1 << 7)
#define ALM_AE_H               (1 << 7)
#define ALM_AE_WD              (1 << 7)

#define EEPROM_CLKOUT_CLKOE    (1 << 7)
#define EEPROM_CLKOUT_FD_MASK  0x07
#define EEPROM_CLKOUT_FD_LOW   0x07

#define EEPROM_BACKUP_TCE      (1 << 5)
#define EEPROM_BACKUP_TCR_MASK 0x03

// 公开函数
HAL_StatusTypeDef RV3028_ReadTime(I2C_HandleTypeDef *hi2c, uint8_t *sec, uint8_t *min, uint8_t *hour, uint8_t *wday);
HAL_StatusTypeDef RV3028_WriteTime(I2C_HandleTypeDef *hi2c, uint8_t sec, uint8_t min, uint8_t hour, uint8_t wday);
HAL_StatusTypeDef RV3028_SetAlarm(I2C_HandleTypeDef *hi2c, uint8_t min, uint8_t hour, uint8_t wday_or_date, uint8_t use_date);
HAL_StatusTypeDef RV3028_SetDailyAlarm(I2C_HandleTypeDef *hi2c, uint8_t min, uint8_t hour);
HAL_StatusTypeDef RV3028_ClearAlarm(I2C_HandleTypeDef *hi2c, uint8_t disable_interrupt);
HAL_StatusTypeDef RV3028_WriteTrickleCharger_Permanent(I2C_HandleTypeDef *hi2c, uint8_t enable, uint8_t resistor_code);
HAL_StatusTypeDef RV3028_DisableCLKOUT_Permanent(I2C_HandleTypeDef *hi2c);

#endif

#endif /* INC_RTCTIME_H_ */
