# HW-09 — RTOS and Multitasking

منبع: [سرفصل استاد، جلسه ۹](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)

| Task | مسئولیت | دوره فرضی |
|---|---|---:|
| T_Sample | دریافت نمونه ساختگی | 100ms |
| T_Classify | به‌روزرسانی FSM | 100ms |
| T_Log | ثبت رویداد | 500ms |
| T_Report | آماده‌سازی گزارش | 1000ms |

دوره‌ها فقط ورودی محاسبات تمرینی‌اند. Thread/Task واحد مستقل زمان‌بندی است. برای منبع مشترک مانند event log از Mutex استفاده می‌شود؛ Semaphore یا Event Group می‌تواند اعلان داده جدید را منتقل کند.

Race Condition یعنی نتیجه به ترتیب زمان‌بندی دسترسی‌های همزمان وابسته شود. Deadlock با ترتیب ثابت گرفتن قفل‌ها، critical section کوتاه و پرهیز از انتظار نامحدود هنگام نگه‌داشتن قفل دیگر کاهش می‌یابد.

```c
/* API-neutral RTOS pseudocode; requires a real RTOS port to compile. */
void classifier_task(void *arg) {
    for (;;) {
        sample_t s = wait_for_synthetic_sample();
        mutex_lock(&model_mutex);
        model_update(&model, &s);
        mutex_unlock(&model_mutex);
        notify_logger();
        task_delay_ms(100);
    }
}
```

این قطعه شبه‌کد است؛ هیچ سنسور یا عملگر فیزیکی را راه‌اندازی نمی‌کند.
