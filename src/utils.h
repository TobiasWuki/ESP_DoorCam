/*
hier kommt der util sleep() rein. der der den esp schlafen legt und bei bewegung, also ausschlag am D1 (motion sensor) den deep sleep beendet
evtl kommen noch mehr dazu, je nach bedarf - daher allgemeiner name utils
*/

#pragma once

#include <Arduino.h>
#include "esp_sleep.h"



namespace utils {

    constexpr gpio_num_t PIR_PIN = GPIO_NUM_2;
    
    namespace sandman {

        inline void init() {
            pinMode(PIR_PIN, INPUT);
        }

        inline void sleepy() {
            esp_sleep_enable_ext0_wakeup(PIR_PIN, 1);
            esp_deep_sleep_start();
        }
    }
}
