# STM32 MPU6050

This project demonstrates how to interface the **MPU6050 6-axis IMU sensor** with the **STM32 Nucleo-F767ZI** board using **I2C**. It reads **accelerometer**, **gyroscope**, and **temperature** data, converts them to human-readable units, and transmits them over UART.

---

## Hardware Used

- STM32 Nucleo-F767ZI
- MPU6050 IMU

---

## Wiring

| MPU6050 | STM32F767ZI    | 
|---------|----------------|
| VCC     | 3.3V           |
| GND     | GND            |
| SDA     | PB9 (I2C1_SDA) |
| SCL     | PB8 (I2C1_SCL) |

---

## Features

- Initializes MPU6050 via I2C
- Clears sleep bit and sets clock source
- Performs burst read of sensor registers
- Converts:
  - Accelerometer: raw → `g`
  - Gyroscope: raw → `°/s`
  - Temperature: raw → `°C`
- Outputs via UART (USART3, 115200 baud)

---

## Output Sample

```
Accel: X = 0.02g Y = -0.98g Z = 9.81g
Gyro : X = 0.15°/s Y = 0.02°/s Z = 0.01°/s
Temp : 25.62°C
```

---

## Project Structure

```
MySTM32Project/
├── Core/
│   ├── Inc/
│   │   └── mpu6050.h
│   └── Src/
│       └── mpu6050.c
├── Drivers/
├── .gitignore
├── README.md
├── nucleo-f767zi-mpu-6050.ioc
└── ...
```

---

## How to Build & Flash

- Open `.ioc` in STM32CubeIDE
- Generate code
- Build project
- Flash using debugger

---

## Notes

- Accelerometer full scale range (default 2 g)
- Gyroscope full scale range (default 250 °/s)
- `MPU6050_Init()` returns 1 on success.
- If initialization fails, the code skips reads and transmits an error message.
- Uses a custom `FLOAT_TO_DECIMAL(x)` macro to print floats as `xx.yy` using `%u.%02u`.

---
