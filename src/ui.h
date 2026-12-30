#pragma once

#include <zephyr/drivers/sensor.h>



int ui_init(void);

int ui_show(const struct sensor_value *co2,
            const struct sensor_value *temp,
            const struct sensor_value *hum);

