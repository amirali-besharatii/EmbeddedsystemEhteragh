# HW-08 — Interrupts and ISR

منبع: [سرفصل استاد، جلسه ۸](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)

Polling شرط را دوره‌ای بررسی می‌کند؛ تأخیر به فاصله polling و مسیر اجرا وابسته است. Interrupt رویداد را به CPU اعلام می‌کند و می‌تواند بررسی بیهوده را کم کند، اما اولویت و همزمانی باید مدیریت شود.

IVT شناسه منبع وقفه را به handler مربوط نگاشت می‌کند. ISR بهتر است کوتاه و محدود باشد و فقط پرچم/رویداد را ثبت کند؛ پردازش طولانی به task یا حلقه اصلی واگذار می‌شود.

```c
/* Conceptual pseudocode only; no MCU registers or hardware setup. */
volatile bool sample_event_pending = false;
void SAMPLE_EVENT_ISR(void) {
    sample_event_pending = true;
}
/* Main loop: if pending, clear flag and process next synthetic sample. */
```

Interrupt latency زمان بین درخواست وقفه و شروع اجرای ISR است. عوامل مؤثر: وقفه‌های با اولویت بالاتر، ناحیه‌های غیرفعال‌سازی وقفه، تکمیل دستور جاری و سربار ورود. زمان واقعی باید روی هدف مشخص اندازه‌گیری شود.
