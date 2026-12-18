# HW-03 — Composition of State Machines

منبع: [سرفصل استاد، جلسه ۳](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)

## دو ماشین موازی
1. Monitoring FSM: طبقه‌بندی نمونه‌های ساختگی.
2. Safety-supervision FSM: حالت‌های NORMAL، CAUTION و EMERGENCY_LATCHED.

ترکیب همزمان: هر دو FSM در مرز tick از ورودی مشترک استفاده می‌کنند. ترکیب ناهمزمان: رویداد acknowledgement صف می‌شود و در مرز پردازش بعدی مصرف می‌شود.

```mermaid
stateDiagram-v2
 state System {
  state "Monitoring FSM" as M {
   [*] --> MONITORING
   MONITORING --> WARNING: warning
   WARNING --> ALARM: critical
   WARNING --> MONITORING: normal
  }
  --
  state "Safety FSM" as S {
   [*] --> NORMAL
   NORMAL --> CAUTION: warning_event
   CAUTION --> EMERGENCY_LATCHED: alarm_event
   EMERGENCY_LATCHED --> NORMAL: acknowledged_and_normal
  }
 }
```

حالت‌های ایمنی: NORMAL، CAUTION و EMERGENCY_LATCHED. آلارم بر هشدار اولویت دارد و تا acknowledgement معتبر و عادی‌شدن ورودی باقی می‌ماند. هیچ حالت یا انتقالی تجهیزات فیزیکی را کنترل نمی‌کند.
