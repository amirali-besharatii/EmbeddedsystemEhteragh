#include <stdio.h>
#include "fire_system.h"
/* Synthetic events only; no physical sensor or actuator. */
int main(void) {
    const fire_event_t demo[]={FIRE_NORMAL,FIRE_WARNING_EVENT,FIRE_CRITICAL,FIRE_ACK_RESET};
    fire_system_t s; fire_system_init(&s);
    for (unsigned i=0U;i<sizeof demo/sizeof demo[0];++i) {
        fire_system_step(&s,demo[i]);
        printf("sample=%u state=%s latched=%s\n",s.samples,
               fire_state_name(s.state),s.alarm_latched?"true":"false");
    }
    return 0;
}
