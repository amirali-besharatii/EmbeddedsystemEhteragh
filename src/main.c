#include <stdio.h>

#include "fire_system.h"
#include "sensor_model.h"

/* Every value below is a synthetic normalized index, not a physical reading. */
typedef struct {
    const char *label;
    fire_sensor_sample_t sample;
    bool acknowledgement;
} demo_step_t;

static const demo_step_t demo_steps[] = {
    { "baseline",       { 20U, 15U, true, true, 1U }, false },
    { "warning-1",      { 65U, 25U, true, true, 2U }, false },
    { "warning-2",      { 68U, 30U, true, true, 3U }, false },
    { "critical",       { 92U, 88U, true, true, 4U }, false },
    { "recovery-1",     { 20U, 18U, true, true, 5U }, false },
    { "recovery-2",     { 18U, 16U, true, true, 6U }, false },
    { "valid-reset",    { 18U, 16U, true, true, 7U }, true },
    { "degraded-input", { 25U, 0U, true, false, 8U }, false },
    { "sensor-loss",    { 0U, 0U, false, false, 9U }, false }
};

int main(void)
{
    fire_system_t system;
    unsigned int i;

    fire_system_init(&system);
    puts("Smart Fire Detection and Suppression — C11 educational simulation");
    puts("Synthetic inputs only; no physical sensor or actuator is connected.");

    for (i = 0U; i < (sizeof demo_steps / sizeof demo_steps[0]); ++i) {
        const demo_step_t *step = &demo_steps[i];
        fire_event_t event = FIRE_NORMAL;
        fire_sensor_quality_t quality = SENSOR_QUALITY_UNAVAILABLE;
        bool accepted = fire_sensor_classify(&step->sample, &event, &quality);

        if (accepted) {
            fire_system_step(&system, event);
        }

        if (step->acknowledgement) {
            fire_system_step(&system, FIRE_ACK_RESET);
        }

        {
            const fire_system_outputs_t outputs = fire_system_get_outputs(&system);
            printf(
                "step=%u label=%s sequence=%lu quality=%s accepted=%s "
                "state=%s safety=%u response=%s warning_indicator=%s "
                "alarm_indicator=%s samples=%lu alarm_latched=%s\n",
                i + 1U,
                step->label,
                (unsigned long)step->sample.sequence,
                fire_sensor_quality_name(quality),
                accepted ? "yes" : "no",
                fire_state_name(system.state),
                (unsigned int)system.safety_state,
                fire_response_status_name(outputs.response_status),
                outputs.warning_indicator ? "on" : "off",
                outputs.alarm_indicator ? "on" : "off",
                (unsigned long)system.samples,
                system.alarm_latched ? "true" : "false"
            );
        }
    }

    return 0;
}
