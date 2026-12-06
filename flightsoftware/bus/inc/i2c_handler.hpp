// #pragma once

// #include "bus_handler.hpp"
// #include "ibus.hpp"
// class I2CHandler : public BusHandler {
//    public:
//     explicit I2CHandler(IBus* bus);

//     void execute() override;
//     IBus::CommStatus finishDMARequest() override;

//     bool addRequestFromISR(const I2CBusRequest& bus_request);
//     bool addRequest(const I2CBusRequest& bus_request);

//     void processBusRequest(I2CBusRequest& bus_request);

//     void giveRequestSemaphore() override;

//     I2CBusRequest getCurrentRequest() { return *current_request_; }

//    private:
//     constexpr static uint8_t kQueueSize = 10;
//     uint8_t queue_storage_[kQueueSize * sizeof(I2CBusRequest)];

//     I2CBusRequest* current_request_ = nullptr;
//     uint8_t kTimeout_ = 100;  // 100 ms
// };