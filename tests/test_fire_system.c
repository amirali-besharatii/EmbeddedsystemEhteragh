#include <assert.h>
#include "fire_system.h"
int main(void) {
    fire_system_t s; fire_system_init(&s);
    assert(s.state==FIRE_MONITORING && !s.alarm_latched);
    fire_system_step(&s,FIRE_WARNING_EVENT);
    assert(s.state==FIRE_WARNING);
    fire_system_step(&s,FIRE_CRITICAL);
    assert(s.state==FIRE_ALARM && s.alarm_latched);
    fire_system_step(&s,FIRE_NORMAL);
    assert(s.state==FIRE_ALARM); /* remains latched */
    fire_system_step(&s,FIRE_ACK_RESET);
    assert(s.state==FIRE_MONITORING && !s.alarm_latched);
    assert(s.samples==4U);
    return 0;
}
