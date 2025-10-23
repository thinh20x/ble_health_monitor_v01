#include <stdio.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/sensor.h>
#include "sensor_data_collector.h"

#define SENSOR_THREAD_PRIORITY 7

#define SENSOR_THREAD_STACKSIZE 1024

int sensor_data_collector(void)
{
    while(1)
    { 
        
    }
}

I

K THREAD DEFINE (sensor_data_collector_id, SENSOR_THREAD_STACKSIZE, sensor_data_collector, NULL,

NULL, NULL, SENSOR_THREAD_PRIORITY, 0, 1000);