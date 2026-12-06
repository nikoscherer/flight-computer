// #pragma once

// #include "FreeRTOS.h"
// #include "ibus.hpp"
// #include "main.h"
// #include "queue.h"
// #include "semphr.h"

// class QSPIBusHandler {
//    public:
//     explicit QSPIHandler(IBus* bus);

//     void execute() override;
//     IBus::CommStatus finishDMARequest() override;

//     bool addRequestFromISR(const SPIBusRequest& bus_request);
//     bool addRequest(const SPIBusRequest& bus_request);

//     void processBusRequest(SPIBusRequest& bus_request);

//     void giveRequestSemaphore() override;

//     SPIBusRequest getCurrentRequest() { return *current_request_; }

//    protected:
//     IBus* bus_;

//     StaticQueue_t queue_control_block_;
//     constexpr static uint8_t kQueueSize = 3;
//     uint8_t queue_storage_[kQueueSize * sizeof(SPIBusRequest)];

//     SemaphoreHandle_t request_semaphore_ = nullptr;
//     StaticSemaphore_t request_semaphore_buffer_;

//     SPIBusRequest* current_request_ = nullptr;
// };