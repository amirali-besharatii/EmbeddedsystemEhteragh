# سیستم کشف و اطفای حریق هوشمند
**Smart Fire Detection and Suppression System — Educational Software Model**

![C](https://img.shields.io/badge/language-C11-blue)
![Build](https://img.shields.io/badge/build-Make-informational)
![Scope](https://img.shields.io/badge/scope-educational%20simulation-success)

**پژوهشگر:** امیرعلی بشارتی  
**درس:** سیستم‌های نهفته بی‌درنگ (RTES)  
**موضوع پروژه:** سیستم کشف و اطفای حریق هوشمند

## معرفی
این پروژه یک مدل نرم‌افزاری آموزشی با زبان C11 است. ورودی‌های ساختگی دما و دود را دریافت می‌کند، کیفیت داده را می‌سنجد، رویداد را طبقه‌بندی می‌کند و با ماشین‌های حالت، وضعیت پایش، هشدار و وضعیت اضطراری را مدیریت می‌کند. پاسخ سامانه، از جمله وضعیت اطفا و هشدار، فقط به‌صورت خروجی منطقی و نمایشی در نرم‌افزار مدل می‌شود.

نسخهٔ چندوظیفگی مبتنی بر FreeRTOS از ماژول‌های مشترک حسگر و FSM استفاده می‌کند. مستندات پروژه مفاهیم FSM، Extended FSM، ترکیب ماشین‌های حالت، I/O مفهومی، C، حافظه، وقفه، RTOS، زمان‌بندی، تحلیل کمی/WCET و پروتکل‌های ارتباطی را پوشش می‌دهند.

> **محدودهٔ ایمنی:** تمام ورودی‌ها ساختگی و شاخص‌های صفر تا صد قراردادی هستند. خروجی `SUPPRESSION_SIMULATED` صرفاً یک وضعیت نمایشی نرم‌افزار است. پروژه به حسگر، برد، پمپ، شیر، رله یا هیچ تجهیز فیزیکی متصل نمی‌شود و برای نصب یا بهره‌برداری واقعی طراحی نشده است. هیچ‌یک از آستانه‌ها یا آدرس‌های فرضی این مخزن معیار طراحی سامانهٔ واقعی نیستند.

## مرجع درس و منبع استاد
الزامات آموزشی، برنامهٔ جلسات و راهنمای انتخاب/تحویل پروژه بر اساس منابع رسمی درس زیر بررسی شده‌اند:

- [سرفصل و برنامهٔ جلسات درس — SYLLABUS.md](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)
- [راهنمای پروژه‌های عملی درس — PROJECTS.md](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/PROJECTS.md)
- [مخزن مرجع درس RTES](https://github.com/rasoulzadeh/rtes05q3-course)

موضوع «سیستم کشف و اطفای حریق هوشمند» در فهرست پروژه‌های پیشنهادی منبع استاد آمده است. این مخزن، پیاده‌سازی و مستندات مستقل پروژه را ارائه می‌کند و برای هم‌ترازی با سرفصل درس به منابع بالا ارجاع می‌دهد.

**کتاب مرجع معرفی‌شده در سرفصل:** *Introduction to Embedded Systems: A Cyber-Physical Systems Approach*، نوشتهٔ Edward Ashford Lee و Sanjit Arunkumar Seshia.

جزئیات ارجاع و تطبیق سرفصل‌ها در [مستند منابع درس](docs/course-reference.md) آمده است.

## رابط‌های منطقی (پورت‌های شبیه‌سازی)
| نام رابط | جهت | داده/وضعیت | نقش در مدل |
|---|---|---|---|
| TEMP_SENSOR_MODEL | ورودی | شاخص ساختگی دما، ۰ تا ۱۰۰ | ورودی نرم‌افزاری طبقه‌بند |
| SMOKE_SENSOR_MODEL | ورودی | شاخص ساختگی دود، ۰ تا ۱۰۰ | ورودی نرم‌افزاری طبقه‌بند |
| WARNING_INDICATOR | خروجی | روشن/خاموش منطقی | نمایش وضعیت WARNING |
| ALARM_INDICATOR | خروجی | روشن/خاموش منطقی | نمایش وضعیت ALARM |
| RESPONSE_STATUS | خروجی | IDLE / ATTENTION / SUPPRESSION_SIMULATED | نمایش پاسخ نرم‌افزاری |

این‌ها پورت‌های منطقی مدل‌اند، نه پایه‌های فیزیکی یا رابط‌های قابل اتصال به تجهیزات.

## نمودار ماشین حالت اصلی
```mermaid
stateDiagram-v2
    [*] --> MONITORING
    MONITORING --> MONITORING: NORMAL
    MONITORING --> WARNING: دو هشدار متوالی
    MONITORING --> ALARM: رویداد بحرانی
    WARNING --> WARNING: هشدار / tick منطقی
    WARNING --> MONITORING: دو نمونه عادی متوالی
    WARNING --> ALARM: رویداد بحرانی
    ALARM --> ALARM: رویداد غیر از تأیید معتبر
    ALARM --> MONITORING: ACK_RESET و آخرین ورودی عادی
```

## قابلیت‌های اصلی
- دریافت دو کانال ساختگی دما و دود و بررسی اعتبار مستقل آن‌ها.
- تشخیص کیفیت داده: `OK`، `DEGRADED` و `UNAVAILABLE`.
- طبقه‌بندی رویدادهای عادی، هشدار و بحرانی در مدل نرم‌افزاری.
- ماشین حالت پایش و ماشین حالت نظارت ایمنی.
- ورود به هشدار با دو رویداد هشدار متوالی و نگهداری وضعیت اضطراری با latch.
- آزادسازی latch فقط با نمونهٔ عادی و فرمان تأیید.
- نمایش وضعیت منطقی پاسخ: `IDLE`، `ATTENTION` و `SUPPRESSION_SIMULATED`.
- تست‌های واحد، سناریوی نمایشی و گردش‌کار خودکار CI.
- نمونهٔ چندوظیفگی FreeRTOS با Queue، Mutex و Binary Semaphore.

## شروع سریع
نیازمندی: GCC یا Clang با پشتیبانی C11 و ابزار Make.

```bash
make clean
make
make test
make run
```

خروجی اجرایی در `build/fire_sim` ساخته می‌شود. `make run` سناریوهای ثابت عادی، هشدار، بحرانی، بازیابی، ورودی ناقص و قطع داده را نمایش می‌دهد.

## ساختار مخزن
```text
.
├── main.c
├── memory_map.md
├── memory_budget.md
├── hw-01-fsm.md
├── hw-02-extended-fsm.md
├── hw-03-composition.md
├── hw-4-memory_map.md
├── hw-5-main.c
├── hw-6-memory_budget.md
├── hw-08-isr.md
├── hw-09-rtos.md
├── hw-10-scheduling.md
├── hw-11-wcet.md
├── hw-12-communication.md
├── src/
│   ├── fire_system.c
│   ├── fire_system.h
│   ├── sensor_model.c
│   ├── sensor_model.h
│   └── main.c
├── tests/test_fire_system.c
├── rtos/
│   ├── main.c
│   ├── FreeRTOSConfig.h
│   └── README.md
├── docs/
│   ├── course-reference.md
│   ├── project-specification.md
│   ├── architecture.md
│   ├── verification.md
│   ├── scheduling-and-memory.md
│   ├── safety-and-scope.md
│   └── communication-interfaces.md
├── .github/workflows/ci.yml
└── Makefile
```

## مستندات پروژه
- [مشخصات و نیازمندی‌ها](docs/project-specification.md)
- [معماری نرم‌افزار و ماشین‌های حالت](docs/architecture.md)
- [راهبرد آزمون و ماتریس راستی‌آزمایی](docs/verification.md)
- [تحلیل RTOS، زمان‌بندی، حافظه و WCET](docs/scheduling-and-memory.md)
- [رابط‌های مفهومی I2C، SPI و CAN](docs/communication-interfaces.md)
- [محدودهٔ ایمنی و محدودیت‌های استفاده](docs/safety-and-scope.md)
- [منابع رسمی درس و تطبیق با سرفصل](docs/course-reference.md)
- [راهنمای نمونهٔ FreeRTOS](rtos/README.md)

## تطبیق تحویلی‌ها با راهنمای استاد
| مورد خواسته‌شده در راهنمای پروژه | فایل این مخزن |
|---|---|
| README شامل شرح پروژه، پورت‌ها، FSM و تاریخچه | همین فایل |
| نقشهٔ حافظه و ثبات‌های فرضی | [memory_map.md](memory_map.md) و [hw-4-memory_map.md](hw-4-memory_map.md) |
| بودجهٔ Stack / Heap / Flash | [memory_budget.md](memory_budget.md) و [hw-6-memory_budget.md](hw-6-memory_budget.md) |
| کد C منطق FSM | [main.c](main.c)، [src/main.c](src/main.c) و [hw-5-main.c](hw-5-main.c) |
| شبه‌کد وقفه و ISR | [hw-08-isr.md](hw-08-isr.md) |
| Taskها و همگام‌سازی RTOS | [hw-09-rtos.md](hw-09-rtos.md) و [rtos/main.c](rtos/main.c) |
| زمان‌بندی و تحلیل بهره‌وری | [hw-10-scheduling.md](hw-10-scheduling.md) |
| مسیر بدترین حالت و بهینه‌سازی | [hw-11-wcet.md](hw-11-wcet.md) |
| مقایسهٔ پروتکل‌ها و جمع‌بندی | [hw-12-communication.md](hw-12-communication.md) |

مطابق سرفصل استاد، جلسهٔ ۷ آزمون میان‌ترم است و تمرین پروژهٔ Git جداگانه‌ای برای آن تعریف نشده است؛ بنابراین فایل تمرینی مستقلی برای آن ساخته نشده است.

## نسخهٔ FreeRTOS
پوشهٔ `rtos/` چهار Task نمونه دارد:
- `T_Sample`: تولید ورودی ساختگی دوره‌ای.
- `T_Classify`: اعتبارسنجی، طبقه‌بندی و به‌روزرسانی FSM.
- `T_Log`: ثبت snapshot.
- `T_Report`: گزارش رخدادها.

این بخش برای ساخت به هستهٔ FreeRTOS، allocator و port متناسب با محیط انتخابی نیاز دارد. فایل‌های `src/fire_system.c` و `src/sensor_model.c` نیز باید به پروژهٔ FreeRTOS افزوده شوند. ساخت رومیزی C11 این وابستگی‌ها را ندارد و در CI آزمون می‌شود؛ بنابراین موفقیت CI به معنی build مستقل نمونهٔ FreeRTOS نیست.

## راستی‌آزمایی خودکار
GitHub Actions مراحل ساخت، تست واحد و اجرای smoke test را انجام می‌دهد. موفقیت CI فقط رفتار کد در سناریوهای نرم‌افزاری آزموده‌شده را نشان می‌دهد؛ نه اعتبارسنجی حسگر، عملکرد اطفا، WCET سخت‌افزاری یا انطباق با استانداردهای ایمنی.

## تاریخچهٔ تغییرات
- ساختار پروژه و مستندات در راستای سرفصل و چک‌لیست تحویل درس یکپارچه شده‌اند.
- عنوان پروژه و ارجاع به منابع رسمی درس در README و مشخصات پروژه ثبت شده‌اند.

---
**دامنهٔ نسخه:** شبیه‌سازی نرم‌افزاری C11 و نمونهٔ معماری FreeRTOS.
