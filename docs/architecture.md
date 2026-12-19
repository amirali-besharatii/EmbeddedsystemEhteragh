# معماری نرم‌افزار

## نمای کلان

```mermaid
flowchart TD
    A[ورودی ساختگی دو کاناله] --> B[Sensor Model]
    B --> C{اعتبار نمونه}
    C -->|معتبر| D[طبقه‌بندی NORMAL / WARNING / CRITICAL]
    C -->|ناقص| E[ثبت کیفیت DEGRADED]
    C -->|غیرقابل‌استفاده| F[رد نمونه]
    D --> G[Monitoring FSM]
    E --> G
    G --> H[Safety FSM]
    H --> I[خروجی نمایشی]
    I --> J[Console / Log]
```

## مرزبندی ماژول‌ها

| ماژول | فایل‌ها | مسئولیت |
|---|---|---|
| مدل حسگر | `src/sensor_model.h/.c` | اعتبارسنجی کانال‌ها، کیفیت نمونه و تبدیل شاخص‌ها به رویداد |
| منطق اصلی | `src/fire_system.h/.c` | شمارنده‌ها، انتقال حالت، latch و خروجی منطقی |
| شبیه‌ساز رومیزی | `src/main.c` | اجرای سناریوی ثابت و چاپ نتیجه |
| آزمون | `tests/test_fire_system.c` | آزمون رفتار طبقه‌بندی و FSM |
| نمونه RTOS | `rtos/main.c` | تولید، طبقه‌بندی، گزارش و همگام‌سازی در Taskها |

## مدل داده

### نمونهٔ ورودی
ساختار `fire_sensor_sample_t` شامل این فیلدهاست:
- `temperature_index`: شاخص ساختگی دما در بازهٔ ۰ تا ۱۰۰.
- `smoke_index`: شاخص ساختگی دود در بازهٔ ۰ تا ۱۰۰.
- `temperature_valid` و `smoke_valid`: اعتبار مستقل هر کانال.
- `sequence`: شمارهٔ ترتیبی نمونه.

### کیفیت داده
- `SENSOR_QUALITY_OK`: هر دو کانال معتبرند.
- `SENSOR_QUALITY_DEGRADED`: فقط یک کانال معتبر است.
- `SENSOR_QUALITY_UNAVAILABLE`: هیچ کانال قابل استفاده‌ای وجود ندارد.

### رویدادهای FSM
`FIRE_NORMAL`، `FIRE_WARNING_EVENT`، `FIRE_CRITICAL` و `FIRE_ACK_RESET`.

## ماشین حالت اصلی

```mermaid
stateDiagram-v2
    [*] --> MONITORING
    MONITORING --> MONITORING: NORMAL
    MONITORING --> WARNING: 2 هشدار متوالی
    MONITORING --> ALARM: رویداد بحرانی
    WARNING --> WARNING: هشدار / tick منطقی
    WARNING --> MONITORING: 2 نمونه عادی متوالی
    WARNING --> ALARM: رویداد بحرانی
    ALARM --> ALARM: هر رویداد غیر از تأیید معتبر
    ALARM --> MONITORING: ACK_RESET و آخرین نمونه عادی
```

## ماشین حالت نظارت ایمنی
- `SAFETY_NORMAL`: مدل در پایش عادی است.
- `SAFETY_CAUTION`: مدل در وضعیت هشدار است.
- `SAFETY_EMERGENCY_LATCHED`: وضعیت اضطراری تا تأیید معتبر حفظ می‌شود.

## خروجی منطقی
`fire_system_get_outputs` تنها یک snapshot نمایشی برمی‌گرداند:
- `RESPONSE_IDLE`: وضعیت عادی.
- `RESPONSE_ATTENTION`: وضعیت هشدار.
- `RESPONSE_SUPPRESSION_SIMULATED`: نمایش وضعیت اضطراری در شبیه‌سازی.

این خروجی یک enum و چند پرچم نرم‌افزاری است؛ درایور، رجیستر، GPIO یا API عملگر در پروژه وجود ندارد.

## ترتیب پردازش
1. ساخت نمونهٔ ساختگی.
2. اعتبارسنجی مستقل کانال‌ها.
3. تعیین کیفیت نمونه.
4. طبقه‌بندی به رویداد.
5. اعمال رویداد روی Monitoring FSM.
6. به‌روزرسانی Safety FSM.
7. ساخت snapshot خروجی و نمایش در کنسول.

## اصول طراحی
- هستهٔ FSM از FreeRTOS مستقل است.
- منطق حسگر در یک ماژول جداگانه قرار دارد.
- مقادیر شمارنده‌ها محدود و اشباع‌شونده‌اند.
- فرمان تأیید از دادهٔ حسگر تفکیک شده است.
- خروجی‌های پروژه فقط برای نمایش و آزمون نرم‌افزاری هستند.
