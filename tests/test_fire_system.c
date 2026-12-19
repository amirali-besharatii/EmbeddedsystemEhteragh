#include <assert.h>
#include "fire_system.h"
#include "sensor_model.h"

static void test_sensor_classifier(void)
{
    fire_sensor_sample_t sample = { 20U, 15U, true, true, 1U };
    fire_event_t event = FIRE_CRITICAL;
    fire_sensor_quality_t quality = SENSOR_QUALITY_UNAVAILABLE;

    assert(fire_sensor_classify(&sample, &event, &quality));
    assert(event == FIRE_NORMAL);
    assert(quality == SENSOR_QUALITY_OK);

    sample.temperature_index = 65U;
    assert(fire_sensor_classify(&sample, &event, &quality));
    assert(event == FIRE_WARNING_EVENT);
    assert(quality == SENSOR_QUALITY_OK);

    sample.smoke_index = 90U;
    assert(fire_sensor_classify(&sample, &event, &quality));
    assert(event == FIRE_CRITICAL);

    sample.temperature_valid = false;
    sample.smoke_index = 70U;
    assert(fire_sensor_classify(&sample, &event, &quality));
    assert(event == FIRE_WARNING_EVENT);
    assert(quality == SENSOR_QUALITY_DEGRADED);

    sample.smoke_valid = false;
    assert(!fire_sensor_classify(&sample, &event, &quality));
    assert(quality == SENSOR_QUALITY_UNAVAILABLE);

    sample.temperature_valid = true;
    sample.temperature_index = 101U;
    assert(!fire_sensor_classify(&sample, &event, &quality));
    assert(quality == SENSOR_QUALITY_UNAVAILABLE);

    assert(!fire_sensor_classify(0, &event, &quality));
    assert(!fire_sensor_classify(&sample, 0, &quality));
    assert(!fire_sensor_classify(&sample, &event, 0));
    assert(fire_sensor_quality_name(SENSOR_QUALITY_OK)[0] == 'O');
    assert(fire_sensor_quality_name((fire_sensor_quality_t)99)[0] == 'U');
}

static void test_fire_state_machine(void)
{
    fire_system_t s;
    fire_system_outputs_t outputs;
    unsigned i;

    fire_system_init(&s);
    assert(s.state == FIRE_MONITORING);
    assert(s.safety_state == SAFETY_NORMAL);
    assert(!s.alarm_latched);
    assert(!s.persistent_warning);
    outputs = fire_system_get_outputs(&s);
    assert(outputs.response_status == RESPONSE_IDLE);
    assert(!outputs.warning_indicator);
    assert(!outputs.alarm_indicator);

    fire_system_step(&s, FIRE_WARNING_EVENT);
    assert(s.state == FIRE_MONITORING);
    fire_system_step(&s, FIRE_WARNING_EVENT);
    assert(s.state == FIRE_WARNING);
    assert(s.safety_state == SAFETY_CAUTION);
    assert(s.warning_count == 2U);
    outputs = fire_system_get_outputs(&s);
    assert(outputs.response_status == RESPONSE_ATTENTION);
    assert(outputs.warning_indicator);
    assert(!outputs.alarm_indicator);

    for (i = 0U; i < 5U; ++i) {
        fire_system_step(&s, FIRE_WARNING_EVENT);
    }
    assert(s.elapsed_ticks == 5U);
    assert(s.persistent_warning);

    fire_system_step(&s, FIRE_NORMAL);
    assert(s.state == FIRE_WARNING);
    fire_system_step(&s, FIRE_NORMAL);
    assert(s.state == FIRE_MONITORING);
    assert(s.safety_state == SAFETY_NORMAL);
    assert(!s.persistent_warning);
    assert(s.elapsed_ticks == 0U);

    fire_system_step(&s, FIRE_CRITICAL);
    assert(s.state == FIRE_ALARM);
    assert(s.safety_state == SAFETY_EMERGENCY_LATCHED);
    assert(s.alarm_latched);
    outputs = fire_system_get_outputs(&s);
    assert(outputs.response_status == RESPONSE_SUPPRESSION_SIMULATED);
    assert(outputs.alarm_indicator);
    assert(outputs.alarm_latched);

    fire_system_step(&s, FIRE_ACK_RESET);
    assert(s.state == FIRE_ALARM);
    assert(s.safety_state == SAFETY_EMERGENCY_LATCHED);

    fire_system_step(&s, FIRE_NORMAL);
    assert(s.state == FIRE_ALARM);
    fire_system_step(&s, FIRE_ACK_RESET);
    assert(s.state == FIRE_MONITORING);
    assert(s.safety_state == SAFETY_NORMAL);
    assert(!s.alarm_latched);
    outputs = fire_system_get_outputs(&s);
    assert(outputs.response_status == RESPONSE_IDLE);

    assert(s.samples == 11U);
    assert(fire_state_name(FIRE_MONITORING)[0] == 'M');
    assert(fire_state_name((fire_state_t)99)[0] == 'U');
    assert(fire_response_status_name(RESPONSE_SUPPRESSION_SIMULATED)[0] == 'S');
    assert(fire_response_status_name((fire_response_status_t)99)[0] == 'U');

    outputs = fire_system_get_outputs(0);
    assert(outputs.alarm_indicator);
    assert(outputs.alarm_latched);
}

int main(void)
{
    test_sensor_classifier();
    test_fire_state_machine();
    return 0;
}
