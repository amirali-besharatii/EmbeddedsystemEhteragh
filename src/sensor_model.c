#include "sensor_model.h"

/* Arbitrary normalized values used only by the software demonstration. */
#define SENSOR_INDEX_MAX       100U
#define WARNING_INDEX           60U
#define CRITICAL_INDEX          85U

bool fire_sensor_classify(const fire_sensor_sample_t *sample,
                          fire_event_t *event,
                          fire_sensor_quality_t *quality)
{
    bool temperature_ok;
    bool smoke_ok;
    uint16_t highest_index = 0U;

    if ((sample == 0) || (event == 0) || (quality == 0)) {
        return false;
    }

    temperature_ok = sample->temperature_valid &&
                     (sample->temperature_index <= SENSOR_INDEX_MAX);
    smoke_ok = sample->smoke_valid &&
               (sample->smoke_index <= SENSOR_INDEX_MAX);

    if (!temperature_ok && !smoke_ok) {
        *quality = SENSOR_QUALITY_UNAVAILABLE;
        return false;
    }

    if (temperature_ok && smoke_ok) {
        *quality = SENSOR_QUALITY_OK;
    } else {
        *quality = SENSOR_QUALITY_DEGRADED;
    }

    if (temperature_ok) {
        highest_index = sample->temperature_index;
    }
    if (smoke_ok && (sample->smoke_index > highest_index)) {
        highest_index = sample->smoke_index;
    }

    if (highest_index >= CRITICAL_INDEX) {
        *event = FIRE_CRITICAL;
    } else if (highest_index >= WARNING_INDEX) {
        *event = FIRE_WARNING_EVENT;
    } else {
        *event = FIRE_NORMAL;
    }

    return true;
}

const char *fire_sensor_quality_name(fire_sensor_quality_t quality)
{
    static const char *const names[] = {
        "OK",
        "DEGRADED",
        "UNAVAILABLE"
    };

    if ((unsigned)quality >= (sizeof names / sizeof names[0])) {
        return "UNKNOWN";
    }
    return names[(unsigned)quality];
}
