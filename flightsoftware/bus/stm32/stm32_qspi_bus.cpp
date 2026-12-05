#include "stm32_qspi_bus.hpp"

#include "ibus.hpp"
#include "main.h"

STM32QSPIBus::STM32QSPIBus(QSPI_HandleTypeDef* hqspi) : hqspi_(hqspi) {}

IBus::CommStatus STM32QSPIBus::transmitReceiveDMA(const uint8_t* tx_buffer,
                                                  size_t tx_length,
                                                  uint8_t* rx_buffer,
                                                  size_t rx_length) {
    // HAL_StatusTypeDef hal_status = HAL_QSPI_
    // HAL_StatusTypeDef hal_status =
    //     HAL_SPI_TransmitReceive_DMA(hspi_, tx_buffer, rx_buffer,
    //     rx_length);
    // return parseHALStatus(hal_status);
}

IBus::CommStatus STM32QSPIBus::transmitDMA(const uint8_t* tx_buffer,
                                           size_t tx_length) {
    // HAL_StatusTypeDef hal_status =
    //     HAL_SPI_Transmit_DMA(hspi_, tx_buffer, tx_length);
    // return parseHALStatus(hal_status);
}

IBus::CommStatus STM32QSPIBus::receiveDMA(uint8_t* rx_buffer,
                                          size_t rx_length) {
    // HAL_StatusTypeDef hal_status =
    //     HAL_SPI_Receive_DMA(hspi_, rx_buffer, rx_length);
    // return parseHALStatus(hal_status);
}

IBus::CommStatus STM32QSPIBus::transmitReceive(const uint8_t* tx_buffer,
                                               size_t tx_length,
                                               uint8_t* rx_buffer,
                                               size_t rx_length,
                                               uint32_t timeout) {
    // HAL_StatusTypeDef hal_status = HAL_SPI_TransmitReceive(
    //     hspi_, tx_buffer, rx_buffer, rx_length, timeout);
    // (void)tx_length;
    // return parseHALStatus(hal_status);
}

IBus::CommStatus STM32QSPIBus::transmit(const uint8_t* tx_buffer,
                                        size_t tx_length, uint32_t timeout) {
    // HAL_StatusTypeDef hal_status =
    //     HAL_SPI_Transmit(hspi_, tx_buffer, tx_length, timeout);
    // return parseHALStatus(hal_status);
}

IBus::CommStatus STM32QSPIBus::receive(uint8_t* rx_buffer, size_t rx_length,
                                       uint32_t timeout) {
    // HAL_StatusTypeDef hal_status =
    //     HAL_SPI_Receive(hspi_, rx_buffer, rx_length, timeout);
    // return parseHALStatus(hal_status);
}

IBus::CommStatus STM32QSPIBus::parseHALStatus(HAL_StatusTypeDef hal_status) {
    switch (hal_status) {
        case HAL_OK:
            return CommStatus::kOk;
        case HAL_TIMEOUT:
            return CommStatus::kTimeout;
        case HAL_BUSY:
            return CommStatus::kBusy;
        case HAL_ERROR:
            return CommStatus::kError;
    }

    return CommStatus::kError;
}

IBus::CommStatus STM32QSPIBus::getDMAStatus() {
    // HAL_QUADSPI_StateTypeDef qspi_status = hqspi_->State;

    // switch (qspi_status) {
    //     case HAL_SPI_STATE_READY:
    //         return IBus::CommStatus::kOk;
    //     case HAL_SPI_STATE_BUSY:
    //     case HAL_SPI_STATE_BUSY_TX_RX:
    //     case HAL_SPI_STATE_BUSY_TX:
    //     case HAL_SPI_STATE_BUSY_RX:
    //         return IBus::CommStatus::kBusy;
    //     case HAL_SPI_STATE_ERROR:
    //         return IBus::CommStatus::kError;
    //     default:  // unknown
    //         return CommStatus::kError;
    // }
}