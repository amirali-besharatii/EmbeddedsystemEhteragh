# HW-08 — Interrupts and ISR

مطالعهٔ تکمیلی: [برنامهٔ درس RTES، جلسه ۸](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)

## Polling در برابر Interrupt

- **Polling:** برنامه در فواصل مشخص وضعیت رویداد را بررسی می‌کند. تأخیر کشف رویداد به دوره polling و زمان اجرای مسیر برنامه وابسته است.
- **Interrupt:** کنترلر وقفه وقوع رویداد را به CPU اعلام می‌کند تا handler مربوط اجرا شود. این روش می‌تواند polling مکرر را حذف کند، اما اولویت، همزمانی و زمان ورود باید تحلیل شوند.

## جدول بردار وقفه (IVT)

IVT نگاشتی از منبع وقفه به handler است. جدول زیر نمونه مفهومی با شناسه و اولویت فرضی است؛ آدرس واقعی بردارها به MCU وابسته است.

| شناسه فرضی | منبع | Handler | اولویت نمونه |
|---|---|---|---|
| IRQ0 | رویداد نمونه‌برداری | SAMPLE_EVENT_ISR | بالا |
| IRQ1 | رویداد زمان‌سنج | TIMER_ISR | متوسط |
| IRQ2 | رویداد گزارش | REPORT_ISR | پایین |

در این مدل IRQ0 بالاترین اولویت را دارد. قواعد nesting، preemption و اولویت عددی در کنترلرهای مختلف متفاوت‌اند.

## مسیر پردازش: از وقفه تا منطق اصلی

1. منبع سخت‌افزاری درخواست وقفه تولید می‌کند.
2. کنترلر وقفه، handler متناسب را انتخاب می‌کند.
3. ISR فقط وضعیت/داده ضروری را ثبت و یک رویداد برای پردازش معوق علامت‌گذاری می‌کند.
4. برنامه اصلی یا Task رویداد ثبت‌شده را در context غیر ISR مصرف می‌کند.
5. پردازش سنگین، چاپ، تخصیص حافظه و منطق طولانی از ISR خارج نگه داشته می‌شود.

## شبه‌کد C برای ISR و پردازش معوق

نمونه زیر مفهومی است. توابع platform_irq_save_disable و platform_irq_restore باید توسط لایه پلتفرم و مطابق معماری هدف پیاده‌سازی شوند؛ این‌ها API استاندارد C نیستند.

~~~c
#include <stdint.h>
#include <stdbool.h>

/* Shared between ISR and foreground context. */
static volatile uint8_t pending_samples = 0U;
static volatile uint32_t timer_ticks = 0U;

/* Conceptual IVT mapping: IRQ0 -> SAMPLE_EVENT_ISR. */
void SAMPLE_EVENT_ISR(void)
{
    /* Saturating counter avoids wraparound; overflow policy is explicit. */
    if (pending_samples < UINT8_MAX) {
        ++pending_samples;
    }
}

/* Conceptual IVT mapping: IRQ1 -> TIMER_ISR. */
void TIMER_ISR(void)
{
    ++timer_ticks;
}

/* Platform-specific interrupt mask token and functions. */
typedef unsigned int irq_state_t;
extern irq_state_t platform_irq_save_disable(void);
extern void platform_irq_restore(irq_state_t previous_state);

static uint8_t take_pending_samples(void)
{
    irq_state_t previous_state;
    uint8_t count;

    previous_state = platform_irq_save_disable();
    count = pending_samples;
    pending_samples = 0U;
    platform_irq_restore(previous_state);

    return count;
}

void process_pending_events(void)
{
    uint8_t count = take_pending_samples();

    while (count > 0U) {
        --count;
        /* Process one recorded synthetic sample outside the ISR. */
    }
}
~~~

شمارنده نمونه، به‌جای یک پرچم ساده، تعداد رویدادهای ثبت‌شده را تا سقف نوع داده نگه می‌دارد. اگر سقف پر شود، رویدادهای بیشتر شمرده نمی‌شوند؛ در سامانه واقعی باید این سیاست overflow متناسب با نیاز پروژه انتخاب و گزارش شود. بخش بحرانی فقط snapshot و پاک‌کردن شمارنده را انجام می‌دهد.

## داده مشترک، اتمیک‌بودن و Critical Section

- volatile به کامپایلر می‌گوید دسترسی به متغیر ممکن است خارج از جریان عادی تغییر کند؛ اما به‌تنهایی عملیات اتمیک یا محافظت در برابر race condition ایجاد نمی‌کند.
- دسترسی چندبایتی ممکن است روی بعضی MCUها در یک دستور اتمیک نباشد.
- روش محافظت باید با عرض داده، معماری، اولویت وقفه‌ها و API همان پلتفرم سازگار باشد.
- در RTOS، برای ارسال رویداد از ISR باید از API مخصوص ISR همان RTOS استفاده شود؛ نباید API مسدودشونده Task از داخل ISR فراخوانی شود.

## اولویت و Interrupt Latency

Interrupt latency فاصله زمانی بین درخواست وقفه و شروع اجرای ISR است. عوامل مؤثر:
- تکمیل دستور جاری و زمان ورود/ذخیره context؛
- اجرای ISRهای با اولویت بالاتر؛
- غیرفعال‌بودن موقت وقفه‌ها یا طول Critical Section؛
- تأخیر کنترلر وقفه، حافظه و گذرگاه.

در این مثال رویداد نمونه‌برداری اولویت بالاتری از گزارش‌گیری دارد. زمان عددی واقعی بدون MCU، فرکانس، تنظیمات وقفه و ابزار اندازه‌گیری اعلام نمی‌شود.

## محدودیت مدل

شناسه‌های IRQ و توابع پلتفرم فرضی‌اند. این سند شبه‌کد آموزشی است و شامل آدرس بردار واقعی، رجیستر MCU یا درایور سخت‌افزار نیست.
