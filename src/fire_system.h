#ifndef FIRE_SYSTEM_H
#define FIRE_SYSTEM_H
#include <stdbool.h>
#include <stdint.h>
typedef enum { FIRE_MONITORING=0, FIRE_WARNING, FIRE_ALARM } fire_state_t;
typedef enum { FIRE_NORMAL=0, FIRE_WARNING_EVENT, FIRE_CRITICAL, FIRE_ACK_RESET } fire_event_t;
typedef struct { fire_state_t state; uint32_t samples; bool alarm_latched; } fire_system_t;
void fire_system_init(fire_system_t *system);
void fire_system_step(fire_system_t *system, fire_event_t event);
const char *fire_state_name(fire_state_t state);
#endif
