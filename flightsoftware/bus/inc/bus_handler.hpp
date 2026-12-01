#pragma once

#include "FreeRTOS.h"
#include "ibus.hpp"
#include "main.h"
#include "queue.h"
#include "semphr.h"

enum class CommBusType { kSPI = 0 };

enum class BusRequestType { kTxRx = 0, kTx = 1, kRx = 2 };

struct BusRequest {
    uint8_t* tx_buffer = nullptr;
    size_t tx_length = 0;
    uint8_t* rx_buffer = nullptr;
    size_t rx_length = 0;
    uint32_t timeout;

    BusRequestType comm_type;
    uint8_t comm_data_type;
};

enum SPIDeviceID : uint8_t { kIMU = 0, kBarometer = 1 };

struct SPIBusRequest {
    SPIDeviceID id;
    BusRequest bus_request;

    GPIO_TypeDef* gpio_port;
    uint16_t cs_pin;
};

enum I2CDeviceID : uint8_t { kGPS = 0 };

struct I2CBusRequest {
    I2CDeviceID id;
    BusRequest bus_request;
};

class BusHandler {
   public:
    explicit BusHandler(IBus* bus) : bus_(bus) {}

    // Functions for processing bus requests, different per handler

    virtual void execute() = 0;
    virtual IBus::CommStatus finishDMARequest() = 0;

    virtual void giveRequestSemaphore() = 0;

    QueueHandle_t request_queue_ = nullptr;

   protected:
    IBus* bus_;

    StaticQueue_t queue_control_block_;
    // Make sure to use and implement this in child bus handlers!!
    // constexpr static uint8_t kQueueSize = {size};
    // uint8_t queue_storage_[kQueueSize * sizeof({type}BusRequest)];

    SemaphoreHandle_t request_semaphore_ = nullptr;
    StaticSemaphore_t request_semaphore_buffer_;

    // Make sure to use this in child bus handlers!!!
    // {type}BusRequest* current_request_ = nullptr;
};