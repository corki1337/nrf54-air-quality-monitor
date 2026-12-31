#include "presence.h"

#include <zephyr/input/input.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(presence);


K_MSGQ_DEFINE(presence_queue, sizeof(presence_t), 8, 1);




static void button_input_cb(struct input_event *evt, void *user_data){

    if(evt->value != 1){
        return;
    }
    if(evt->code == INPUT_KEY_0){
        presence_t pres = PRESENCE_NEAR;
        k_msgq_put(&presence_queue, &pres, K_NO_WAIT);
        LOG_INF("Phone near");
    }
    if(evt->code == INPUT_KEY_1){
        presence_t pres = PRESENCE_AWAY;
        k_msgq_put(&presence_queue, &pres, K_NO_WAIT);
        LOG_INF("Phone away");
    }

}

int presence_wait(presence_t *presence, k_timeout_t timeout){
    return k_msgq_get(&presence_queue, presence, timeout);
}


INPUT_CALLBACK_DEFINE(NULL, button_input_cb, NULL);
