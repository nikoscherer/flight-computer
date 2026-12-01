#pragma once

#include "FreeRTOS.h"
#include "main.h"
#include "task.h"

#ifdef __cplusplus
extern "C" {
#endif

void i2c1TaskHandler(void* argument);

#ifdef __cplusplus
}
#endif