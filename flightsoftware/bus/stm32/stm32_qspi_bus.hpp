#pragma once

#include "ibus.hpp"
#include "main.h"
#include "stm32l412xx.h"
#include "stm32l4xx_hal_qspi.h"

class STM32QSPIBus : public IBus {
   public:
    STM32QSPIBus(QSPI_HandleTypeDef* hqspi);

    IBus::CommStatus transmitReceiveDMA(const uint8_t* tx_buffer,
                                        size_t tx_length, uint8_t* rx_buffer,
                                        size_t rx_length) override;
    IBus::CommStatus transmitDMA(const uint8_t* tx_buffer,
                                 size_t tx_length) override;
    IBus::CommStatus receiveDMA(uint8_t* rx_buffer, size_t rx_length) override;

    IBus::CommStatus transmitReceive(const uint8_t* tx_buffer, size_t tx_length,
                                     uint8_t* rx_buffer, size_t rx_length,
                                     uint32_t timeout) override;
    IBus::CommStatus transmit(const uint8_t* tx_buffer, size_t tx_length,
                              uint32_t timeout) override;
    IBus::CommStatus receive(uint8_t* rx_buffer, size_t rx_length,
                             uint32_t timeout) override;

    IBus::CommStatus getDMAStatus() override;

   private:
    IBus::CommStatus parseHALStatus(HAL_StatusTypeDef hal_status);

    QSPI_HandleTypeDef* hqspi_;
};