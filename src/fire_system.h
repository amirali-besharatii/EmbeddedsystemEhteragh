#ifndef FIRE_SYSTEM_H
#define FIRE_SYSTEM_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    FIRE_MONITORING = 0,
    FIRE_WARNING,
    FIRE_ALARM
} fire_state_t;

typedef enum {
    FIRE_NORMAL = 0,
    FIRE_WARNING_EVENT,
    FIRE_CRITICAL,
    FIRE_ACK_RESET
} fire_event_t;

typedef enum {
    SAFETY_NORMAL = 0,
    SAFETY_CAUTION,
    SAFETY_EMERGENCY_LATCHED
} safety_state_t;

/* Logical display state only; it is not an actuator command or hardware API. */
typedef enum {
    RESPONSE_IDLE = 0,
    RESPONSE_ATTENTION,
    RESPONSE_SUPPRESSION_SIMULATED
} fire_response_status_t;

typedef struct {
    fire_state_t state;
    safety_state_t safety_state;
    uint32_t samples;
    uint8_t warning_count;
    uint8_t normal_count;
    uint8_t critical_count;
    uint8_t elapsed_ticks;
    bool input_is_normal;
    bool persistent_warning;
    bool alarm_latched;
} fire_system_t;

typedef struct {
    bool warning_indicator;
    bool alarm_indicator;
    bool alarm_latched;
    fire_response_status_t response_status;
} fire_system_outputs_t;

void fire_system_init(fire_system_t *system);
void fire_system_step(fire_system_t *system, fire_event_t event);
fire_system_outputs_t fire_system_get_outputs(const fire_system_t *system);
const char *fire_state_name(fire_state_t state);
const char *fire_response_status_name(fire_response_status_t status);

#endif
