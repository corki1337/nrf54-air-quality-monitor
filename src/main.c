#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include "ui.h"
#include "fsm.h"
#include "air_sensor.h"


LOG_MODULE_REGISTER(main);


int main(void)
{

        if(air_sensor_init() != 0){
                return 0;
        }

        if(ui_init() != 0){
                return 0;
        }
        
        fsm_init();

        while(1){
                fsm_step();
        }

        return 0;
}
