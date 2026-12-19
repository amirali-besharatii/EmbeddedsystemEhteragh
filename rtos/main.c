/*
 * Educational FreeRTOS application.
 * Samples are generated in software; no physical sensor or actuator is used.
 */
#include <stdio.h>
#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

#include "../src/fire_system.h"
#include "../src/sensor_model.h"

#define SAMPLE_PERIOD_MS       100U
#define LOG_PERIOD_MS          500U
#define REPORT_PERIOD_MS      1000U
#define SAMPLE_QUEUE_LENGTH      1U
#define TASK_STACK_WORDS       512U
#define PRIORITY_SAMPLE          4U
#define PRIORITY_CLASSIFY        3U
#define PRIORITY_LOG             2U
#define PRIORITY_REPORT          1U

typedef struct {
    fire_sensor_sample_t sensors;
} queued_sample_t;

typedef struct {
    fire_system_t fire;
    fire_sensor_quality_t sensor_quality;
    uint32_t samples_received;
    uint32_t unavailable_samples;
} model_snapshot_t;

static QueueHandle_t g_sampleQueue;
static SemaphoreHandle_t g_modelMutex;
static SemaphoreHandle_t g_reportEvent;
static model_snapshot_t g_model;

static queued_sample_t make_synthetic_sample(uint32_t sequence)
{
    queued_sample_t result;

    result.sensors.sequence = sequence;
    result.sensors.temperature_index = 20U;
    result.sensors.smoke_index = 15U;
    result.sensors.temperature_valid = true;
    result.sensors.smoke_valid = true;

    if ((sequence % 17U) == 0U) {
        result.sensors.temperature_index = 92U;
        result.sensors.smoke_index = 88U;
    } else if ((sequence % 7U) == 0U) {
        result.sensors.temperature_index = 65U;
        result.sensors.smoke_index = 25U;
    }

    if ((sequence % 29U) == 0U) {
        result.sensors.smoke_valid = false;
    }
    if ((sequence % 31U) == 0U) {
        result.sensors.temperature_valid = false;
        result.sensors.smoke_valid = false;
    }

    return result;
}

static model_snapshot_t read_model_snapshot(void)
{
    model_snapshot_t snapshot = { 0 };

    if (xSemaphoreTake(g_modelMutex, portMAX_DELAY) == pdPASS) {
        snapshot = g_model;
        (void)xSemaphoreGive(g_modelMutex);
    }

    return snapshot;
}

static void sample_task(void *argument)
{
    TickType_t lastWake = xTaskGetTickCount();
    uint32_t sequence = 0U;
    queued_sample_t sample;
    (void)argument;

    for (;;) {
        ++sequence;
        sample = make_synthetic_sample(sequence);
        (void)xQueueOverwrite(g_sampleQueue, &sample);
        (void)xTaskDelayUntil(&lastWake, pdMS_TO_TICKS(SAMPLE_PERIOD_MS));
    }
}

static void classifier_task(void *argument)
{
    queued_sample_t sample;
    (void)argument;

    for (;;) {
        if (xQueueReceive(g_sampleQueue, &sample, portMAX_DELAY) == pdPASS) {
            fire_event_t event = FIRE_NORMAL;
            fire_sensor_quality_t quality = SENSOR_QUALITY_UNAVAILABLE;
            const bool accepted = fire_sensor_classify(
                &sample.sensors, &event, &quality);

            if (xSemaphoreTake(g_modelMutex, portMAX_DELAY) == pdPASS) {
                ++g_model.samples_received;
                g_model.sensor_quality = quality;

                if (accepted) {
                    fire_system_step(&g_model.fire, event);
                } else {
                    ++g_model.unavailable_samples;
                }

                (void)xSemaphoreGive(g_modelMutex);
                (void)xSemaphoreGive(g_reportEvent);
            }
        }
    }
}

static void log_task(void *argument)
{
    TickType_t lastWake = xTaskGetTickCount();
    (void)argument;

    for (;;) {
        const model_snapshot_t snapshot = read_model_snapshot();
        const fire_system_outputs_t outputs =
            fire_system_get_outputs(&snapshot.fire);

        printf("[LOG] received=%lu accepted=%lu state=%s quality=%s "
               "response=%s warnings=%u alarm=%s\n",
               (unsigned long)snapshot.samples_received,
               (unsigned long)snapshot.fire.samples,
               fire_state_name(snapshot.fire.state),
               fire_sensor_quality_name(snapshot.sensor_quality),
               fire_response_status_name(outputs.response_status),
               (unsigned int)snapshot.fire.warning_count,
               snapshot.fire.alarm_latched ? "latched" : "clear");

        (void)xTaskDelayUntil(&lastWake, pdMS_TO_TICKS(LOG_PERIOD_MS));
    }
}

static void report_task(void *argument)
{
    TickType_t lastWake = xTaskGetTickCount();
    (void)argument;

    for (;;) {
        if (xSemaphoreTake(g_reportEvent, 0U) == pdTRUE) {
            const model_snapshot_t snapshot = read_model_snapshot();
            const fire_system_outputs_t outputs =
                fire_system_get_outputs(&snapshot.fire);

            printf("[REPORT] state=%s response=%s quality=%s unavailable=%lu\n",
                   fire_state_name(snapshot.fire.state),
                   fire_response_status_name(outputs.response_status),
                   fire_sensor_quality_name(snapshot.sensor_quality),
                   (unsigned long)snapshot.unavailable_samples);
        }

        (void)xTaskDelayUntil(&lastWake, pdMS_TO_TICKS(REPORT_PERIOD_MS));
    }
}

int main(void)
{
    fire_system_init(&g_model.fire);
    g_model.sensor_quality = SENSOR_QUALITY_UNAVAILABLE;
    g_model.samples_received = 0U;
    g_model.unavailable_samples = 0U;

    g_sampleQueue = xQueueCreate(SAMPLE_QUEUE_LENGTH, sizeof(queued_sample_t));
    g_modelMutex = xSemaphoreCreateMutex();
    g_reportEvent = xSemaphoreCreateBinary();

    if ((g_sampleQueue == NULL) ||
        (g_modelMutex == NULL) ||
        (g_reportEvent == NULL)) {
        puts("RTOS object creation failed.");
        for (;;) { }
    }

    if ((xTaskCreate(sample_task, "T_Sample", TASK_STACK_WORDS, NULL,
                     PRIORITY_SAMPLE, NULL) != pdPASS) ||
        (xTaskCreate(classifier_task, "T_Classify", TASK_STACK_WORDS, NULL,
                     PRIORITY_CLASSIFY, NULL) != pdPASS) ||
        (xTaskCreate(log_task, "T_Log", TASK_STACK_WORDS, NULL,
                     PRIORITY_LOG, NULL) != pdPASS) ||
        (xTaskCreate(report_task, "T_Report", TASK_STACK_WORDS, NULL,
                     PRIORITY_REPORT, NULL) != pdPASS)) {
        puts("Task creation failed.");
        for (;;) { }
    }

    vTaskStartScheduler();
    for (;;) { }
}
