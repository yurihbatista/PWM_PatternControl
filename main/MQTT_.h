#pragma once

#include "freertos/FreeRTOS.h" // IWYU pragma: keep
#include "freertos/queue.h"

#ifdef __cplusplus
extern "C"
{
#endif

    extern const char *TAG;
    void mqtt_app_start(QueueHandle_t data_queue);

#ifdef __cplusplus
}
#endif
