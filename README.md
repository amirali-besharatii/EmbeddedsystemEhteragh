# سیستم کشف و اطفای حریق هوشمند

**Smart Fire Detection and Suppression System**

![C](https://img.shields.io/badge/language-C11-blue)
![Build](https://img.shields.io/badge/build-Make-informational)
![Scope](https://img.shields.io/badge/scope-software%20simulation-success)

## نسخهٔ منتشرشده

نسخهٔ پایدار پروژه با برچسب `v1.0` منتشر شده است: [مشاهدهٔ یادداشت‌های انتشار و دریافت کد منبع](https://github.com/amirali-besharatii/EmbeddedsystemEhteragh/releases/tag/v1.0).

## معرفی

این پروژه یک مدل نرم‌افزاری با زبان C برای پایش نمونه‌های ساختگی دما و دود است. برنامه پس از بررسی اعتبار داده‌ها، وضعیت را در سه سطح عادی، هشدار و بحرانی طبقه‌بندی می‌کند و ماشین‌های حالت، وضعیت سامانه و خروجی‌های نمایشی را به‌روزرسانی می‌کنند.

بخش اصلی با C11 نوشته شده و نسخهٔ چندوظیفگی آن در پوشهٔ `rtos/` از FreeRTOS استفاده می‌کند. ساختار پروژه شامل مدل حسگر، منطق FSM، تست‌های واحد، سناریوهای نمونه و مستندات طراحی است.

> **محدودهٔ پروژه:** همهٔ ورودی‌ها ساختگی و شاخص‌های صفر تا صد قراردادی‌اند. وضعیت `SUPPRESSION_SIMULATED` فقط یک خروجی نمایشی نرم‌افزار است. این پروژه به حسگر، برد یا عملگر فیزیکی متصل نیست و برای نصب یا کنترل سامانهٔ واقعی طراحی نشده است. آستانه‌ها و آدرس‌های حافظهٔ فرضی آن نیز معیار طراحی تجهیزات واقعی نیستند.

## منابع و مطالعهٔ بیشتر

- [برنامهٔ درس سیستم‌های نهفته بی‌درنگ (RTES)](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)
- [موضوع‌ها و توضیحات پروژه‌های عملی](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/PROJECTS.md)
- [مخزن درس RTES](https://github.com/rasoulzadeh/rtes05q3-course)
- Lee, Edward A. and Seshia, Sanjit A., *Introduction to Embedded Systems: A Cyber-Physical Systems Approach*.

فهرست منابع در [docs/references.md](docs/references.md) قرار دارد.

## ورودی‌ها و خروجی‌ها

| نام رابط | جهت | داده / وضعیت | کاربرد |
|---|---|---|---|
| `TEMP_SENSOR_MODEL` | ورودی | شاخص ساختگی دما، ۰ تا ۱۰۰ | ورودی مدل طبقه‌بندی |
| `SMOKE_SENSOR_MODEL` | ورودی | شاخص ساختگی دود، ۰ تا ۱۰۰ | ورودی مدل طبقه‌بندی |
| `WARNING_INDICATOR` | خروجی | روشن / خاموش منطقی | نمایش وضعیت هشدار |
| `ALARM_INDICATOR` | خروجی | روشن / خاموش منطقی | نمایش وضعیت بحرانی |
| `RESPONSE_STATUS` | خروجی | `IDLE` / `ATTENTION` / `SUPPRESSION_SIMULATED` | نمایش پاسخ نرم‌افزاری |

این رابط‌ها فقط در مدل نرم‌افزاری وجود دارند و پایه یا درگاه فیزیکی نیستند.

## نمودار ماشین حالت

```mermaid
stateDiagram-v2
    [*] --> MONITORING
    MONITORING --> MONITORING: NORMAL
    MONITORING --> WARNING: دو هشدار متوالی
    MONITORING --> ALARM: رویداد بحرانی
    WARNING --> WARNING: هشدار / افزایش tick منطقی
    WARNING --> MONITORING: دو نمونه عادی متوالی
    WARNING --> ALARM: رویداد بحرانی
    ALARM --> ALARM: رویداد غیر از تأیید معتبر
    ALARM --> MONITORING: ACK_RESET و آخرین ورودی عادی
```

## قابلیت‌ها

- دریافت دو کانال ورودی ساختگی و بررسی اعتبار مستقل آن‌ها.
- تعیین کیفیت داده در سه وضعیت `OK`، `DEGRADED` و `UNAVAILABLE`.
- طبقه‌بندی رویدادهای عادی، هشدار و بحرانی.
- دو ماشین حالت مستقل برای پایش و نظارت ایمنی.
- شمارنده‌های اشباع‌شونده، تایمر منطقی و قفل وضعیت بحرانی.
- تست‌های واحد و سناریوی نمایشی قابل تکرار.
- نمونهٔ چندوظیفگی FreeRTOS با Queue، Mutex و Binary Semaphore.

## شبیه‌ساز تعاملی مرورگر

برای مشاهدهٔ محیط تعاملی سیستم کشف و اطفای حریق هوشمند در موبایل، تبلت یا رایانه:

- [اجرای شبیه‌ساز در GitHub Pages](https://amirali-besharatii.github.io/EmbeddedsystemEhteragh/fire-safety-lab/)
- [مشاهدهٔ فایل راه‌انداز شبیه‌ساز در مخزن](docs/fire-safety-lab/index.html)

این محیط، مقادیر نمونهٔ دما، دود و گاز را دریافت می‌کند و واکنش نمایشی سامانه را نشان می‌دهد. **این فقط شبیه‌سازی نرم‌افزاری است**؛ به برد ESP32 یا حسگر و پمپ فیزیکی متصل نیست و برای حفاظت یا اطفای حریق واقعی قابل استفاده نیست. برای بارگیری مفسر Python در مرورگر، اتصال اینترنت لازم است. برای انتشار نخستین‌بار، در مخزن از مسیر Settings → Pages، گزینهٔ Build and deployment → Source را روی GitHub Actions قرار دهید؛ سپس اجرای workflow با نام Deploy static site to GitHub Pages را دوباره اجرا کنید.

## شروع سریع

نیازمندی‌ها: GCC یا Clang با پشتیبانی C11 و ابزار Make.

```bash
make clean
make
make test
make run
```

فایل اجرایی در `build/fire_sim` ساخته می‌شود. اجرای `make run` سناریوهای عادی، هشدار، بحرانی، بازیابی، ورودی ناقص و قطع داده را نمایش می‌دهد.

## ساختار فایل‌ها

```text
.
├── README.md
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
│   ├── references.md
│   ├── project-specification.md
│   ├── architecture.md
│   ├── verification.md
│   ├── scheduling-and-memory.md
│   ├── safety-and-scope.md
│   └── communication-interfaces.md
└── Makefile
```

## فایل‌های هر بخش

| بخش | فایل |
|---|---|
| مدل گسسته و FSM پایه | [hw-01-fsm.md](hw-01-fsm.md) |
| Extended FSM و تایمر منطقی | [hw-02-extended-fsm.md](hw-02-extended-fsm.md) |
| ترکیب دو ماشین حالت | [hw-03-composition.md](hw-03-composition.md) |
| نقشهٔ حافظه و I/O | [hw-4-memory_map.md](hw-4-memory_map.md) |
| پیاده‌سازی C و FSM | [hw-5-main.c](hw-5-main.c) |
| بودجهٔ حافظه | [hw-6-memory_budget.md](hw-6-memory_budget.md) |
| وقفه و ISR | [hw-08-isr.md](hw-08-isr.md) |
| چندوظیفگی RTOS | [hw-09-rtos.md](hw-09-rtos.md) |
| زمان‌بندی RMS و EDF | [hw-10-scheduling.md](hw-10-scheduling.md) |
| WCET و بهینه‌سازی | [hw-11-wcet.md](hw-11-wcet.md) |
| I2C، SPI و CAN | [hw-12-communication.md](hw-12-communication.md) |

فایل ریشهٔ `main.c` سه حالت پیش‌پردازشی دارد: اجرای شبیه‌سازی C11 به‌صورت پیش‌فرض، نمونهٔ ISR با `FIRE_ISR_EXAMPLE` و ورود به برنامهٔ FreeRTOS با `FIRE_RTOS_BUILD`. حالت ISR برای ساخت نهایی به توابع وقفهٔ پلتفرم انتخابی نیاز دارد؛ حالت FreeRTOS نیز باید همراه هسته و فایل‌های پیکربندی همان port ساخته شود.

## مستندات

- [مشخصات پروژه و نیازمندی‌ها](docs/project-specification.md)
- [معماری و ماشین‌های حالت](docs/architecture.md)
- [آزمون‌ها و نتایج راستی‌آزمایی](docs/verification.md)
- [زمان‌بندی، حافظه و تحلیل WCET](docs/scheduling-and-memory.md)
- [رابط‌های I2C، SPI و CAN](docs/communication-interfaces.md)
- [محدوده و محدودیت‌های پروژه](docs/safety-and-scope.md)
- [منابع و مراجع](docs/references.md)
- [ساختار برنامهٔ FreeRTOS](rtos/README.md)

## اجرای FreeRTOS

در پوشهٔ `rtos/` چهار Task تعریف شده است:

| Task | وظیفه | زمان‌بندی |
|---|---|---|
| `T_Sample` | تولید نمونهٔ ساختگی و ارسال آن به صف | هر ۱۰۰ ms |
| `T_Classify` | اعتبارسنجی، طبقه‌بندی و به‌روزرسانی FSM | با دریافت نمونه |
| `T_Log` | ثبت وضعیت و snapshot | هر ۵۰۰ ms |
| `T_Report` | گزارش رخدادها | بررسی هر ۱۰۰۰ ms |

برای ساخت این نسخه باید هستهٔ FreeRTOS، allocator و port مناسب به پروژه اضافه شوند. فایل‌های `src/fire_system.c` و `src/sensor_model.c` نیز باید در ساخت لحاظ شوند. ساخت رومیزی C11 مستقل است و در CI اجرا می‌شود؛ موفقیت آن به معنی build مستقل نسخهٔ FreeRTOS نیست.

## ساختار حافظه و رابط‌های مفهومی

- [نقشهٔ حافظه و ثبات‌های فرضی](memory_map.md)
- [بودجهٔ حافظهٔ Stack، Heap و Flash](memory_budget.md)
- [نقشهٔ تفصیلی I/O](hw-4-memory_map.md)

تمام آدرس‌ها و ثبات‌های این اسناد فرضی‌اند و به هیچ برد مشخصی تعلق ندارند.

## تاریخچهٔ تغییرات

- **نسخهٔ اولیه:** پیاده‌سازی FSM پایه و مدل ورودی‌های ساختگی.
- **توسعهٔ مدل:** اضافه‌شدن Extended FSM، ماشین حالت نظارت ایمنی و مدیریت کیفیت داده.
- **توسعهٔ نرم‌افزار:** اضافه‌شدن برنامهٔ C11، تست‌های واحد و سناریوهای نمایشی.
- **توسعهٔ RTOS:** اضافه‌شدن Taskها، صف و سازوکارهای همگام‌سازی.
- **مستندسازی نهایی:** تکمیل تحلیل حافظه، زمان‌بندی، وقفه، WCET و رابط‌های ارتباطی.
- **نسخهٔ ۱.۰:** انتشار نسخهٔ اولیهٔ مستند و آزمون‌شدهٔ شبیه‌سازی نرم‌افزاری.

---
**زبان پیاده‌سازی:** C11  
**محیط اصلی اجرا:** شبیه‌سازی نرم‌افزاری  
