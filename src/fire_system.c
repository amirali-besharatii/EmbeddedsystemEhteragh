#include "fire_system.h"

#define WARNING_THRESHOLD 2U
#define NORMAL_CLEAR_THRESHOLD 2U
#define WARNING_PERSISTENCE_TICKS 5U

static uint8_t saturating_increment(uint8_t value, uint8_t limit)
{
    return (value < limit) ? (uint8_t)(value + 1U) : limit;
}

/* Monitoring FSM: owns sensor counters and the primary fire state. */
static void monitoring_fsm_step(fire_system_t *s, fire_event_t event)
{
    switch (s->state) {
    case FIRE_MONITORING:
        if (s->critical_count >= 1U) {
            s->state = FIRE_ALARM;
            s->alarm_latched = true;
            s->elapsed_ticks = 0U;
            s->persistent_warning = false;
        } else if (s->warning_count >= WARNING_THRESHOLD) {
            s->state = FIRE_WARNING;
            s->elapsed_ticks = 0U;
            s->persistent_warning = false;
        }
        break;

    case FIRE_WARNING:
        if (s->critical_count >= 1U) {
            s->state = FIRE_ALARM;
            s->alarm_latched = true;
            s->elapsed_ticks = 0U;
            s->persistent_warning = false;
        } else if (s->normal_count >= NORMAL_CLEAR_THRESHOLD) {
            s->state = FIRE_MONITORING;
            s->elapsed_ticks = 0U;
            s->persistent_warning = false;
            s->warning_count = 0U;
            s->normal_count = 0U;
        }
        break;

    case FIRE_ALARM:
        if ((event == FIRE_ACK_RESET) && s->input_is_normal) {
            s->state = FIRE_MONITORING;
            s->alarm_latched = false;
            s->warning_count = 0U;
            s->normal_count = 0U;
            s->critical_count = 0U;
            s->elapsed_ticks = 0U;
            s->persistent_warning = false;
        }
        break;

    default:
        s->state = FIRE_ALARM;
        s->alarm_latched = true;
        s->elapsed_ticks = 0U;
        s->persistent_warning = false;
        break;
    }
}

/* Safety FSM consumes the state published by Monitoring FSM. */
static void safety_fsm_step(fire_system_t *s, fire_event_t event)
{
    switch (s->state) {
    case FIRE_MONITORING:
        if ((s->safety_state != SAFETY_EMERGENCY_LATCHED) ||
            ((event == FIRE_ACK_RESET) && s->input_is_normal)) {
            s->safety_state = SAFETY_NORMAL;
        }
        break;

    case FIRE_WARNING:
        if (s->safety_state != SAFETY_EMERGENCY_LATCHED) {
            s->safety_state = SAFETY_CAUTION;
        }
        break;

    case FIRE_ALARM:
    default:
        s->safety_state = SAFETY_EMERGENCY_LATCHED;
        break;
    }
}

void fire_system_init(fire_system_t *s)
{
    if (s == 0) {
        return;
    }

    s->state = FIRE_MONITORING;
    s->safety_state = SAFETY_NORMAL;
    s->samples = 0U;
    s->warning_count = 0U;
    s->normal_count = 0U;
    s->critical_count = 0U;
    s->elapsed_ticks = 0U;
    s->input_is_normal = true;
    s->persistent_warning = false;
    s->alarm_latched = false;
}

void fire_system_step(fire_system_t *s, fire_event_t event)
{
    bool valid_sensor_event;

    if (s == 0) {
        return;
    }

    valid_sensor_event = (event == FIRE_NORMAL) ||
                         (event == FIRE_WARNING_EVENT) ||
                         (event == FIRE_CRITICAL);

    if (valid_sensor_event) {
        s->samples++;
    }

    switch (event) {
    case FIRE_NORMAL:
        s->input_is_normal = true;
        s->warning_count = 0U;
        s->critical_count = 0U;
        s->normal_count = saturating_increment(
            s->normal_count, NORMAL_CLEAR_THRESHOLD);
        break;

    case FIRE_WARNING_EVENT:
        s->input_is_normal = false;
        s->normal_count = 0U;
        s->critical_count = 0U;
        s->warning_count = saturating_increment(
            s->warning_count, WARNING_THRESHOLD);
        break;

    case FIRE_CRITICAL:
        s->input_is_normal = false;
        s->normal_count = 0U;
        s->warning_count = 0U;
        s->critical_count = saturating_increment(
            s->critical_count, 1U);
        break;

    case FIRE_ACK_RESET:
        /* Acknowledgement is a command, not a sensor sample. */
        break;

    default:
        /* Ignore unknown events without changing the state machine. */
        return;
    }

    if ((s->state == FIRE_WARNING) && valid_sensor_event) {
        s->elapsed_ticks = saturating_increment(
            s->elapsed_ticks, WARNING_PERSISTENCE_TICKS);
        if (s->elapsed_ticks >= WARNING_PERSISTENCE_TICKS) {
            s->persistent_warning = true;
        }
    }

    monitoring_fsm_step(s, event);
    safety_fsm_step(s, event);
}

fire_system_outputs_t fire_system_get_outputs(const fire_system_t *s)
{
    fire_system_outputs_t outputs = {
        false,
        false,
        false,
        RESPONSE_IDLE
    };

    if (s == 0) {
        outputs.alarm_indicator = true;
        outputs.alarm_latched = true;
        outputs.response_status = RESPONSE_SUPPRESSION_SIMULATED;
        return outputs;
    }

    outputs.alarm_latched = s->alarm_latched;

    switch (s->state) {
    case FIRE_MONITORING:
        outputs.response_status = RESPONSE_IDLE;
        break;
    case FIRE_WARNING:
        outputs.warning_indicator = true;
        outputs.response_status = RESPONSE_ATTENTION;
        break;
    case FIRE_ALARM:
    default:
        outputs.alarm_indicator = true;
        outputs.response_status = RESPONSE_SUPPRESSION_SIMULATED;
        break;
    }

    return outputs;
}

const char *fire_state_name(fire_state_t state)
{
    static const char *const names[] = {
        "MONITORING",
        "WARNING",
        "ALARM"
    };

    if ((unsigned)state >= (sizeof names / sizeof names[0])) {
        return "UNKNOWN";
    }
    return names[(unsigned)state];
}

const char *fire_response_status_name(fire_response_status_t status)
{
    static const char *const names[] = {
        "IDLE",
        "ATTENTION",
        "SUPPRESSION_SIMULATED"
    };

    if ((unsigned)status >= (sizeof names / sizeof names[0])) {
        return "UNKNOWN";
    }
    return names[(unsigned)status];
}
