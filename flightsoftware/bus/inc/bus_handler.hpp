#pragma once

#include <cstddef>
#include <cstdint>
#include <type_traits>

#include "FreeRTOS.h"
#include "ibus.hpp"
#include "main.h"
#include "queue.h"
#include "semphr.h"

enum class BusType : uint8_t { kI2C = 0, kSPI = 1, kQSPI = 2, kUART = 3 };
enum class CommType : uint8_t { kTxRx = 0, kTx = 1, kRx = 2 };

struct BusRequest {
    uint8_t* tx_buffer;
    size_t tx_length;
    uint8_t* rx_buffer;
    size_t rx_length;

    CommType comm_type;      // TxRx / Tx / Rx
    uint8_t comm_operation;  // The operation being done, ex: read, setting ODR,
                             // etc.
    uint8_t device_id;  // device id, ex: IMU = 0x00, Barometer = 0x01, etc.

    uint32_t timeout_ms;
};

// I2CBusRequest

struct SPIBusRequest : public BusRequest {
    GPIO_TypeDef* gpio_port;  // GPIO port of the chip select pin
    uint16_t cs_pin;          // chip select pin
};

// QSPIBusRequest

// UARTBusRequest

enum class RequestStatus : uint8_t {
    kComplete,
    kError,
    kQueueTimeout,      // When the queue receives no incoming requests
    kSemaphoreTimeout,  // When the complete callback semaphore doesn't get
                        // given after set timeout
};

/**
 * @brief Handles queued bus transactions.
 *
 * @tparam Q_SIZE Maximum number of bus requests that can be stored.
 * @tparam REQ_TYPE Type of bus request used in the queue (BusRequest child).
 */
template <size_t Q_SIZE, typename REQ_TYPE>
class BusHandler {
    static_assert(std::is_base_of_v<BusRequest, REQ_TYPE> &&
                      !std::is_same_v<BusRequest, REQ_TYPE>,
                  "REQ_TYPE must be only derived from BusRequest");

   public:
    explicit BusHandler(IBus* bus, uint64_t queue_timeout_ms);

    /**
     * @brief Executes the next bus request in queue.
     * @return Returns the status of the request.
     */
    RequestStatus execute();

    bool giveRequestSemaphoreFromISR();
    void giveRequestSemaphore();

    bool addRequestFromISR(const REQ_TYPE& request);
    bool addRequest(const REQ_TYPE& request);

    REQ_TYPE getCurrentRequest();

   private:
    IBus* bus_;

    REQ_TYPE current_request_;

    QueueHandle_t request_queue_;
    uint8_t queue_storage_[Q_SIZE * sizeof(REQ_TYPE)];
    StaticQueue_t queue_control_block_;

    SemaphoreHandle_t request_semaphore_;
    StaticSemaphore_t request_semaphore_buffer_;

    uint64_t queue_timeout_ms_;

    IBus::CommStatus startBusRequest(REQ_TYPE& request);
    IBus::CommStatus finishBusRequest();
};

// #include "FreeRTOS.h"
// #include "ibus.hpp"
// #include "main.h"
// #include "queue.h"
// #include "semphr.h"

// enum class CommBusType { kSPI = 0 };

// enum class BusRequestType { kTxRx = 0, kTx = 1, kRx = 2 };

// struct BusRequest {
//     uint8_t* tx_buffer = nullptr;
//     size_t tx_length = 0;
//     uint8_t* rx_buffer = nullptr;
//     size_t rx_length = 0;
//     uint32_t timeout;

//     BusRequestType comm_type;
//     uint8_t comm_data_type;
// };

// enum SPIDeviceID : uint8_t { kIMU = 0, kBarometer = 1 };

// struct SPIBusRequest {
//     SPIDeviceID id;
//     BusRequest bus_request;

//     GPIO_TypeDef* gpio_port;
//     uint16_t cs_pin;
// };

// enum I2CDeviceID : uint8_t { kGPS = 0 };

// struct I2CBusRequest {
//     I2CDeviceID id;
//     BusRequest bus_request;
// };

// class BusHandler {
//    public:
//     explicit BusHandler(IBus* bus) : bus_(bus) {}

//     // Functions for processing bus requests, different per handler

//     virtual void execute() = 0;
//     virtual IBus::CommStatus finishDMARequest() = 0;

//     virtual void giveRequestSemaphore() = 0;

//     QueueHandle_t request_queue_ = nullptr;

//    protected:
//     IBus* bus_;

//     StaticQueue_t queue_control_block_;
//     // Make sure to use and implement this in child bus handlers!!
//     // constexpr static uint8_t kQueueSize = {size};
//     // uint8_t queue_storage_[kQueueSize * sizeof({type}BusRequest)];

//     SemaphoreHandle_t request_semaphore_ = nullptr;
//     StaticSemaphore_t request_semaphore_buffer_;

//     // Make sure to use this in child bus handlers!!!
//     // {type}BusRequest* current_request_ = nullptr;
// };