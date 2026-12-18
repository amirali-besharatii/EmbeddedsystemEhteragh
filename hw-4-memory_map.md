# HW-04 — Sensors, Actuators and Abstract I/O

منبع: [سرفصل استاد، جلسه ۴](https://github.com/rasoulzadeh/rtes05q3-course/blob/main/SYLLABUS.md)

فرض تمرین: یک نمونه ساختگی در هر ۱۰۰ms. این زمان، زمان پاسخ ایمنی معتبر نیست.

آدرس‌های زیر offsetهای فرضی برای توضیح Memory-Mapped I/O هستند؛ آدرس واقعی MCU نیستند و نباید برای دسترسی سخت‌افزاری استفاده شوند.

| Offset | نام | نوع | دسترسی | مفهوم |
|---|---|---|---|---|
| 0x00 | SIM_STATUS | Status | Read | وضعیت شبیه‌سازی |
| 0x04 | SIM_TEMP | Data | Read | دمای ساختگی |
| 0x08 | SIM_SMOKE | Data | Read | شاخص دود ساختگی |
| 0x0C | SIM_FLAGS | Status | Read | اعتبار و پرچم‌ها |
| 0x10 | SIM_CONFIG | Control | Simulation | انتخاب سناریوی تست |

Control برای انتخاب سناریو، Status برای گزارش وضعیت و Data برای مقدار نمونه است. خط لوله: تولید نمونه، شناسه‌گذاری، اعتبارسنجی، طبقه‌بندی، ثبت زمان و انتقال حالت. کالیبراسیون و رابط فیزیکی حسگرها خارج از پروژه‌اند.
