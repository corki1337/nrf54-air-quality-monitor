#include "air_sensor.h"
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(air_quality_sensor);

static const struct device *const scd41 = DEVICE_DT_GET(DT_NODELABEL(scd41));


int air_sensor_init(void){

    if(!device_is_ready(scd41)){
            LOG_ERR("SCD41 not ready");
            return -ENODEV;
    }
    return 0;
}

int air_sensor_measure(air_sample_t *sample){
    int err;
    struct sensor_value co2, temp, hum;
    err = sensor_sample_fetch(scd41);

    if(err != 0){
            LOG_ERR("Fetch error: %d", err);
            return err;
    }

    err = sensor_channel_get(scd41, SENSOR_CHAN_CO2, &co2);
    if(err != 0){
            LOG_ERR("Co2 get error: %d", err);
            return err;
    }
    err = sensor_channel_get(scd41, SENSOR_CHAN_HUMIDITY, &hum);
    if(err != 0){
            LOG_ERR("Humidity get error: %d", err);
            return err;
    }
    err = sensor_channel_get(scd41, SENSOR_CHAN_AMBIENT_TEMP, &temp);
    if(err != 0){
            LOG_ERR("Temperature get error: %d", err);
            return err;
    }
    sample->co2 = (uint16_t)co2.val1;
    sample->temperature = (int16_t)(temp.val1*100 + temp.val2/10000);
    sample->humidity = (uint8_t)hum.val1;

    return 0;
}