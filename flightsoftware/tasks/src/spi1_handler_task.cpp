// #include "spi1_handler_task.hpp"

// #include "bus_handler.hpp"
// #include "flightsoftware.hpp"
// #include "hardware.hpp"
// #include "imu.hpp"
// #include "spi_handler.hpp"

// void spi1TaskHandler(void* argument) {
//     // IMU
//     imu_status = imu.initialize();

//     if (imu_status != DeviceStatus::kOk) {
//         // Error
//     }

//     spi1_handler.execute();

//     imu_status = imu.setConfig(imu_config);

//     if (imu_status != DeviceStatus::kOk) {
//         // Error
//     }

//     // Barometer
//     baro_status = baro.initialize();
//     if (baro_status != DeviceStatus::kOk) {
//         // Error
//     } else {
//         xTaskNotify(BarometerTaskHandle, 0x01, eSetBits);
//     }

//     SPIBusRequest imu_request;
//     imu.getReadRequest(imu_request);
//     spi1_handler.addRequest(imu_request);

//     for (;;) {
//         spi1_handler.execute();

//         // Parsing happens after handler execution so we don't have a race
//         // condition with the rx buffers.
//         if (imu_data_ready) {
//             imu.parseData(imu_data);
//             imu_data_ready = false;
//         }

//         if (baro_data_ready) {
//             baro.parseData(baro_data);
//             baro_data_ready = false;
//         }
//     }
// }