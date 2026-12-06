#include "bus_handler.hpp"

#include <type_traits>

#include "ibus.hpp"
#include "portmacro.h"
#include "projdefs.h"

template <size_t Q_SIZE, typename REQ_TYPE>
BusHandler<Q_SIZE, REQ_TYPE>::BusHandler(IBus* bus, uint64_t queue_timeout_ms)
    : bus_(bus), queue_timeout_ms_(queue_timeout_ms) {
    request_queue_ = xQueueCreateStatic(Q_SIZE, sizeof(REQ_TYPE),
                                        queue_storage_, &queue_control_block_);
    request_semaphore_ =
        xSemaphoreCreateBinaryStatic(&request_semaphore_buffer_);
};

template <size_t Q_SIZE, typename REQ_TYPE>
RequestStatus BusHandler<Q_SIZE, REQ_TYPE>::execute() {
    RequestStatus status = RequestStatus::kError;

    REQ_TYPE request;
    if (xQueueReceive(request_queue_, &request,
                      pdMS_TO_TICKS(queue_timeout_ms_))) {
        IBus::CommStatus start_status = startBusRequest(request);

        if (start_status == IBus::CommStatus::kOk) {
            if (xSemaphoreTake(request_semaphore_,
                               pdMS_TO_TICKS(request.timeout_ms))) {
                status = RequestStatus::kComplete;
            } else {
                status = RequestStatus::kSemaphoreTimeout;
            }
        }

        // Must run, needs to set cs pin HIGH if SPI and get DMA status
        IBus::CommStatus finish_status = finishBusRequest();

        // If start status or finish status isn't ok, we have an error
        bool failed_comm = start_status != IBus::CommStatus::kOk ||
                           finish_status != IBus::CommStatus::kOk;

        status = failed_comm ? RequestStatus::kError : status;
    } else {
        status = RequestStatus::kQueueTimeout;
    }

    return status;
}

template <size_t Q_SIZE, typename REQ_TYPE>
IBus::CommStatus BusHandler<Q_SIZE, REQ_TYPE>::startBusRequest(
    REQ_TYPE& request) {
    // SPI
    if constexpr (std::is_same_v<REQ_TYPE, SPIBusRequest>) {
        HAL_GPIO_WritePin(request.gpio_port, request.cs_pin, GPIO_PIN_RESET);
    }

    IBus::CommStatus status = IBus::CommStatus::kError;
    current_request_ = request;  // store copy of request
    switch (request.comm_type) {
        case CommType::kTxRx:
            return bus_->transmitReceiveDMA(
                request.tx_buffer, request.tx_length, request.rx_buffer,
                request.rx_length);
        case CommType::kTx:
            return bus_->transmitDMA(request.tx_buffer, request.tx_length);
        case CommType::kRx:
            return bus_->receiveDMA(request.rx_buffer, request.rx_length);
    }
}

template <size_t Q_SIZE, typename REQ_TYPE>
IBus::CommStatus BusHandler<Q_SIZE, REQ_TYPE>::finishBusRequest() {
    // SPI
    if constexpr (std::is_same_v<REQ_TYPE, SPIBusRequest>) {
        HAL_GPIO_WritePin(current_request_.gpio_port, current_request_.cs_pin,
                          GPIO_PIN_SET);
    }

    return bus_->getDMAStatus();
}

/**
 * @return true if higher priority task was woken
 */
template <size_t Q_SIZE, typename REQ_TYPE>
bool BusHandler<Q_SIZE, REQ_TYPE>::giveRequestSemaphoreFromISR() {
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    xSemaphoreGiveFromISR(request_semaphore_, &xHigherPriorityTaskWoken);

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    return xHigherPriorityTaskWoken == pdTRUE;
}

template <size_t Q_SIZE, typename REQ_TYPE>
void BusHandler<Q_SIZE, REQ_TYPE>::giveRequestSemaphore() {
    xSemaphoreGive(request_semaphore_);
}

template <size_t Q_SIZE, typename REQ_TYPE>
bool BusHandler<Q_SIZE, REQ_TYPE>::addRequestFromISR(const REQ_TYPE& request) {
    return xQueueSendFromISR(request_queue_, &request, 0) == pdPASS;
}

template <size_t Q_SIZE, typename REQ_TYPE>
bool BusHandler<Q_SIZE, REQ_TYPE>::addRequest(const REQ_TYPE& request) {
    return xQueueSend(request_queue_, &request, 0) == pdPASS;
}

template <size_t Q_SIZE, typename REQ_TYPE>
REQ_TYPE BusHandler<Q_SIZE, REQ_TYPE>::getCurrentRequest() {
    return current_request_;
}