// #include "i2c_handler.hpp"

// #include "bus_handler.hpp"
// #include "ibus.hpp"
// #include "main.h"

// I2CHandler::I2CHandler(IBus* bus) : BusHandler(bus) {
//     request_queue_ = xQueueCreateStatic(kQueueSize, sizeof(I2CBusRequest),
//                                         queue_storage_,
//                                         &queue_control_block_);
//     request_semaphore_ =
//         xSemaphoreCreateBinaryStatic(&request_semaphore_buffer_);
// }

// void I2CHandler::execute() {
//     I2CBusRequest request;
//     if (xQueueReceive(request_queue_, &request, portMAX_DELAY)) {
//         processBusRequest(request);

//         if (xSemaphoreTake(request_semaphore_, pdMS_TO_TICKS(kTimeout_))) {
//             // We can reset fault status in here (or set a variable to
//             return)
//         } else {
//             // Handle fault status code
//         }

//         finishDMARequest();  // This MUST run, we have to set the gpio pin
//         high
//                              // after the transfer.
//     } else {
//     }
// }

// void I2CHandler::processBusRequest(I2CBusRequest& request) {
//     BusRequest& bus_request = request.bus_request;
//     current_request_ = &request;
//     switch (request.bus_request.comm_type) {
//         case BusRequestType::kTxRx:
//             bus_->transmitReceiveDMA(
//                 bus_request.tx_buffer, bus_request.tx_length,
//                 bus_request.rx_buffer, bus_request.rx_length);
//             break;
//         case BusRequestType::kTx:
//             bus_->transmitDMA(bus_request.tx_buffer, bus_request.tx_length);
//             break;
//         case BusRequestType::kRx:
//             bus_->receiveDMA(bus_request.rx_buffer, bus_request.rx_length);
//             break;
//     }
// }

// IBus::CommStatus I2CHandler::finishDMARequest() { return
// bus_->getDMAStatus(); }

// void I2CHandler::giveRequestSemaphore() {
//     BaseType_t xHigherPriorityTaskWoken = pdFALSE;

//     xSemaphoreGiveFromISR(request_semaphore_, &xHigherPriorityTaskWoken);

//     portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
// }

// bool I2CHandler::addRequestFromISR(const I2CBusRequest& bus_request) {
//     return xQueueSendFromISR(request_queue_, &bus_request, 0) == pdPASS;
// }

// bool I2CHandler::addRequest(const I2CBusRequest& bus_request) {
//     return xQueueSend(request_queue_, &bus_request, 0) == pdPASS;
// }