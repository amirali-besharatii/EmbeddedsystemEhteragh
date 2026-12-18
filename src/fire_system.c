#include "fire_system.h"
void fire_system_init(fire_system_t *s) {
    if (s == 0) return;
    s->state=FIRE_MONITORING; s->samples=0U; s->alarm_latched=false;
}
void fire_system_step(fire_system_t *s, fire_event_t e) {
    if (s == 0) return;
    ++s->samples;
    switch (s->state) {
    case FIRE_MONITORING:
        if (e==FIRE_WARNING_EVENT) s->state=FIRE_WARNING;
        else if (e==FIRE_CRITICAL) { s->state=FIRE_ALARM; s->alarm_latched=true; }
        break;
    case FIRE_WARNING:
        if (e==FIRE_NORMAL) s->state=FIRE_MONITORING;
        else if (e==FIRE_CRITICAL) { s->state=FIRE_ALARM; s->alarm_latched=true; }
        break;
    case FIRE_ALARM:
        if (e==FIRE_ACK_RESET) { s->state=FIRE_MONITORING; s->alarm_latched=false; }
        break;
    default: s->state=FIRE_ALARM; s->alarm_latched=true; break;
    }
}
const char *fire_state_name(fire_state_t s) {
    switch(s) {
    case FIRE_MONITORING: return "MONITORING";
    case FIRE_WARNING: return "WARNING";
    case FIRE_ALARM: return "ALARM";
    default: return "UNKNOWN";
    }
}
