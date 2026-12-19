# سامانه هوشمند کشف و پاسخ شبیه‌سازی‌شده به حریق
**Intelligent Fire Detection & Response Simulator**

![C](https://img.shields.io/badge/language-C11-blue)
![Build](https://img.shields.io/badge/build-Make-informational)
![Scope](https://img.shields.io/badge/scope-educational%20simulation-success)

**پژوهشگر:** امیرعلی بشارتی  
**حوزه:** سیستم‌های نهفته و بی‌درنگ  
**موضوع:** مدل نرم‌افزاری کشف حریق و نمایش پاسخ شبیه‌سازی‌شده

## معرفی
این پروژه یک شبیه‌ساز آموزشی با زبان C11 است که نمونه‌های ساختگی دما و دود را دریافت می‌کند، کیفیت داده را بررسی می‌کند، رویداد را طبقه‌بندی می‌کند و با استفاده از ماشین حالت، وضعیت پایش، هشدار یا وضعیت اضطراری را تعیین می‌کند. خروجی پاسخ نیز به‌صورت وضعیت منطقی و نمایشی در نرم‌افزار ارائه می‌شود.

نسخهٔ چندوظیفگی مبتنی بر FreeRTOS از همان ماژول‌های حسگر و FSM استفاده می‌کند. معماری، نیازمندی‌ها، آزمون‌ها، تحلیل زمان‌بندی، حافظه و محدودیت‌ها در پوشهٔ `docs/` مستند شده‌اند.

> **محدودهٔ ایمنی:** تمام ورودی‌ها ساختگی و شاخص‌های صفر تا صد قراردادی هستند. خروجی `SUPPRESSION_SIMULATED` فقط برچسب نمایشی نرم‌افزار است. پروژه به حسگر، برد، پمپ، شیر، رله یا هیچ تجهیز فیزیکی متصل نمی‌شود و برای استفاده یا استقرار واقعی طراحی نشده است.

## قابلیت‌های اصلی
- طبقه‌بندی دو کانال ساختگی دما و دود.
- تشخیص کیفیت داده: `OK`، `DEGRADED` و `UNAVAILABLE`.
- ماشین حالت Monitoring و نظارت ایمنی.
- ورود به هشدار با دو نمونهٔ هشدار متوالی.
- ورود به وضعیت ALARM با رویداد بحرانی و نگهداری latch.
- آزادسازی latch فقط با نمونهٔ عادی و فرمان تأیید.
- نمایش وضعیت منطقی پاسخ: `IDLE`، `ATTENTION` و `SUPPRESSION_SIMULATED`.
- تست‌های واحد و گردش‌کار خودکار CI.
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
├── src/
│   ├── fire_system.c
│   ├── fire_system.h
│   ├── sensor_model.c
│   └── sensor_model.h
├── tests/
│   └── test_fire_system.c
├── rtos/
│   ├── main.c
│   ├── FreeRTOSConfig.h
│   └── README.md
├── docs/
│   ├── project-specification.md
│   ├── architecture.md
│   ├── verification.md
│   ├── scheduling-and-memory.md
│   ├── safety-and-scope.md
│   └── communication-interfaces.md
├── .github/workflows/ci.yml
├── Makefile
└── README.md
```

## مستندات پروژه
- [مشخصات و نیازمندی‌ها](docs/project-specification.md)
- [معماری نرم‌افزار و ماشین حالت](docs/architecture.md)
- [راهبرد آزمون و ماتریس راستی‌آزمایی](docs/verification.md)
- [تحلیل RTOS، زمان‌بندی، حافظه و WCET](docs/scheduling-and-memory.md)
- [رابط‌های ارتباطی I2C، SPI و CAN](docs/communication-interfaces.md)
- [محدودهٔ ایمنی و محدودیت‌های استفاده](docs/safety-and-scope.md)
- [راهنمای نمونهٔ FreeRTOS](rtos/README.md)

## نسخهٔ FreeRTOS
پوشهٔ `rtos/` چهار Task نمونه دارد:
- `T_Sample`: تولید ورودی ساختگی دوره‌ای.
- `T_Classify`: اعتبارسنجی، طبقه‌بندی و به‌روزرسانی FSM.
- `T_Log`: ثبت snapshot.
- `T_Report`: گزارش رخدادها.

این بخش برای ساخت به هستهٔ FreeRTOS، allocator و port متناسب با محیط انتخابی نیاز دارد. فایل‌های `src/fire_system.c` و `src/sensor_model.c` نیز باید به پروژهٔ FreeRTOS افزوده شوند. ساخت رومیزی C11 این وابستگی‌ها را ندارد و در CI آزمون می‌شود.

## راستی‌آزمایی خودکار
GitHub Actions مراحل ساخت، تست واحد و اجرای smoke test را انجام می‌دهد. وضعیت موفق CI فقط صحت build و رفتار سناریوهای نرم‌افزاری آزموده‌شده را نشان می‌دهد؛ نه اعتبارسنجی حسگر یا سخت‌افزار واقعی.

## یادداشت‌های فنی تکمیلی
فایل‌های ریشهٔ مخزن شامل تحلیل‌های تکمیلی FSM، نقشهٔ مفهومی I/O، بودجهٔ حافظه، وقفه‌ها، RTOS، زمان‌بندی، WCET و پروتکل‌های ارتباطی هستند.

---
**نسخهٔ فعلی:** شبیه‌سازی نرم‌افزاری C11 و نمونهٔ معماری FreeRTOS  
