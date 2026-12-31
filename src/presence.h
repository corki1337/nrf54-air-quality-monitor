#pragma once

#include <zephyr/kernel.h>

typedef enum{
    PRESENCE_NEAR,
    PRESENCE_AWAY,
}presence_t;


int presence_wait(presence_t *presence, k_timeout_t timeout);
