# HW-01 — Discrete Systems and Basic FSM

مطالعهٔ تکمیلی: [برنامهٔ درس RTES، جلسه ۱](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)

## تعریف سیستم گسسته و پنج‌تایی FSM

سیستم در لحظات نمونه‌برداری ورودی را دریافت می‌کند و بر اساس حالت فعلی و ورودی، حالت بعدی و خروجی را تعیین می‌کند. مدل رسمی:

\[
M=(X,Y,S,\delta,\lambda)
\]

- **Inputs (X):** مجموعه رویدادهای ورودی: `NORMAL`، `WARNING`، `CRITICAL` و `ACK_RESET`.
- **Outputs (Y):** `STATUS_NORMAL`، `STATUS_WARNING` و `STATUS_ALARM`.
- **States (S):** `MONITORING`، `WARNING` و `ALARM`.
- **Transition function (δ):** تابع تعیین حالت بعدی بر اساس حالت فعلی و ورودی.
- **Output function (λ):** تابع تعیین خروجی متناظر با حالت فعلی.

## تابع خروجی λ

| حالت | خروجی |
|---|---|
| MONITORING | STATUS_NORMAL |
| WARNING | STATUS_WARNING |
| ALARM | STATUS_ALARM |

## نمودار حالت

```mermaid
stateDiagram-v2
 [*] --> MONITORING
 MONITORING --> MONITORING: NORMAL
 MONITORING --> WARNING: WARNING
 MONITORING --> ALARM: CRITICAL
 WARNING --> MONITORING: NORMAL
 WARNING --> WARNING: WARNING
 WARNING --> ALARM: CRITICAL
 ALARM --> ALARM: any event except valid reset
 ALARM --> MONITORING: ACK_RESET and latest input NORMAL
```

## جدول انتقال δ

| حالت فعلی | ورودی / شرط | حالت بعدی |
|---|---|---|
| MONITORING | NORMAL | MONITORING |
| MONITORING | WARNING | WARNING |
| MONITORING | CRITICAL | ALARM |
| WARNING | NORMAL | MONITORING |
| WARNING | WARNING | WARNING |
| WARNING | CRITICAL | ALARM |
| ALARM | هر رویداد غیر از Reset معتبر | ALARM |
| ALARM | ACK_RESET و عادی‌بودن آخرین ورودی | MONITORING |

در مدل پایه، Reset یک فرمان تأیید است و تنها وقتی پذیرفته می‌شود که آخرین ورودی حسگر شبیه‌سازی‌شده عادی باشد. جزئیات شمارنده‌ها و Guardها در Extended FSM جلسه ۲ تعریف می‌شوند.

**خروجی اجرایی:** این تمرین یک مدل آموزشی است؛ خروجی‌ها فقط برچسب‌های نرم‌افزاری‌اند و فرمانی به عملگر واقعی ارسال نمی‌شود.
