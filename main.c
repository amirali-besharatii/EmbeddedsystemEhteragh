/*
 * Project entry point.
 *
 * Default build: C11 desktop simulation.
 * FIRE_ISR_EXAMPLE: small interrupt/deferred-work example.
 * FIRE_RTOS_BUILD: FreeRTOS application in rtos/main.c.
 *
 * All project inputs and outputs are software-only examples.
 */
#if defined(FIRE_RTOS_BUILD)

#include "rtos/main.c"

#elif defined(FIRE_ISR_EXAMPLE)

#include <stdint.h>
#include <limits.h>

/* Platform functions must be supplied by the selected target port. */
typedef unsigned int irq_state_t;
extern irq_state_t platform_irq_save_disable(void);
extern void platform_irq_restore(irq_state_t previous_state);

static volatile uint8_t pending_sample_events;

void SAMPLE_EVENT_ISR(void)
{
    if (pending_sample_events < UINT8_MAX) {
        ++pending_sample_events;
    }
}

static uint8_t take_pending_sample_events(void)
{
    irq_state_t previous_state = platform_irq_save_disable();
    uint8_t pending = pending_sample_events;

    pending_sample_events = 0U;
    platform_irq_restore(previous_state);
    return pending;
}

int main(void)
{
    uint32_t processed_events = 0U;

    for (;;) {
        const uint8_t pending = take_pending_sample_events();
        processed_events += pending;
        (void)processed_events;
        /* Deferred application processing belongs here, outside the ISR. */
    }
}

#else

#include "src/main.c"

#endif
