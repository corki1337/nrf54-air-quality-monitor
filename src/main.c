#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include "ui.h"
#include "presence.h"
#include "air_sensor.h"


LOG_MODULE_REGISTER(main);


int main(void)
{
        air_sample_t sample;

        if(air_sensor_init() != 0){
                return 0;
        }

        if(ui_init() != 0){
                return 0;
        }

        while(1){
                presence_t presence;
                
                if(presence_wait(&presence, K_SECONDS(180)) == 0){
                        LOG_INF("Presence event: %d", presence);
                        continue;
                }
                
                if(air_sensor_measure(&sample) != 0){
                        continue;
                }
                

                LOG_INF("CO2: %d ppm", sample.co2);
                LOG_INF("Temperature: %d.%02d C", sample.temperature / 100, sample.temperature % 100);
                LOG_INF("Humidity: %d %%", sample.humidity);

                if(ui_show(&sample) != 0){
                        continue;
                }
        }

        return 0;
}
