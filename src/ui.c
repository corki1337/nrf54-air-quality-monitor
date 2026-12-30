
#include <zephyr/device.h>
#include <zephyr/display/cfb.h>
#include <zephyr/logging/log.h>
#include <stdio.h>

#include "ui.h"

LOG_MODULE_REGISTER(ui);

static const struct device *const display = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));


int ui_init(void){
    int err;

    if(!device_is_ready(display)){
        LOG_ERR("Display is not ready");
        return -ENODEV;
    }

    err = cfb_framebuffer_init(display);
    if(err != 0){
        LOG_ERR("CFB frame buffer init error: %d", err);
        return err;
    }

    err = cfb_framebuffer_set_font(display, 2);
    if(err != 0){
        LOG_ERR("CFB font error: %d",err);
        return err;
    }
    return 0;
}

int ui_show(const struct sensor_value *co2,
            const struct sensor_value *temp,
            const struct sensor_value *hum){
    
    int err;
    static uint8_t refresh_cnt = 0;
    bool blanking_on = false;

    char text[20] = {0};

    err = cfb_framebuffer_clear(display, false);
    if(err != 0){
        LOG_ERR("Clear framebuffer error: %d", err);
        return err;
    }

    snprintf(text, sizeof(text), "CO2: %d ppm", co2->val1);
    err = cfb_print(display, text, 0, 0);
    if(err != 0){
        LOG_ERR("CFB print error: %d", err);
        return err;
    }
    snprintf(text, sizeof(text), "Temp: %d.%02d C", temp->val1, temp->val2 / 10000);
    err = cfb_print(display, text, 0, 40);
    if(err != 0){
        LOG_ERR("CFB print error: %d", err);
        return err;
    }
    snprintf(text, sizeof(text), "Hum: %d %%", hum->val1);
    err = cfb_print(display, text, 0, 80);
    if(err != 0){
        LOG_ERR("CFB print error: %d", err);
        return err;
    }


    if(++refresh_cnt >= 5){
        err = display_blanking_on(display);
        if(err != 0){
            LOG_ERR("CFB blanking on error: %d", err);
            return err;
        }
        blanking_on = true;
    }
    err = cfb_framebuffer_finalize(display);
    if(err != 0){
        LOG_ERR("CFB display error: %d", err);
        return err;
    }
    if(blanking_on){
        err = display_blanking_off(display);
        if(err != 0){
            LOG_ERR("CFB blanking off error: %d", err);
            return err;
        }
        refresh_cnt = 0;
    }

    return 0;
}
