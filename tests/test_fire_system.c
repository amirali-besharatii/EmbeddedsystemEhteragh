#include <assert.h>
#include "fire_system.h"

int main(void)
{
    fire_system_t s;
    unsigned i;

    fire_system_init(&s);
    assert(s.state == FIRE_MONITORING);
    assert(s.safety_state == SAFETY_NORMAL);
    assert(!s.alarm_latched);
    assert(!s.persistent_warning);

    /* Two consecutive warning samples satisfy the Extended-FSM guard. */
    fire_system_step(&s, FIRE_WARNING_EVENT);
    assert(s.state == FIRE_MONITORING);
    fire_system_step(&s, FIRE_WARNING_EVENT);
    assert(s.state == FIRE_WARNING);
    assert(s.safety_state == SAFETY_CAUTION);
    assert(s.warning_count == 2U);

    /* Five further sensor ticks mark the warning as persistent. */
    for (i = 0U; i < 5U; ++i) {
        fire_system_step(&s, FIRE_WARNING_EVENT);
    }
    assert(s.elapsed_ticks == 5U);
    assert(s.persistent_warning);

    /* Two consecutive normal samples clear WARNING and its timer. */
    fire_system_step(&s, FIRE_NORMAL);
    assert(s.state == FIRE_WARNING);
    fire_system_step(&s, FIRE_NORMAL);
    assert(s.state == FIRE_MONITORING);
    assert(s.safety_state == SAFETY_NORMAL);
    assert(!s.persistent_warning);
    assert(s.elapsed_ticks == 0U);

    /* A critical sample enters the latched alarm state immediately. */
    fire_system_step(&s, FIRE_CRITICAL);
    assert(s.state == FIRE_ALARM);
    assert(s.safety_state == SAFETY_EMERGENCY_LATCHED);
    assert(s.alarm_latched);

    /* Acknowledgement alone is rejected while the latest input is not normal. */
    fire_system_step(&s, FIRE_ACK_RESET);
    assert(s.state == FIRE_ALARM);
    assert(s.safety_state == SAFETY_EMERGENCY_LATCHED);

    /* A normal sensor sample followed by acknowledgement clears the latch. */
    fire_system_step(&s, FIRE_NORMAL);
    assert(s.state == FIRE_ALARM);
    fire_system_step(&s, FIRE_ACK_RESET);
    assert(s.state == FIRE_MONITORING);
    assert(s.safety_state == SAFETY_NORMAL);
    assert(!s.alarm_latched);

    assert(s.samples == 11U);
    assert(fire_state_name(FIRE_MONITORING)[0] == 'M');
    assert(fire_state_name((fire_state_t)99)[0] == 'U');

    return 0;
}
