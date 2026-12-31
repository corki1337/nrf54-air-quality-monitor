#pragma once

#include <zephyr/drivers/sensor.h>
#include "air_sensor.h"



int ui_init(void);

int ui_show(const air_sample_t *sample);

