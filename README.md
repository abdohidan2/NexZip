<div dir="rtl">

# NexZip — الضاغط المحمول الفائق 🗜️

**تطوير وبرمجة: عبد الرقيب حيدان**

[![المدونة](https://img.shields.io/badge/المدونة-abdohidan.blogspot.com-blue)](https://abdohidan.blogspot.com/)
[![YouTube](https://img.shields.io/badge/يوتيوب-ابداع_تكنولوجي-red)](https://www.youtube.com/@TechWavehard)
[![GitHub](https://img.shields.io/badge/GitHub-abdohidan2-black)](https://github.com/abdohidan2)
![Version](https://img.shields.io/badge/الإصدار-1.4.1-green)

ضاغط أرشيفات **محمول** لويندوز بواجهة عربية كاملة، يجمع بين محركي
**Zstandard (سرعة)** و **LZMA (أقصى نسبة)** ويختار الأفضل تلقائياً لكل أرشيف —
بنسبة ضغط أعلى من ZIP و 7z في معظم الحالات، وسرعة استخراج فائقة، وملف أرشيف
خاص `.nxz` أصغر حجماً.

</div>

---

## ✨ الميزات

| | |
|---|---|
| 🏆 **نسب ضغط أعلى** | LZMA-9 بتطابق إعدادات 7-Zip + وضع صلب (Solid) + كشف النسخ المكررة وتخزينها مرة واحدة |
| ⚡ **سرعة** | Zstandard متعدد الخيوط حتى 5-10 ملفات/ثانية ضغطًا، وفك ضغط بمئات الميغابايتات/ثانية |
| 🧠 **اختيار تلقائي ذكي** | يأخذ عينة من بياناتك ويقيس المحركين ثم يختار الأفضل، ويتجاوز الملفات غير القابلة للضغط (تُخزّن خاماً) |
| 👁️ **استعراض ومعاينة بدون فك ضغط** | نافذة متصفح للأرشيف مع بحث فوري: النصوص والكود تُقرأ داخل عارض مدمج، والصور/الفيديو تُفتح مباشرة، واستخراج ما تختاره فقط |
| 🔐 **سلامة موثقة** | بصمة SHA-256 لكل ملف + XXH64 للعناوين والتذييل — أي تلف يُكتشف فوراً |
| 🖱️ **تكامل ويندوز** | مُثبّت INNO Setup عربي RTL (بدون صلاحيات مدير) يربط امتداد `.nxz` بالنقر المزدوج + «ضغط بأرشيف NexZip» و«استخراج هنا» من قائمة الزر الأيمن — بأيقونة موحدة لحرف **N** بخراطة سحاب على البرنامج وملفات الأرشيف وشريط المهام |
| 🇸🇦 **واجهة عربية RTL** | بدعم كامل للأسماء العربية والمسارات العربية في السطر والأوامر والواجهة |
| 📦 **محمول** | النسخة المحمولة تعمل من فلاش USB بدون تثبيت — ملف واحد أقل من 1 ميغابايت |

## 📥 التحميل والتثبيت (ويندوز)

من صفحة [الإصدارات (Releases)](https://github.com/abdohidan2/NexZip/releases) حمّل:

1. **`NexZip-Setup-v1.4.1.exe`** — المُثبّت (موصى به):
   يثبت البرنامج، يربط امتداد `.nxz` بالنقر المزدوج، يضيف «استخراج هنا»
   لقائمة الزر الأيمن، ويسجّل الإزالة في إعدادات ويندوز — بدون صلاحيات مدير.
2. **`NexZip-Portable-v1.4.1-win64.zip`** — نسخة محمولة تعمل بدون تثبيت.
3. **`NexZip-linux64-v1.4.1.tar.gz`** — أداة سطر الأوامر للينكس (x86-64).

### أندرويد (عبر Termux)
تعمل أداة سطر الأوامر داخل تطبيق [Termux](https://f-droid.org/packages/com.termux/):
```bash
pkg install git clang make
git clone https://github.com/abdohidan2/NexZip.git
cd NexZip && bash scripts/build.sh linux
./bin/nexzip-linux l archive.nxz
```

## 🚀 الاستخدام

### الواجهة الرسومية (ويندوز)
شغّل `nexzip.exe` → اختر «ضغط» أو «فك الضغط» → اسحب الملفات.
زر **«استعراض المحتويات ومعاينة الملفات»** يفتح متصفح الأرشيف:
بحث فوري، نقرة مزدوجة على أي ملف لمعاينته (نصوص داخل عارض مدمج،
صور/فيديو بالتطبيق الافتراضي)، واستخراج المحدد أو الكل.

### سطر الأوامر
```bash
nexzip a  backup.nxz  documents/ -m best        # ضغط (أقصى نسبة)
nexzip x  backup.nxz  -o out/                   # فك الضغط بالكامل
nexzip x  backup.nxz  -o out/ "docs" "report.pdf"   # استخراج انتقائي
nexzip v  backup.nxz  "notes.txt" > notes.txt   # قراءة ملف واحد بدون فك الضغط
nexzip l  backup.nxz                            # عرض المحتويات
nexzip t  backup.nxz                            # فحص السلامة (SHA-256)
nexzip b  file1 file2                           # قياس المحركات على بياناتك
```

## 🏗️ البناء من المصدر

التبعيات تُحمّل تلقائياً (`zstd`) أو تكون مدرجة (`LZMA SDK` — ملية للملك العام).

**ويندوز (تجميع متقاطع من لينكس عبر llvm-mingw):**
```bash
# حمّل أداة llvm-mingw إلى tools/ ثم:
bash scripts/build.sh win     # ينتج nexzip.exe + NexZip-Setup.exe
bash scripts/test.sh          # 47 اختبار
```

**لينكس / macOS / Termux:**
```bash
bash scripts/build.sh linux   # يحمل zstd تلقائياً عند أول تشغيل
```

## 📄 صيغة الأرشيف (.nxz) باختصار

`header(128B)` ثم البيانات الصلبة، ثم الملفات المخزنة الخام، ثم فهرس مضغوط
(Manifest)، ثم تذييل XXH64. كل ملف يحمل بصمة SHA-256، والفهرس يدعم الوصول
العشوائي (معاينة/استخراج انتقائي بدون فك ضغط كامل) والنسخ المكررة (dedup).

## 📄 الترخيص والاعتمادات

- كود NexZip: رخصة MIT — راجع [LICENSE](LICENSE)
- Zstandard: BSD — حقوق Meta Platforms
- LZMA SDK: ملك عام (Public Domain) — Igor Pavlov

<div dir="rtl">

---
**إذا أعجبك المشروع:** ⭐ نجمة في جيت هب + اشترك في [قناة ابداع تكنولوجي](https://www.youtube.com/@TechWavehard)
وتابع [المدونة](https://abdohidan.blogspot.com/) لدروس وأدوات جديدة.

</div>
