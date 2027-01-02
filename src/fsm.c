#include "fsm.h"

#include <zephyr/smf.h>
#include <zephyr/logging/log.h>
#include "presence.h"
#include "air_sensor.h"
#include "ui.h"

#define NEAR_MEASURE_TIMEOUT K_MINUTES(3)

LOG_MODULE_REGISTER(fsm);

enum{
    STATE_AWAY, 
    STATE_NEAR
};

typedef struct{
    struct smf_ctx ctx;
    presence_t event;
    k_timeout_t timeout;
    bool timed_out;
}fsm_data_t;

static fsm_data_t fsm;

static const struct smf_state states[];


static void measure_and_show(void){
    air_sample_t sample;
    if(air_sensor_measure(&sample) != 0){
        return;
    }

    LOG_INF("CO2: %d ppm", sample.co2);
    LOG_INF("Temperature: %d.%02d C", sample.temperature/100, sample.temperature %100);
    LOG_INF("Humidity: %d %%", sample.humidity);

    ui_show(&sample);

}


static void away_entry(void *o){

    LOG_INF("Phone away, idle");
    fsm.timeout = K_FOREVER;
    
}

static enum smf_state_result away_run(void *o){
    if(fsm.event == PRESENCE_NEAR){
        smf_set_state(SMF_CTX(&fsm), &states[STATE_NEAR]);
    }
    return SMF_EVENT_HANDLED;
}

static void near_entry(void *o){

    LOG_INF("Phone near");
    measure_and_show();
    fsm.timeout = NEAR_MEASURE_TIMEOUT;
    
}

static enum smf_state_result near_run(void *o){
    if(fsm.timed_out){
        measure_and_show();
    }else if(fsm.event == PRESENCE_AWAY){
        smf_set_state(SMF_CTX(&fsm), &states[STATE_AWAY]);
    }

    return SMF_EVENT_HANDLED;
}

void fsm_init(void){
    smf_set_initial(SMF_CTX(&fsm), &states[STATE_AWAY]);
}

void fsm_step(void){
    fsm.timed_out = presence_wait(&fsm.event, fsm.timeout) != 0;
    smf_run_state(SMF_CTX(&fsm));
}

static const struct smf_state states[] = {
    [STATE_AWAY] = SMF_CREATE_STATE(away_entry, away_run, NULL, NULL, NULL),
    [STATE_NEAR] = SMF_CREATE_STATE(near_entry, near_run, NULL, NULL, NULL),
};
