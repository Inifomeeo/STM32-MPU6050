/*
 * mpu6050.c
 *
 *  Created on: Jul 23, 2025
 *      Author: Inifome
 */

#include "mpu6050.h"

uint8_t MPU6050_Init(I2C_HandleTypeDef *hi2c)
{
    // uint8_t data = 0x01;

	HAL_StatusTypeDef status;
    uint8_t check, data;

	status = HAL_I2C_Mem_Read (hi2c, MPU6050_ADDR, REG_WHO_AM_I, 1, &check, 1, HAL_MAX_DELAY);  // read WHO_AM_I
	if (status != HAL_OK) return 0;

    if (check != 0x68) {  // 0x68 will be returned by the sensor if everything goes well
    	return 0;
    }

	data = 0x01;
	status = HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, REG_PWR_MGMT_1, 1, &data, 1, HAL_MAX_DELAY);
	if (status != HAL_OK) return 0;

	data = 0x07;
	status = HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, REG_SMPRT_DIV, 1, &data, 1, HAL_MAX_DELAY);
	if (status != HAL_OK) return 0;

	data = 0x00;
	status = HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, REG_ACCEL_CONFIG, 1, &data, 1, HAL_MAX_DELAY);
	if (status != HAL_OK) return 0;

	status = HAL_I2C_Mem_Write(hi2c, MPU6050_ADDR, REG_GYRO_CONFIG, 1, &data, 1, HAL_MAX_DELAY);
	if (status != HAL_OK) return 0;

    /*
     * Wake up device by clearing SLEEP bit
     * Also set CLKSEL to 001 to select "PLL with X axis gyroscope reference" as clock source
     *
     */

    return 1;
}

HAL_StatusTypeDef MPU6050_Read_All(I2C_HandleTypeDef *hi2c,
                                   int16_t *accel, int16_t *gyro, int16_t *temp)
{
    uint8_t raw[14];  // 6 Accelerometer + 2 Temperature + 6 Gyroscope

    // Read 14 bytes from the accelerometer, temperature and gyroscope registers
    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(hi2c, MPU6050_ADDR,
                                                REG_ACCEL_XOUT_H, 1,
                                                raw, 14, HAL_MAX_DELAY);
    if (status != HAL_OK) return status;

    accel[0] = (int16_t)(raw[0] << 8 | raw[1]);  // X
    accel[1] = (int16_t)(raw[2] << 8 | raw[3]);  // Y
    accel[2] = (int16_t)(raw[4] << 8 | raw[5]);  // Z

    *temp = (int16_t)(raw[6] << 8 | raw[7]);

    gyro[0] = (int16_t)(raw[8]  << 8 | raw[9]);   // X
    gyro[1] = (int16_t)(raw[10] << 8 | raw[11]);  // Y
    gyro[2] = (int16_t)(raw[12] << 8 | raw[13]);  // Z

    return HAL_OK;
}
