#include "flightsoftware.hpp"

#include "barometer.hpp"
#include "bus_handler.hpp"
#include "hardware.hpp"
#include "idevice.hpp"
#include "imu.hpp"
#include "interrupts.hpp"
#include "main.h"
#include "spi_handler.hpp"
#include "stm32_spi_bus.hpp"

// IMUData imu_data{};
// bool imu_data_ready = false;

// BarometerData baro_data{};
// bool baro_data_ready = false;

// GPSData gps_data{};
// bool gps_read_ready = false;
// bool gps_data_ready = false;

// DeviceStatus imu_status = DeviceStatus::kNone;
// DeviceStatus baro_status = DeviceStatus::kNone;
// DeviceStatus gps_status = DeviceStatus::kNone;