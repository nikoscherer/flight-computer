
# Flight Core
# Include/sources that use the STM32 framework.
if (NOT BUILD_TESTS)
    add_library(flightcore OBJECT
        src/flightsoftware.cpp
        src/hardware.cpp
        src/interrupts.cpp

        # Tasks
        tasks/src/spi1_handler_task.cpp
        tasks/src/qspi_handler_task.cpp
        tasks/src/i2c1_handler_task.cpp
        tasks/src/barometer_task.cpp

        # Bus
        bus/stm32/stm32_spi_bus.cpp
        bus/stm32/stm32_qspi_bus.cpp
        bus/stm32/stm32_i2c_bus.cpp
        bus/src/bus_handler.cpp
        bus/src/spi_handler.cpp
        bus/src/i2c_handler.cpp

        # Devices
        devices/src/imu.cpp
        devices/src/barometer.cpp
        devices/src/gps.cpp
        devices/src/flash_chip.cpp
    )

    target_include_directories(flightcore PUBLIC
        inc
        tasks/inc
        bus/inc
        bus/stm32
        devices/inc
    )

    target_include_directories(flightcore PRIVATE
        ../Core/Inc
        ../Drivers/STM32L4xx_HAL_Driver/Inc
        ../Drivers/CMSIS/Device/ST/STM32L4xx/Include
        ../Drivers/CMSIS/Include

        # FreeRTOS paths
        ../Middlewares/Third_Party/FreeRTOS/Source/include
        ../Middlewares/Third_Party/FreeRTOS/Source/CMSIS_RTOS_V2
        ../Middlewares/Third_Party/FreeRTOS/Source/portable/GCC/ARM_CM4F
    )

    # Link Flight Core into the main executable
    # target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE flightcore)

endif()


# Flight Logic
# Include/sources that don't use the STM32 framework.
# add_library(flightlogic STATIC
#     bus/src/placeholder.cpp
# )

# target_include_directories(flightlogic PUBLIC
#
# )
