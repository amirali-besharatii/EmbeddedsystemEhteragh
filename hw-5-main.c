/* HW-05 — Standard C FSM skeleton; simulation only. */
#include <stdbool.h>
#include <stdint.h>
typedef enum { MONITORING, WARNING, ALARM } state_t;
typedef enum { NORMAL_SAMPLE, WARNING_SAMPLE, CRITICAL_SAMPLE, ACK_RESET } event_t;
typedef struct { state_t state; uint32_t samples; bool alarm_latched; } context_t;

static void init(context_t *c) {
    if (!c) return;
    c->state = MONITORING; c->samples = 0U; c->alarm_latched = false;
}
static void step(context_t *c, event_t e) {
    if (!c) return;
    ++c->samples;
    switch (c->state) {
    case MONITORING:
        if (e == WARNING_SAMPLE) c->state = WARNING;
        else if (e == CRITICAL_SAMPLE) { c->state = ALARM; c->alarm_latched = true; }
        break;
    case WARNING:
        if (e == NORMAL_SAMPLE) c->state = MONITORING;
        else if (e == CRITICAL_SAMPLE) { c->state = ALARM; c->alarm_latched = true; }
        break;
    case ALARM:
        if (e == ACK_RESET) { c->state = MONITORING; c->alarm_latched = false; }
        break;
    default: c->state = ALARM; c->alarm_latched = true; break;
    }
}
int main(void) {
    context_t model; init(&model);
    step(&model, NORMAL_SAMPLE); step(&model, WARNING_SAMPLE);
    return model.state == WARNING ? 0 : 1;
}
