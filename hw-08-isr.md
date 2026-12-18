# HW-08 — Interrupts and ISR

منبع: [سرفصل استاد، جلسه ۸](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)

## Polling در برابر Interrupt

- **Polling:** برنامه در فواصل مشخص وضعیت رویداد را بررسی می‌کند. تأخیر کشف رویداد به دوره polling و زمان اجرای مسیر برنامه وابسته است.
- **Interrupt:** سخت‌افزار/محیط اجرا وقوع رویداد را به CPU اعلام می‌کند تا handler مربوط اجرا شود. این روش می‌تواند polling مکرر را حذف کند، اما اولویت، همزمانی و زمان ورود باید تحلیل شوند.

## جدول بردار وقفه (IVT)

IVT نگاشتی از شناسه منبع وقفه به آدرس handler است. جدول زیر فقط نمونه مفهومی است و شماره‌ها و اولویت‌ها فرضی‌اند:

| شناسه فرضی | منبع | Handler | اولویت نمونه |
|---|---|---|---|
| IRQ0 | رویداد نمونه‌برداری | SAMPLE_EVENT_ISR | بالا |
| IRQ1 | رویداد زمان‌سنج | TIMER_ISR | متوسط |
| IRQ2 | رویداد گزارش | REPORT_ISR | پایین |

در این مثال IRQ0 نسبت به IRQ1 و IRQ2 اولویت بیشتری دارد. اولویت واقعی و قواعد تو در توشدن وقفه‌ها به معماری پردازنده و پیکربندی کنترلر وقفه وابسته‌اند.

## شبه‌کد C برای ISR و پردازش معوق

\`\`\`c
#include <stdbool.h>
#include <stdint.h>

/* Conceptual flags; no MCU-specific register or vector addresses. */
static volatile bool sample_event_pending = false;
static volatile uint32_t timer_ticks = 0U;

/* IVT concept: IRQ0 -> SAMPLE_EVENT_ISR */
void SAMPLE_EVENT_ISR(void)
{
    sample_event_pending = true;
}

/* IVT concept: IRQ1 -> TIMER_ISR */
void TIMER_ISR(void)
{
    ++timer_ticks;
}

/* Main loop / deferred context */
void process_pending_events(void)
{
    if (sample_event_pending) {
        sample_event_pending = false;
        /* Process one synthetic sample outside the ISR. */
    }
}
\`\`\`

در پیاده‌سازی واقعی، اشتراک داده بین ISR و برنامه اصلی باید با قواعد اتمیک/بحرانی همان پلتفرم محافظت شود؛ `volatile` به‌تنهایی اتمیک‌بودن یا ایمنی همزمانی را تضمین نمی‌کند. توابع ISR باید کوتاه بمانند و پردازش سنگین به context اصلی یا Task واگذار شود.

## Interrupt Latency

Interrupt latency فاصله زمانی بین درخواست وقفه و شروع اجرای ISR است. عوامل مؤثر:
- تکمیل دستور جاری و زمان ورود/خروج context؛
- اجرای ISRهای با اولویت بالاتر؛
- غیرفعال‌بودن موقت وقفه‌ها یا critical section؛
- تأخیر کنترلر وقفه و حافظه.

برای اولویت‌بندی، رویداد نمونه‌برداری در این مثال بالاتر از گزارش‌گیری قرار گرفته است؛ زیرا دریافت نمونه در مدل، مبنای به‌روزرسانی FSM است. اعداد زمانی واقعی بدون پردازنده و اندازه‌گیری مشخص قابل اعلام نیستند.
