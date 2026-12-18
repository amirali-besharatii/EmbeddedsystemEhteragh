/*
 * Educational FreeRTOS application.
 * All inputs are synthetic; this program does not access physical sensors
 * or control actuators.
 */
#include <stdio.h>
#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

#define SAMPLE_PERIOD_MS       100U
#define LOG_PERIOD_MS          500U
#define REPORT_PERIOD_MS      1000U
#define SAMPLE_QUEUE_LENGTH      1U

#define TASK_STACK_WORDS       512U
#define PRIORITY_SAMPLE          4U
#define PRIORITY_CLASSIFY        3U
#define PRIORITY_LOG             2U
#define PRIORITY_REPORT          1U

typedef enum {
    INPUT_NORMAL = 0,
    INPUT_WARNING,
    INPUT_CRITICAL
} input_level_t;

typedef enum {
    STATE_MONITORING = 0,
    STATE_WARNING,
    STATE_ALARM
} model_state_t;

typedef struct {
    uint32_t sequence;
    input_level_t level;
} sample_t;

typedef struct {
    model_state_t state;
    uint32_t samples_processed;
    uint32_t warnings;
    uint32_t alarms;
} model_snapshot_t;

static QueueHandle_t g_sampleQueue;
static SemaphoreHandle_t g_modelMutex;
static SemaphoreHandle_t g_reportEvent;
static model_snapshot_t g_model;

static const char *state_name(model_state_t state)
{
    switch (state) {
    case STATE_MONITORING: return "MONITORING";
    case STATE_WARNING:    return "WARNING";
    case STATE_ALARM:      return "ALARM";
    default:               return "UNKNOWN";
    }
}

/* Synthetic input generator: replaces a physical sensor in this exercise. */
static input_level_t synthetic_input(uint32_t sequence)
{
    if ((sequence % 17U) == 0U) {
        return INPUT_CRITICAL;
    }
    if ((sequence % 7U) == 0U) {
        return INPUT_WARNING;
    }
    return INPUT_NORMAL;
}

static void sample_task(void *argument)
{
    TickType_t lastWake = xTaskGetTickCount();
    uint32_t sequence = 0U;
    sample_t sample;
    (void) argument;

    for (;;) {
        ++sequence;
        sample.sequence = sequence;
        sample.level = synthetic_input(sequence);

        /* Queue is the producer-consumer boundary between two Tasks. */
        (void) xQueueOverwrite(g_sampleQueue, &sample);

        (void) xTaskDelayUntil(&lastWake, pdMS_TO_TICKS(SAMPLE_PERIOD_MS));
    }
}

static void classifier_task(void *argument)
{
    sample_t sample;
    (void) argument;

    for (;;) {
        if (xQueueReceive(g_sampleQueue, &sample, portMAX_DELAY) == pdPASS) {
            if (xSemaphoreTake(g_modelMutex, portMAX_DELAY) == pdPASS) {
                ++g_model.samples_processed;

                switch (g_model.state) {
                case STATE_MONITORING:
                    if (sample.level == INPUT_WARNING) {
                        g_model.state = STATE_WARNING;
                        ++g_model.warnings;
                    } else if (sample.level == INPUT_CRITICAL) {
                        g_model.state = STATE_ALARM;
                        ++g_model.alarms;
                    }
                    break;

                case STATE_WARNING:
                    if (sample.level == INPUT_NORMAL) {
                        g_model.state = STATE_MONITORING;
                    } else if (sample.level == INPUT_CRITICAL) {
                        g_model.state = STATE_ALARM;
                        ++g_model.alarms;
                    }
                    break;

                case STATE_ALARM:
                    /* Latched in this simplified model; no physical reset. */
                    break;

                default:
                    g_model.state = STATE_ALARM;
                    ++g_model.alarms;
                    break;
                }

                (void) xSemaphoreGive(g_modelMutex);
                (void) xSemaphoreGive(g_reportEvent);
            }
        }
    }
}

static model_snapshot_t read_model_snapshot(void)
{
    model_snapshot_t snapshot = { STATE_ALARM, 0U, 0U, 0U };

    if (xSemaphoreTake(g_modelMutex, portMAX_DELAY) == pdPASS) {
        snapshot = g_model;
        (void) xSemaphoreGive(g_modelMutex);
    }

    return snapshot;
}

static void log_task(void *argument)
{
    TickType_t lastWake = xTaskGetTickCount();
    (void) argument;

    for (;;) {
        const model_snapshot_t snapshot = read_model_snapshot();

        printf("[LOG] samples=%lu state=%s warnings=%lu alarms=%lu\n",
               (unsigned long) snapshot.samples_processed,
               state_name(snapshot.state),
               (unsigned long) snapshot.warnings,
               (unsigned long) snapshot.alarms);

        (void) xTaskDelayUntil(&lastWake, pdMS_TO_TICKS(LOG_PERIOD_MS));
    }
}

static void report_task(void *argument)
{
    TickType_t lastWake = xTaskGetTickCount();
    (void) argument;

    for (;;) {
        /* Binary semaphore coalesces updates until the next report period. */
        if (xSemaphoreTake(g_reportEvent, 0U) == pdTRUE) {
            const model_snapshot_t snapshot = read_model_snapshot();

            printf("[REPORT] state=%s processed=%lu\n",
                   state_name(snapshot.state),
                   (unsigned long) snapshot.samples_processed);
        }

        (void) xTaskDelayUntil(&lastWake, pdMS_TO_TICKS(REPORT_PERIOD_MS));
    }
}

int main(void)
{
    g_model.state = STATE_MONITORING;
    g_model.samples_processed = 0U;
    g_model.warnings = 0U;
    g_model.alarms = 0U;

    g_sampleQueue = xQueueCreate(SAMPLE_QUEUE_LENGTH, sizeof(sample_t));
    g_modelMutex = xSemaphoreCreateMutex();
    g_reportEvent = xSemaphoreCreateBinary();

    if ((g_sampleQueue == NULL) ||
        (g_modelMutex == NULL) ||
        (g_reportEvent == NULL)) {
        puts("RTOS object creation failed.");
        for (;;) { }
    }

    if (xTaskCreate(sample_task, "T_Sample", TASK_STACK_WORDS, NULL,
                    PRIORITY_SAMPLE, NULL) != pdPASS ||
        xTaskCreate(classifier_task, "T_Classify", TASK_STACK_WORDS, NULL,
                    PRIORITY_CLASSIFY, NULL) != pdPASS ||
        xTaskCreate(log_task, "T_Log", TASK_STACK_WORDS, NULL,
                    PRIORITY_LOG, NULL) != pdPASS ||
        xTaskCreate(report_task, "T_Report", TASK_STACK_WORDS, NULL,
                    PRIORITY_REPORT, NULL) != pdPASS) {
        puts("Task creation failed.");
        for (;;) { }
    }

    vTaskStartScheduler();

    /* Reaching this point normally indicates scheduler startup failure. */
    for (;;) { }
}
