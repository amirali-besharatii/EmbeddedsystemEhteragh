# HW-02 — Extended FSM and Time Management

منبع: [سرفصل استاد، جلسه ۲](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)

## State Variables
- warning_count: تعداد نمونه‌های هشدار متوالی.
- critical_count: تعداد نمونه‌های بحرانی متوالی.
- elapsed_ticks: زمان منطقی سپری‌شده در حالت.

## Guards
- G1: warning_count >= 2 برای ورود به WARNING.
- G2: critical_count >= 1 برای ورود به ALARM.
- G3: elapsed_ticks >= 5 و state == WARNING برای ثبت هشدار پایدار.

## Actions
ورود به WARNING رویداد هشدار را ثبت و تایمر را صفر می‌کند؛ ورود به ALARM پرچم نرم‌افزاری را latch می‌کند؛ ورودی NORMAL شمارنده‌های متوالی را پاک می‌کند؛ reset فقط پس از acknowledgement و عادی بودن ورودی شبیه‌سازی‌شده پذیرفته می‌شود.

```mermaid
stateDiagram-v2
 [*] --> MONITORING
 MONITORING --> WARNING: warning_count >= 2 / emit_warning
 MONITORING --> ALARM: critical_count >= 1 / emit_alarm
 WARNING --> ALARM: critical_count >= 1 / emit_alarm
 WARNING --> MONITORING: normal_count >= 2
 WARNING --> WARNING: elapsed_ticks >= 5 / mark_persistent
 ALARM --> MONITORING: acknowledged AND normal_input
```
تایمر فقط شمارنده منطقی تمرین است، نه زمان پاسخ معتبر برای سامانه واقعی.
