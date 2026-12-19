# HW-02 — Extended FSM and Time Management

مطالعهٔ تکمیلی: [برنامهٔ درس RTES، جلسه ۲](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)

این مدل، FSM پایه را با متغیرهای حالت، Guard، Action و تایمر منطقی توسعه می‌دهد. هر فراخوانی `fire_system_step` یک رویداد نمونه‌برداری‌شده یا فرمان تأیید را پردازش می‌کند.

## State Variables

| متغیر | نوع/محدوده | کاربرد |
|---|---|---|
| `warning_count` | شمارنده اشباع‌شونده | تعداد نمونه‌های هشدار متوالی |
| `normal_count` | شمارنده اشباع‌شونده | تعداد نمونه‌های عادی متوالی |
| `critical_count` | شمارنده اشباع‌شونده | تعداد نمونه‌های بحرانی متوالی |
| `elapsed_ticks` | شمارنده منطقی | تعداد tickهای پردازش‌شده در حالت WARNING |
| `input_is_normal` | Boolean | عادی‌بودن آخرین نمونه حسگر |
| `persistent_warning` | Boolean | ثبت عبور زمان منطقی هشدار از آستانه پایداری |
| `alarm_latched` | Boolean | نگه‌داشتن وضعیت ALARM تا Reset معتبر |

شمارنده‌ها اشباع می‌شوند و از سرریز عددی جلوگیری می‌کنند. با دورهٔ نمونه‌برداری فرضی ۱۰۰ میلی‌ثانیه، پنج tick منطقی معادل ۵۰۰ میلی‌ثانیه در مدل است؛ این زمان فقط فرض شبیه‌سازی است و تضمین زمانی سخت‌افزاری نیست. فرمان ACK_RESET نمونه حسگر نیست و مقدار آخرین ورودی حسگر را تغییر نمی‌دهد.

## Guards

- **G1:** اگر `warning_count >= 2` باشد، ورود به WARNING مجاز است.
- **G2:** اگر `critical_count >= 1` باشد، ورود به ALARM مجاز است.
- **G3:** اگر `normal_count >= 2` باشد، خروج از WARNING به MONITORING مجاز است.
- **G4:** خروج از ALARM فقط وقتی مجاز است که رویداد `ACK_RESET` دریافت شود و `input_is_normal == true` باشد.
- **G5:** در حالت WARNING، `elapsed_ticks` در هر نمونه حسگری افزایش می‌یابد؛ با رسیدن آن به ۵، پرچم `persistent_warning` فعال می‌شود.

## Actions

- دریافت WARNING: شمارنده هشدار افزایش و شمارنده عادی صفر می‌شود.
- دریافت NORMAL: شمارنده عادی افزایش و شمارنده‌های هشدار/بحرانی متوالی صفر می‌شوند.
- دریافت CRITICAL: شمارنده بحرانی افزایش می‌یابد و ورود به ALARM و فعال‌شدن latch انجام می‌شود.
- ورود به WARNING: تایمر منطقی و پرچم پایداری صفر می‌شوند.
- دریافت ACK_RESET در ALARM: فقط در صورت عادی‌بودن آخرین ورودی، وضعیت ALARM و latch پاک می‌شوند.
- خروج از WARNING: تایمر و پرچم پایداری پاک می‌شوند.

## نمودار Extended FSM

```mermaid
stateDiagram-v2
 [*] --> MONITORING
 MONITORING --> WARNING: warning_count >= 2 / reset elapsed_ticks
 MONITORING --> ALARM: critical_count >= 1 / set alarm_latched
 WARNING --> WARNING: sensor_event / increment elapsed_ticks
 WARNING --> WARNING: elapsed_ticks >= 5 / set persistent_warning
 WARNING --> MONITORING: normal_count >= 2 / clear warning counters and timer
 WARNING --> ALARM: critical_count >= 1 / set alarm_latched
 ALARM --> ALARM: NOT (ACK_RESET AND input_is_normal)
 ALARM --> MONITORING: ACK_RESET AND input_is_normal / clear alarm_latched
```

## ارتباط با پیاده‌سازی

متغیرها و Guardهای این سند در `src/fire_system.h` و `src/fire_system.c` پیاده‌سازی شده‌اند و سناریوهای اصلی در `tests/test_fire_system.c` آزمون‌پذیرند. تایمر این تمرین شمارنده منطقی است، نه ساعت سخت‌افزاری یا تضمین زمان پاسخ واقعی.
