#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

typedef struct
{
  float voltage_mV; // 传感器输出电压
  float gauss;      // 磁场强度
} GaussData_t;

extern QueueHandle_t gaussQueue;