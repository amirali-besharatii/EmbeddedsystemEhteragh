# HW-03 — Composition of State Machines

منبع: [سرفصل استاد، جلسه ۳](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)

## تفکیک به دو ماشین حالت موازی

مدل به دو FSM با مسئولیت‌های مستقل تقسیم می‌شود:

1. **Monitoring FSM:** طبقه‌بندی نمونه‌ها و تعیین وضعیت MONITORING، WARNING یا ALARM.
2. **Safety-supervision FSM:** نظارت بر وضعیت کلی و نگه‌داشتن حالت‌های NORMAL، CAUTION یا EMERGENCY_LATCHED.

هر دو ماشین در هر فراخوانی گام سیستم، ورودی/رویداد مشترک را مشاهده می‌کنند. خروجی Monitoring FSM به‌عنوان رویداد وضعیت برای Safety FSM استفاده می‌شود.

## تعریف حالت‌ها و رابط

| Monitoring FSM | Safety FSM | معنی |
|---|---|---|
| MONITORING | NORMAL | نمونه‌ها عادی‌اند |
| WARNING | CAUTION | وضعیت هشدار ثبت شده است |
| ALARM | EMERGENCY_LATCHED | وضعیت بحرانی قفل شده است |

رویدادهای رابط:
- `MONITORING` → درخواست قرارگرفتن Safety FSM در NORMAL.
- `WARNING` → درخواست CAUTION.
- `ALARM` → درخواست EMERGENCY_LATCHED.
- `ACK_RESET` همراه با آخرین ورودی عادی → اجازه خروج از حالت قفل‌شده.

## نوع ترکیب

- **Synchronous composition:** هر دو ماشین در مرز فراخوانی `fire_system_step` به‌روزرسانی می‌شوند؛ بنابراین snapshot حالت‌ها پس از هر گام با هم سازگار است.
- **Asynchronous composition:** فرمان ACK_RESET می‌تواند به‌عنوان رویداد مستقل از نمونه حسگر برسد و در گام پردازش خود مصرف شود؛ فرمان تأیید، داده حسگر محسوب نمی‌شود.
- **Hierarchical composition:** کل سیستم شامل دو ناحیه حالت Monitoring و Safety-supervision است.
- **Safety modes:** حالت‌های NORMAL، CAUTION و EMERGENCY_LATCHED، که حالت بحرانی تا Reset معتبر باقی می‌ماند.

## نمودار ترکیبی

\`\`\`mermaid
stateDiagram-v2
 state System {
  state "Monitoring FSM" as M {
   [*] --> MONITORING
   MONITORING --> WARNING: warning threshold
   WARNING --> MONITORING: normal threshold
   MONITORING --> ALARM: critical event
   WARNING --> ALARM: critical event
  }
  --
  state "Safety-supervision FSM" as S {
   [*] --> NORMAL
   NORMAL --> CAUTION: monitoring_warning
   CAUTION --> NORMAL: monitoring_normal
   NORMAL --> EMERGENCY_LATCHED: monitoring_alarm
   CAUTION --> EMERGENCY_LATCHED: monitoring_alarm
   EMERGENCY_LATCHED --> NORMAL: acknowledged_and_latest_input_normal
  }
 }
}
\`\`\`

## پیاده‌سازی و سازگاری

در `src/fire_system.h` دو نوع حالت مستقل `fire_state_t` و `safety_state_t` در context نگهداری می‌شوند. `src/fire_system.c` ابتدا Monitoring FSM را به‌روزرسانی و سپس وضعیت حاصل را به Safety FSM اعمال می‌کند. تست‌ها سازگاری NORMAL/CAUTION/EMERGENCY_LATCHED و ماندگاری حالت اضطراری را بررسی می‌کنند.

این مدل صرفاً شبیه‌سازی آموزشی است و هیچ منطق مستقلی برای کنترل تجهیزات فیزیکی ندارد.
