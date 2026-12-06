// #include "i2c1_handler_task.hpp"

// #include "bus_handler.hpp"
// #include "flightsoftware.hpp"
// #include "hardware.hpp"
// #include "imu.hpp"

// enum class GPSNotify : uint8_t { kReadReady = 0x01, kDataReady = 0x02 };

// void i2c1TaskHandler(void* argument) {
//     // Initialize GPS
//     gps_status = gps.initialize();
//     vTaskDelay(pdMS_TO_TICKS(100));

//     for (;;) {
//         i2c1_handler.execute();

//         if (gps_read_ready) {
//             I2CBusRequest gps_request;
//             gps.getReadRequest(gps_request);
//             i2c1_handler.addRequest(gps_request);
//             gps_read_ready = false;
//         }

//         if (gps_data_ready) {
//             gps.parseData(gps_data);
//             gps_data_ready = false;
//         }
//     }
// }