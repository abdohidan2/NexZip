# 🚀 دليل رفع NexZip إلى GitHub — خطوة بخطوة (للمرة الأولى)

> هذا الدليل مكتوب خصيصاً لك: حسابك `abdohidan2` جاهز، والحزمة المصدرية
> `NexZip-Source-v1.2.0.zip` مُرتّبة ومجهزة. اتبع الأقسام بالترتيب.

---

## 1️⃣ إنشاء المستودع (Repository)

1. افتح https://github.com/new
2. املأ الحقول هكذا:
   - **Repository name:** `NexZip`
   - **Description:** `ضاغط أرشيفات محمول بواجهة عربية — نسب ضغط أعلى من ZIP و 7z (zstd + LZMA) | Portable Arabic archiver`
   - **Visibility:** اختر `Public` (عام — حتى تظهر للجميع وتزيد اشتراكاتك)
   - ⚠️ **لا تختر** أي من: *Add a README file* / *Add .gitignore* / *Choose a license* — كلها موجودة في حزمتك جاهزة (اختيارها الآن سيسبب تعارضاً)
3. اضغط **Create repository** — سيفتح صفحة فيها رابط المستودع، انسخه:
   `https://github.com/abdohidan2/NexZip.git`

---

## 2️⃣ رفع الكود — اختر إحدى طريقتين

### الطريقة أ — الرفع بالسحب من المتصفح (الأسرع، 3 دقائق)

1. فك ضغط `NexZip-Source-v1.2.0.zip` — سيخرج مجلد `NexZip`
2. في صفحة المستودع الفارغة اضغط الرابط: **«uploading an existing folder»**
   (أو: زر **Add file ← Upload files**)
3. افتح مجلد `NexZip`، **حدد كل محتوياته** (README.md و src و scripts… — لا تسحب مجلد NexZip نفسه بل ما بداخله) واسحبها إلى مربع الرفع
4. انتظر اكتمال الرفع ثم في خانة *Commit changes* اكتب: `NexZip v1.2.0 — أول إصدار` واضغط **Commit changes**
5. ✅ انتهى! تحقق أن README يظهر منسّقاً في صفحة المستودع

### الطريقة ب — عبر Git من جهازك (الاحترافية — تُسهّل التحديث لاحقاً)

**أ. ثبّت Git:** حمّله من https://git-scm.com/download/win وثبته بالإعدادات الافتراضية (Next… Next… Install).

**ب. اضغط زر يمين داخل مجلد `NexZip` المفكوك واختر «Open Git Bash here»** ثم نفّذ الأوامر واحدة واحدة:

```bash
git config --global user.name  "abdohidan2"
git config --global user.email "your-email@example.com"

git init
git add .
git commit -m "NexZip v1.2.0 — أول إصدار"
git branch -M main
git remote add origin https://github.com/abdohidan2/NexZip.git
git push -u origin main
```

**ج. عند طلب كلمة المرور:** لا GitHub لا يقبل كلمة مرور الحساب. أنشئ **Token** هكذا:
1. افتح: https://github.com/settings/tokens?type=beta (Fine-grained tokens)
2. **Generate new token** → Name: `nexzip-upload` → Repository access: **Only select repositories → NexZip** → Permissions: **Contents: Read and write** → Generate
3. انسخ الرمز فوراً (لن يظهر مرة أخرى!) والصقه في Git Bash عند طلب *Password*

> 💡 بعد `git push` الأول لن تحتاج تكرار التسجيل في نفس الجهاز.

---

## 3️⃣ تحسين مظهر المستودع (مهم للشهرة!)

افتح صفحة المستودع → زر **⚙️ About** (على اليمين أعلى قائمة الملفات):

- **Description:** انسخ الوصف أعلاه
- **Website:** `https://abdohidan.blogspot.com/`
- **Topics:** أضف: `archiver` `compression` `zstd` `lzma` `windows` `arabic` `file-compression` `portable`

ثم حمّل صور البرنامج لاحقاً (اختياري لكنه يرفع الإحساس بالاحتراف):
1. في مجلد المستودع أنشئ مجلد `docs/screenshots`
2. خذ لقطات (Win+Shift+S) للنافذة الرئيسية ولنافذة الاستعراض وارفعها
3. عدّل README.md وأضف تحت «الميزات»:
   `![الواجهة](docs/screenshots/main.png)` وهكذا

---

## 4️⃣ إنشاء الإصدار (Release) ورفع ملفات التثبيت ⭐

الملفات التنفيذية **لا تُرفع داخل الكود** بل في قسم Releases:

1. في صفحة المستودع: قائمة يمين ← **Releases** ← **Create a new release**
   (أو الرابط المباشر: https://github.com/abdohidan2/NexZip/releases/new)
2. **Choose a tag:** اكتب `v1.2.0` ثم اختر **Create new tag: v1.2.0 on publish**
3. **Release title:** `NexZip v1.2.0 — المُثبّت والنسخة المحمولة`
4. **Describe this release:** انسخ محتوى قسم v1.2.0 من ملف `CHANGELOG.md`
5. **Attach binaries** (اسحب الملفات الثلاثة):
   - `NexZip-Setup-v1.4.1.exe`
   - `NexZip-Portable-v1.2.0-win64.zip`
   - `NexZip-linux64-v1.2.0.tar.gz`
6. ✅ اترك **Set as the latest release** مفعّلاً واضغط **Publish release**

رابط الإصدار سيصبح: `https://github.com/abdohidan2/NexZip/releases/latest`
— ضعه في وصف فيديوهات يوتيوب ومقالات مدونتك، فكل من يفتحه يجد آخر نسخة دائماً.

---

## 5️⃣ لاحقاً: عند إصدار نسخة جديدة

1. عدّل الكود، وحدّث الرقم في الملفات: `src/res/nexzip.rc` و `src/res/nexzip_setup.rc`
   وسطر النسخة في الواجهة (`src/nxz_gui.c`) و`scripts/package.sh`
2. أضف سطراً جديداً في `CHANGELOG.md`
3. بناء + اختبار ثم:
```bash
git add .
git commit -m "v1.4.1 — وصف التعديل"
git push
```
4. أنشئ Release جديد بالوسم `v1.4.1` وأرفق الملفات المبنية

---

## 6️⃣ روابط تستحق وضعها في كل مكان

| الرابط | أين تستخدمه |
|---|---|
| `github.com/abdohidan2/NexZip` | وصف الفيديوهات + تثبيتات البرنامج |
| `github.com/abdohidan2/NexZip/releases/latest` | مقالات المدونة (يفتح آخر إصدار) |
| `youtube.com/@TechWavehard` | داخل البرنامج موجودة أصلاً في شريط المطور |

---

## ❓ مشاكل شائعة

- **«failed to push some refs»** → حدث معكوس مع ملف README أُنشئ عند إنشاء المستودع. نفّذ: `git pull origin main --allow-unrelated-histories` ثم `git push`
- **الرفع بطيء/يفشل** → جرّب الطريقة أ (المتصفح)
- **أريد حذف ملف رفعته بالخطأ** → من المتصفح: افتح الملف → زر 🗑️ → Commit changes (وGit: `git rm ملف && git commit && git push`)
- **المستودع ظهر فاضياً من README** → تأكد أنك رفعت محتويات مجلد `NexZip` وليس المجلد نفسه
