#include "interrupts.hpp"

#include "bus_handler.hpp"
#include "flightsoftware.hpp"
#include "gps.hpp"
#include "hardware.hpp"
#include "main.h"

extern "C" void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    // if (GPIO_Pin == IMU_INT1_Pin) {  // IMU ready
    //     SPIBusRequest imu_request;
    //     imu.getReadRequest(imu_request);
    //     spi1_handler.addRequestFromISR(imu_request);
    // } else if (GPIO_Pin == GPS_INT_Pin) {  // GPS Ready
    //     I2CBusRequest gps_request;
    //     gps.getBytesAvailableRequest(gps_request);
    //     i2c1_handler.addRequestFromISR(gps_request);
    // }
}

extern "C" void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef* hspi) {
    if (hspi->Instance == SPI1) {
        // SPIBusRequest request = spi1_handler.getCurrentRequest();
        // switch (request.id) {
        //     case kIMU:
        //         imu_data_ready = true;
        //         break;
        //     case kBarometer:
        //         baro_data_ready = true;
        //         break;
        // }

        // spi1_handler.giveRequestSemaphore();
    }
}

extern "C" void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef* hspi) {
    if (hspi->Instance == SPI1) {
        // spi1_handler.giveRequestSemaphore();
    }
}
extern "C" void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef* hspi) {
    if (hspi->Instance == SPI1) {
        // spi1_handler.giveRequestSemaphore();
    }
}

extern "C" void HAL_I2C_MemTxCpltCallback(I2C_HandleTypeDef* hi2c) {}
extern "C" void HAL_I2C_MemRxCpltCallback(I2C_HandleTypeDef* hi2c) {
    if (hi2c->Instance == I2C1) {
        // I2CBusRequest request = i2c1_handler.getCurrentRequest();
        // BusRequest bus_req = request.bus_request;
        // switch (request.id) {
        //     case kGPS:
        //         if (bus_req.comm_data_type ==
        //             static_cast<uint8_t>(GPSCommDataType::kGetBytes)) {
        //             gps_read_ready = true;
        //         } else if (bus_req.comm_data_type ==
        //                    static_cast<uint8_t>(GPSCommDataType::kRead)) {
        //             gps_data_ready = true;
        //         }
        //         break;
        // }
    }
}