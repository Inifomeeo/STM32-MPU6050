/*
 * mpu6050.h
 *
 *  Created on: Jul 23, 2025
 *      Author: Inifome
 */

#ifndef INC_MPU6050_H_
#define INC_MPU6050_H_

#include "stm32f7xx_hal.h"

static const uint8_t MPU6050_ADDR = 0x68 << 1; // 7-bit address shifted to make it 8-bit for HAL
static const uint8_t REG_WHO_AM_I = 0x75;
static const uint8_t REG_PWR_MGMT_1 = 0x6B;
static const uint8_t REG_SMPRT_DIV = 0x19;
static const uint8_t REG_GYRO_CONFIG = 0x1B;
static const uint8_t REG_ACCEL_CONFIG = 0x1C;
static const uint8_t REG_ACCEL_XOUT_H = 0x3B;

uint8_t MPU6050_Init(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef MPU6050_Read_All(I2C_HandleTypeDef *hi2c,
                                   int16_t *accel, int16_t *gyro, int16_t *temp);

#endif /* INC_MPU6050_H_ */
