/* HW-05 — Standard C FSM skeleton; educational simulation only.
 * Further reading: https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md
 */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define WARNING_THRESHOLD 2U
#define NORMAL_CLEAR_THRESHOLD 2U

typedef enum {
    MONITORING = 0,
    WARNING,
    ALARM
} state_t;

typedef enum {
    NORMAL_SAMPLE = 0,
    WARNING_SAMPLE,
    CRITICAL_SAMPLE,
    ACK_RESET
} event_t;

typedef struct {
    state_t state;
    uint32_t sensor_samples;
    uint8_t warning_count;
    uint8_t normal_count;
    bool latest_input_normal;
    bool alarm_latched;
} context_t;

/* Initialization establishes a deterministic initial state. */
static void fire_init(context_t *context)
{
    if (context == NULL) {
        return;
    }

    context->state = MONITORING;
    context->sensor_samples = 0U;
    context->warning_count = 0U;
    context->normal_count = 0U;
    context->latest_input_normal = true;
    context->alarm_latched = false;
}

/* One event is processed per call; ACK_RESET is not a sensor sample. */
static void fire_step(context_t *context, event_t event)
{
    if (context == NULL) {
        return;
    }

    switch (event) {
    case NORMAL_SAMPLE:
        ++context->sensor_samples;
        context->latest_input_normal = true;
        context->warning_count = 0U;
        if (context->normal_count < NORMAL_CLEAR_THRESHOLD) {
            ++context->normal_count;
        }
        break;

    case WARNING_SAMPLE:
        ++context->sensor_samples;
        context->latest_input_normal = false;
        context->normal_count = 0U;
        if (context->warning_count < WARNING_THRESHOLD) {
            ++context->warning_count;
        }
        break;

    case CRITICAL_SAMPLE:
        ++context->sensor_samples;
        context->latest_input_normal = false;
        context->normal_count = 0U;
        context->warning_count = 0U;
        break;

    case ACK_RESET:
        /* Command event: it does not change the latest sensor reading. */
        break;

    default:
        return;
    }

    switch (context->state) {
    case MONITORING:
        if (event == CRITICAL_SAMPLE) {
            context->state = ALARM;
            context->alarm_latched = true;
        } else if (context->warning_count >= WARNING_THRESHOLD) {
            context->state = WARNING;
        }
        break;

    case WARNING:
        if (event == CRITICAL_SAMPLE) {
            context->state = ALARM;
            context->alarm_latched = true;
        } else if (context->normal_count >= NORMAL_CLEAR_THRESHOLD) {
            context->state = MONITORING;
            context->warning_count = 0U;
            context->normal_count = 0U;
        }
        break;

    case ALARM:
        if ((event == ACK_RESET) && context->latest_input_normal) {
            context->state = MONITORING;
            context->alarm_latched = false;
            context->warning_count = 0U;
            context->normal_count = 0U;
        }
        break;

    default:
        context->state = ALARM;
        context->alarm_latched = true;
        break;
    }
}

int main(void)
{
    context_t model;

    fire_init(&model);
    fire_step(&model, WARNING_SAMPLE);
    fire_step(&model, WARNING_SAMPLE);

    (void)printf("state=%d samples=%lu latched=%s\n",
                 (int)model.state,
                 (unsigned long)model.sensor_samples,
                 model.alarm_latched ? "true" : "false");

    return (model.state == WARNING) ? 0 : 1;
}

/*
 * Embedded processor notes:
 * - C statements are translated by the compiler into target instructions;
 *   exact assembly depends on the MCU, compiler, ABI and optimization flags.
 * - A pipelined CPU may stall or flush its pipeline on hazards, branches
 *   or memory delays. No cycle count is claimed without a target.
 * - Inspect compiler assembly output (for example, GCC -S) for a selected
 *   target; do not assume one C statement maps to one machine instruction.
 */
