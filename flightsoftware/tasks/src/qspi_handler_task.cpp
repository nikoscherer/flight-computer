// #include "qspi_handler_task.hpp"

// #include "FreeRTOS.h"
// #include "flightsoftware.hpp"
// #include "hardware.hpp"
// #include "main.h"
// #include "projdefs.h"

// uint8_t device_id = 0;

// void qspiTaskHandler(void* argument) {
//     QSPI_CommandTypeDef cmd = {};
//     cmd.InstructionMode = QSPI_INSTRUCTION_1_LINE;
//     cmd.Instruction = 0x9F;

//     cmd.AddressMode = QSPI_ADDRESS_NONE;
//     cmd.AlternateByteMode = QSPI_ALTERNATE_BYTES_NONE;

//     cmd.DataMode = QSPI_DATA_1_LINE;
//     cmd.NbData = 3;

//     cmd.DummyCycles = 0;

//     cmd.DdrMode = QSPI_DDR_MODE_DISABLE;
//     cmd.SIOOMode = QSPI_SIOO_INST_EVERY_CMD;

//     HAL_StatusTypeDef cmd_status;
//     HAL_StatusTypeDef rx_status;

//     for (;;) {
//         cmd_status = HAL_QSPI_Command(&hqspi, &cmd, HAL_MAX_DELAY);
//         uint8_t device_id[3] = {};
//         rx_status = HAL_QSPI_Receive(&hqspi, device_id, HAL_MAX_DELAY);
//         vTaskDelay(pdMS_TO_TICKS(500));
//     }
// }