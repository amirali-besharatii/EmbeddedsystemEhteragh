# Intelligent Fire Detection System — RTES

![C11](https://img.shields.io/badge/C-C11-blue) ![Course](https://img.shields.io/badge/course-RTES-orange) ![Scope](https://img.shields.io/badge/scope-educational%20simulation-success)

**دانشجو:** امیرعلی بشارتی  
**درس:** سیستم‌های نهفته و بی‌درنگ  
**موضوع:** سیستم هوشمند کشف و اطفای حریق — مدل‌سازی نرم‌افزاری

## منبع رسمی درس
ترتیب جلسات و تکلیف‌ها بر اساس [برنامه استاد رسول‌زاده — SYLLABUS.md](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md) تنظیم شده است. [مخزن درس استاد](https://github.com/rasoulzadeh/rtes05q3-course)

## محدوده و مرحله فعلی
این مخزن در حال حاضر شامل مستندات تمرین‌های RTES و یک شبیه‌سازی نرم‌افزاری C11 است؛ **نسخه نهایی پروژه مشترک سه درس نیست**. برنامه توسعه مرحله‌ای در [DEVELOPMENT_PLAN.md](DEVELOPMENT_PLAN.md) ثبت شده است.

این مخزن هیچ سخت‌افزار واقعی، حسگر فیزیکی، شیر، پمپ یا سامانه اطفا را کنترل نمی‌کند. مقادیر زمانی، آستانه‌ها و آدرس‌های I/O در تمرین‌ها فرضی‌اند و استاندارد ایمنی یا طراحی قابل استقرار محسوب نمی‌شوند.

## تکلیف‌های ۱۲ جلسه استاد
| جلسه | فایل | محتوای ثبت‌شده / وضعیت |
|---|---|---|
| 01 | [hw-01-fsm.md](hw-01-fsm.md) | سیستم گسسته، پنج‌تایی FSM، نمودار و جدول انتقال |
| 02 | [hw-02-extended-fsm.md](hw-02-extended-fsm.md) | متغیرها، Guard، Action و تایمر منطقی |
| 03 | [hw-03-composition.md](hw-03-composition.md) | دو FSM، ترکیب همزمان/ناهمزمان و Safety Mode |
| 04 | [hw-4-memory_map.md](hw-4-memory_map.md) | نمونه‌برداری و نگاشت مفهومی I/O با offset فرضی |
| 05 | [hw-5-main.c](hw-5-main.c) | اسکلت اولیه C برای FSM |
| 06 | [hw-6-memory_budget.md](hw-6-memory_budget.md) | تخمین آموزشی Flash، داده ایستا، Stack و Heap |
| 07 | [midterm/README.md](midterm/README.md) | راهنمای مرور؛ در سرفصل تکلیف Git مستقلی تعیین نشده |
| 08 | [hw-08-isr.md](hw-08-isr.md) | توضیح Interrupt، IVT، ISR و Latency؛ شبه‌کد مفهومی |
| 09 | [hw-09-rtos.md](hw-09-rtos.md) | تحلیل Task و همزمانی؛ پیاده‌سازی RTOS واقعی هنوز نیازمند انتخاب بستر هدف است |
| 10 | [hw-10-scheduling.md](hw-10-scheduling.md) | محاسبه تمرینی RMS/EDF با زمان‌های فرضی |
| 11 | [hw-11-wcet.md](hw-11-wcet.md) | تحلیل مسیر و دو ایده بهینه‌سازی؛ کد و اندازه‌گیری هدف هنوز باید تکمیل شود |
| 12 | [hw-12-communication.md](hw-12-communication.md) | مقایسه I2C، SPI و CAN؛ تحویل نهایی پروژه در مرحله بعد انجام می‌شود |

**شفافیت وضعیت:** وجود مستند برای یک جلسه به معنی پیاده‌سازی کامل سخت‌افزاری یا انجام تمام آزمون‌های آن نیست. موارد نیازمند RTOS/برد مشخص و اندازه‌گیری واقعی صریحاً به‌عنوان کار باقی‌مانده علامت‌گذاری می‌شوند.

## ساختار کد فعلی
- src/: پیاده‌سازی شبیه‌سازی FSM با C11
- tests/: تست‌های واحد شبیه‌سازی
- Makefile: ساخت و اجرای تست
- .github/workflows/ci.yml: گردش‌کار build/test خودکار
- DEVELOPMENT_PLAN.md: برنامه مرحله‌ای سه درس

## اجرا
    make
    ./build/fire_sim
    make test

نیازمند GCC/Clang و Make است. ورودی‌ها ساختگی‌اند و به سخت‌افزار متصل نیستند.

## نمودار جریان شبیه‌سازی فعلی
    flowchart TD
     A[نمونه ساختگی] --> B[اعتبارسنجی]
     B --> C[تحلیل FSM]
     C --> D{وضعیت}
     D -->|عادی| E[MONITORING]
     D -->|هشدار| F[WARNING]
     D -->|بحرانی| G[ALARM]
     E --> A
     F --> A
     G --> A

**یادداشت مهندسی:** سامانه واقعی ایمنی‌حیاتی نیازمند مهندسی صلاحیت‌دار، تحلیل خطر، قطعات تأییدشده، آزمون مستقل و انطباق با مقررات است. این مخزن ادعای آمادگی برای استفاده واقعی ندارد.
