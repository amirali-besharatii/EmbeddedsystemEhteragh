# Intelligent Fire Detection System — RTES

![C11](https://img.shields.io/badge/C-C11-blue) ![Course](https://img.shields.io/badge/course-RTES-orange) ![Scope](https://img.shields.io/badge/scope-educational%20simulation-success)

**دانشجو:** امیرعلی بشارتی  
**درس:** سیستم‌های نهفته و بی‌درنگ  
**موضوع:** سیستم هوشمند کشف و اطفای حریق — مدل‌سازی نرم‌افزاری

## منبع رسمی درس
ترتیب جلسات و تمرین‌ها بر اساس [برنامه استاد رسول‌زاده — SYLLABUS.md](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md) تنظیم شده است. [مخزن درس استاد](https://github.com/rasoulzadeh/rtes05q3-course)

## محدوده پروژه
این مخزن شامل تمرین‌های درس سیستم‌های نهفته و بی‌درنگ، شبیه‌سازی نرم‌افزاری FSM با C11 و نمونه چندوظیفگی مبتنی بر FreeRTOS است. ورودی‌های نمونه ساختگی‌اند و نرم‌افزار سخت‌افزار واقعی، حسگر فیزیکی، شیر، پمپ یا سامانه اطفا را کنترل نمی‌کند. مقادیر زمانی، آستانه‌ها و آدرس‌های I/O در تمرین‌ها فرضی‌اند و استاندارد ایمنی یا طراحی قابل استقرار محسوب نمی‌شوند.

## تمرین‌های مستندشده درس
| جلسه | فایل | موضوع |
|---|---|---|
| 01 | [hw-01-fsm.md](hw-01-fsm.md) | سیستم گسسته، پنج‌تایی FSM، نمودار و جدول انتقال |
| 02 | [hw-02-extended-fsm.md](hw-02-extended-fsm.md) | متغیرهای حالت، Guard، Action و تایمر |
| 03 | [hw-03-composition.md](hw-03-composition.md) | ترکیب همزمان و ناهمزمان دو FSM و حالت ایمنی |
| 04 | [hw-4-memory_map.md](hw-4-memory_map.md) | نمونه‌برداری و نگاشت مفهومی I/O با offset فرضی |
| 05 | [hw-5-main.c](hw-5-main.c) | ساختار اولیه کد FSM به زبان C |
| 06 | [hw-6-memory_budget.md](hw-6-memory_budget.md) | هرم حافظه و تخمین Flash، داده ایستا، Stack و Heap |
| 08 | [hw-08-isr.md](hw-08-isr.md) | Polling، Interrupt، IVT، ISR و Interrupt Latency |
| 09 | [hw-09-rtos.md](hw-09-rtos.md) | چهار Task در FreeRTOS، Queue، Mutex و Semaphore |
| 10 | [hw-10-scheduling.md](hw-10-scheduling.md) | RMS، EDF، بهره‌وری پردازنده، تحلیل زمان پاسخ و Priority Inversion |
| 11 | [hw-11-wcet.md](hw-11-wcet.md) | WCET، بدترین مسیر اجرا، Profiling و بهینه‌سازی C |
| 12 | [hw-12-communication.md](hw-12-communication.md) | مقایسه I2C، SPI و CAN، داوری گذرگاه و بسته‌های داده |

## ساختار کد
- `src/`: پیاده‌سازی شبیه‌سازی FSM با C11
- `tests/`: تست‌های واحد شبیه‌سازی FSM
- `rtos/`: نمونه C مبتنی بر API هسته FreeRTOS، پیکربندی پایه و راهنمای اتصال به port
- `Makefile`: ساخت و اجرای تست شبیه‌سازی C11
- `.github/workflows/ci.yml`: گردش‌کار build/test شبیه‌سازی C11

## اجرای شبیه‌سازی C11
نیازمند GCC/Clang و Make است:

```bash
make
./build/fire_sim
make test
```

برای نمونه FreeRTOS، راهنمای [rtos/README.md](rtos/README.md) را ببینید. این نمونه به هسته FreeRTOS، پیاده‌سازی heap و port متناسب با محیط اجرا نیاز دارد و مستقل از ساخت C11 بالاست.

## نمودار جریان شبیه‌سازی
~~~mermaid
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
~~~

**یادداشت مهندسی:** سامانه واقعی ایمنی‌حیاتی نیازمند مهندسی صلاحیت‌دار، تحلیل خطر، قطعات تأییدشده، آزمون مستقل و انطباق با مقررات است. این مخزن ادعای آمادگی برای استفاده واقعی ندارد.
