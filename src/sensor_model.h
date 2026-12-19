#ifndef SENSOR_MODEL_H
#define SENSOR_MODEL_H

#include <stdbool.h>
#include <stdint.h>

#include "fire_system.h"

/*
 * Synthetic normalized channels (0..100). These are demonstration indices,
 * not physical units or thresholds for real fire-detection equipment.
 */
typedef struct {
    uint16_t temperature_index;
    uint16_t smoke_index;
    bool temperature_valid;
    bool smoke_valid;
    uint32_t sequence;
} fire_sensor_sample_t;

typedef enum {
    SENSOR_QUALITY_OK = 0,
    SENSOR_QUALITY_DEGRADED,
    SENSOR_QUALITY_UNAVAILABLE
} fire_sensor_quality_t;

/*
 * Returns true when at least one valid channel can be classified.
 * Invalid/missing channels are reported through quality. Output pointers
 * are required. No physical sensor is accessed by this module.
 */
bool fire_sensor_classify(const fire_sensor_sample_t *sample,
                          fire_event_t *event,
                          fire_sensor_quality_t *quality);

const char *fire_sensor_quality_name(fire_sensor_quality_t quality);

#endif
