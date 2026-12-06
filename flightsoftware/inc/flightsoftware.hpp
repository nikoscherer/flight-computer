#pragma once

#include "FreeRTOS.h"
#include "barometer.hpp"
#include "gps.hpp"
#include "imu.hpp"
#include "main.h"
#include "task.h"

#ifdef __cplusplus
extern "C" {
#endif

extern TaskHandle_t I2C1TaskHandle;
// extern TaskHandle_t QSPITaskHandle;
extern TaskHandle_t BarometerTaskHandle;

// extern IMUData imu_data;
// extern bool imu_data_ready;
// extern DeviceStatus imu_status;

// extern BarometerData baro_data;
// extern bool baro_data_ready;
// extern DeviceStatus baro_status;

// extern GPSData gps_data;
// extern bool gps_read_ready;
// extern bool gps_data_ready;
// extern DeviceStatus gps_status;

#ifdef __cplusplus
}
#endif