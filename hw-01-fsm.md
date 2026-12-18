# HW-01 — Discrete Systems and Basic FSM

منبع: [سرفصل استاد، جلسه ۱](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)

سیستم گسسته در لحظات نمونه‌برداری به‌روزرسانی می‌شود. مدل رسمی FSM برابر M=(X,Y,S,δ,λ) است:
- Inputs X: NORMAL, WARNING, CRITICAL, RESET
- Outputs Y: STATUS_NORMAL, STATUS_WARNING, STATUS_ALARM
- States S: MONITORING, WARNING, ALARM
- δ: نگاشت حالت فعلی و ورودی به حالت بعدی
- λ: نگاشت حالت به خروجی

## نمودار
```mermaid
stateDiagram-v2
 [*] --> MONITORING
 MONITORING --> WARNING: WARNING
 MONITORING --> ALARM: CRITICAL
 WARNING --> MONITORING: NORMAL
 WARNING --> ALARM: CRITICAL
 ALARM --> MONITORING: acknowledged RESET
 ALARM --> ALARM: other input
```

## جدول انتقال
| حالت فعلی | ورودی | حالت بعدی |
|---|---|---|
| MONITORING | NORMAL | MONITORING |
| MONITORING | WARNING | WARNING |
| MONITORING | CRITICAL | ALARM |
| WARNING | NORMAL | MONITORING |
| WARNING | CRITICAL | ALARM |
| ALARM | غیر از RESET | ALARM |
| ALARM | RESET | MONITORING |

کد متناظر در src قرار می‌گیرد و تست‌ها انتقال‌ها را بررسی می‌کنند. تمام ورودی‌ها ساختگی‌اند و خروجی فقط گزارش وضعیت است.
