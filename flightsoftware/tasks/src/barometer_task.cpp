// #include "barometer_task.hpp"

// #include "barometer.hpp"
// #include "bus_handler.hpp"
// #include "hardware.hpp"
// #include "spi_handler.hpp"

// void barometerTask(void* argument) {
//     TickType_t xFrequency = pdMS_TO_TICKS(10);  // 10 ms (temporary)

//     enum class BarometerState {
//         kConvertD1 = 0x00,
//         kReadD1 = 0x01,
//         kConvertD2 = 0x02,
//         kReadD2 = 0x03
//     };

//     BarometerState next_state = BarometerState::kConvertD2;

//     uint32_t notif_value = 0;
//     xTaskNotifyWait(0, UINT32_MAX, &notif_value, pdMS_TO_TICKS(100));
//     if (notif_value != 0x01) {
//         // Error
//     }

//     TickType_t xLastWakeTime = xTaskGetTickCount();
//     for (;;) {
//         SPIBusRequest baro_request;

//         switch (next_state) {
//             case BarometerState::kConvertD1:
//                 baro.getD1ConversionRequest(baro_request);
//                 next_state = BarometerState::kReadD1;
//                 xFrequency = pdMS_TO_TICKS(baro.getConvertTime() + 5);
//                 break;
//             case BarometerState::kReadD1:
//                 baro.getADCReadD1Request(baro_request);
//                 next_state = BarometerState::kConvertD2;
//                 xFrequency = pdMS_TO_TICKS(5);
//                 break;
//             case BarometerState::kConvertD2:
//                 baro.getD2ConversionRequest(baro_request);
//                 next_state = BarometerState::kReadD2;
//                 xFrequency = pdMS_TO_TICKS(baro.getConvertTime() + 5);
//                 break;
//             case BarometerState::kReadD2:
//                 baro.getADCReadD2Request(baro_request);
//                 next_state = BarometerState::kConvertD1;
//                 xFrequency = pdMS_TO_TICKS(5);
//                 break;
//         }

//         spi1_handler.addRequest(baro_request);

//         vTaskDelayUntil(&xLastWakeTime, xFrequency);
//     }
// }