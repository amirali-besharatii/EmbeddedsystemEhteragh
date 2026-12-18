# Intelligent Fire Detection System — RTES

![C11](https://img.shields.io/badge/C-C11-blue) ![Course](https://img.shields.io/badge/course-RTES-orange) ![Scope](https://img.shields.io/badge/scope-educational%20simulation-success)

**دانشجو:** امیرعلی بشارتی  
**درس:** سیستم‌های نهفته و بی‌درنگ  
**موضوع:** سیستم هوشمند کشف و اطفای حریق — مدل‌سازی نرم‌افزاری

## منبع رسمی درس
تمام ترتیب جلسات و تکلیف‌ها بر اساس [برنامه استاد رسول‌زاده — SYLLABUS.md](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md) تنظیم شده است. [مخزن درس استاد](https://github.com/rasoulzadeh/rtes05q3-course)

## محدوده پروژه
این مخزن مدل آموزشی و شبیه‌سازی نرم‌افزاری است. هیچ سخت‌افزار واقعی، حسگر فیزیکی، شیر، پمپ یا سامانه اطفا را کنترل نمی‌کند. مقادیر زمانی و آستانه‌ها فرضی‌اند و استاندارد ایمنی یا طراحی قابل استقرار محسوب نمی‌شوند.

## تکلیف‌های مطابق ۱۲ جلسه استاد
| جلسه | فایل | خروجی |
|---|---|---|
| 01 | [hw-01-fsm.md](hw-01-fsm.md) | سیستم گسسته، پنج‌تایی FSM، نمودار و جدول |
| 02 | [hw-02-extended-fsm.md](hw-02-extended-fsm.md) | دو متغیر، Guard، Action و Timer |
| 03 | [hw-03-composition.md](hw-03-composition.md) | دو FSM، ترکیب همزمان/ناهمزمان و Safety Mode |
| 04 | [hw-4-memory_map.md](hw-4-memory_map.md) | نمونه‌برداری و نگاشت مفهومی I/O |
| 05 | [hw-5-main.c](hw-5-main.c) | اسکلت C استاندارد FSM |
| 06 | [hw-6-memory_budget.md](hw-6-memory_budget.md) | بودجه Flash، Stack، Heap |
| 07 | [midterm/README.md](midterm/README.md) | مرور میان‌ترم؛ استاد تکلیف Git تعیین نکرده |
| 08 | [hw-08-isr.md](hw-08-isr.md) | Interrupt، IVT، ISR و Latency |
| 09 | [hw-09-rtos.md](hw-09-rtos.md) | Task، Mutex، Semaphore و Deadlock |
| 10 | [hw-10-scheduling.md](hw-10-scheduling.md) | RMS، EDF، بهره‌وری و وارونگی اولویت |
| 11 | [hw-11-wcet.md](hw-11-wcet.md) | WCET، Profiling و بهینه‌سازی |
| 12 | [hw-12-communication.md](hw-12-communication.md) | I2C، SPI، CAN و تحویل نهایی |

## ساختار کد
- `src/`: پیاده‌سازی FSM با C11
- `tests/`: تست‌های واحد
- `Makefile`: ساخت و اجرای تست
- `.github/workflows/ci.yml`: بررسی خودکار build/test

## اجرا
```bash
make
./build/fire_sim
make test
```
نیازمند GCC/Clang و Make است. ورودی‌ها ساختگی‌اند و به سخت‌افزار متصل نیستند.

## نمودار کلی
```mermaid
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
```

**یادداشت مهندسی:** محصول واقعی ایمنی‌حیاتی نیازمند مهندسی صلاحیت‌دار، تحلیل خطر، قطعات تأییدشده، آزمون مستقل و انطباق با مقررات است. این مخزن ادعای آمادگی برای استفاده واقعی ندارد.
