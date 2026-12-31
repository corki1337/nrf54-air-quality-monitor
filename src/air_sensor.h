#pragma once

#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <stdint.h>

/* CO2 in ppm, temperature in 0.01 °C (1234 = 12.34 °C), humidity in % */
typedef struct{
    uint16_t co2;
    int16_t temperature;
    uint8_t humidity;
}air_sample_t;

int air_sensor_init(void);

int air_sensor_measure(air_sample_t *sample);