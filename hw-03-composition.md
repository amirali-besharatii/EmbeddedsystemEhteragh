# HW-03 — Composition of State Machines

مطالعهٔ تکمیلی: [برنامهٔ درس RTES، جلسه ۳](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)

## هدف تمرین

پروژه به دو ماشین حالت موازی با مسئولیت‌های مستقل تقسیم می‌شود. «موازی» در این تمرین به معنی وجود دو مؤلفه حالت مستقل در مدل ترکیبی است؛ نه الزاماً اجرای دو thread روی دو هسته پردازنده.

1. **Monitoring FSM:** طبقه‌بندی نمونه‌ها و مدیریت حالت‌های MONITORING، WARNING و ALARM.
2. **Safety-supervision FSM:** دریافت وضعیت منتشرشده از Monitoring و مدیریت حالت‌های NORMAL، CAUTION و EMERGENCY_LATCHED.

## تعریف رسمی مدل ترکیبی

اگر ماشین اول را M=(S_M,E_M,T_M) و ماشین دوم را S=(S_S,E_S,T_S) بنامیم، فضای حالت ترکیبی برابر حاصل‌ضرب دکارتی دو فضای حالت است:

\[
S_{combined}=S_M\times S_S
\]

در این پروژه هر دو حالت در fire_system_t نگهداری می‌شوند. گذار Monitoring ابتدا با رویداد ورودی محاسبه می‌شود؛ سپس Safety FSM وضعیت منتشرشده را دریافت و گذار مستقل خود را اعمال می‌کند.

| Monitoring FSM | Safety FSM | معنی |
|---|---|---|
| MONITORING | NORMAL | پایش عادی |
| WARNING | CAUTION | هشدار ثبت شده |
| ALARM | EMERGENCY_LATCHED | وضعیت اضطراری قفل‌شده |

## رابط و رویدادهای بین دو ماشین

خروجی Monitoring FSM یک وضعیت منتشرشده است:
- FIRE_MONITORING → رویداد وضعیت عادی برای Safety FSM.
- FIRE_WARNING → رویداد هشدار برای Safety FSM.
- FIRE_ALARM → رویداد اضطراری برای Safety FSM.

فرمان FIRE_ACK_RESET از ورودی حسگر جداست. این فرمان تنها زمانی می‌تواند قفل اضطراری را آزاد کند که آخرین ورودی حسگر عادی باشد و Monitoring FSM نیز به FIRE_MONITORING برگشته باشد.

## چهار مفهوم مورد انتظار در سرفصل

### ۱. Synchronous composition
در پیاده‌سازی فعلی، مرز یک فراخوانی fire_system_step یک گام منطقی مشترک است. Monitoring FSM ابتدا به‌روزرسانی می‌شود و Safety FSM در همان گام، وضعیت منتشرشده را مصرف می‌کند. بنابراین پس از پایان تابع، زوج حالت‌ها با هم سازگارند.

### ۲. Asynchronous composition
رویدادهای ورودی الزاماً هم‌زمان تولید نمی‌شوند. نمونه حسگر و فرمان تأیید، دو نوع رویداد مستقل‌اند و هرکدام هنگام دریافت در یک گام جداگانه پردازش می‌شوند. در این نسخه، صف زمان‌بندی یا اجرای هم‌زمان واقعی پیاده‌سازی نشده است؛ مدل، ناهم‌زمانی تولید رویدادها را در سطح رابط منطقی نشان می‌دهد.

### ۳. Hierarchical FSM / Statecharts
کل سیستم یک حالت مرکب دارد که از دو ناحیه هم‌زمان Monitoring و Safety تشکیل شده است. هر ناحیه زیرحالت‌های خودش را دارد. نمودار زیر این ساختار را نمایش می‌دهد.

### ۴. Safety modes
حالت‌های ایمنی عبارت‌اند از NORMAL، CAUTION و EMERGENCY_LATCHED. حالت اضطراری تا زمانی که شرط Reset معتبر برقرار نشود، قفل باقی می‌ماند.

## نمودار ترکیبی

~~~mermaid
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
            NORMAL --> CAUTION: published WARNING
            CAUTION --> NORMAL: published MONITORING
            NORMAL --> EMERGENCY_LATCHED: published ALARM
            CAUTION --> EMERGENCY_LATCHED: published ALARM
            EMERGENCY_LATCHED --> NORMAL: valid reset and normal input
        }
    }
~~~

## پیاده‌سازی و آزمون

- src/fire_system.h: دو نوع حالت مستقل fire_state_t و safety_state_t و context مشترک را تعریف می‌کند.
- src/fire_system.c: گذار Monitoring و گذار Safety را در دو بخش مجزا انجام می‌دهد؛ Safety فقط وضعیت حاصل از Monitoring را مصرف می‌کند.
- tests/test_fire_system.c: زوج حالت‌های عادی، هشدار و اضطراری، ماندگاری قفل و Reset معتبر/نامعتبر را بررسی می‌کند.

این تمرین یک مدل نرم‌افزاری آموزشی است. اجرای موازی زمان‌بندی‌شده یا کنترل تجهیزات فیزیکی ادعا نمی‌شود.
