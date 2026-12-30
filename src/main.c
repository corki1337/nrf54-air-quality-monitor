#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/logging/log.h>

#include "ui.h"


LOG_MODULE_REGISTER(air_quality_sensor);


static const struct device *const scd41 = DEVICE_DT_GET(DT_NODELABEL(scd41));

int main(void)
{
        struct sensor_value co2, temp, hum;
        int err;

        if(!device_is_ready(scd41)){
                LOG_ERR("SCD41 not ready");
                return 0;
        }

        if(ui_init() != 0){
                return 0;
        }

        while(1){
                k_sleep(K_SECONDS(180));

                err = sensor_sample_fetch(scd41);

                if(err != 0){
                        LOG_ERR("Fetch error: %d", err);
                        continue;
                }

                err = sensor_channel_get(scd41, SENSOR_CHAN_CO2, &co2);
                if(err != 0){
                        LOG_ERR("Co2 get error: %d", err);
                        continue;
                }
                err = sensor_channel_get(scd41, SENSOR_CHAN_HUMIDITY, &hum);
                if(err != 0){
                        LOG_ERR("Humidity get error: %d", err);
                        continue;
                }
                err = sensor_channel_get(scd41, SENSOR_CHAN_AMBIENT_TEMP, &temp);
                if(err != 0){
                        LOG_ERR("Temperature get error: %d", err);
                        continue;
                }




                LOG_INF("CO2: %d ppm", co2.val1);
                LOG_INF("Temperature: %d.%02d C", temp.val1, temp.val2 / 10000);
                LOG_INF("Humidity: %d %%", hum.val1);

                if(ui_show(&co2, &temp, &hum) != 0){
                        continue;
                }
        }

        return 0;
}
