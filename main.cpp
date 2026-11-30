// الواجب 10: دالة التحقق من صحة البريد الالكتروني في نظام Mentcare (بريد المرضى)
// الطالب: محمد عبد الناصر
#include <iostream>
using namespace std;
// النسخة بعد اعادة التنظيم: نفس السلوك لكن بدوال صغيرة وواضحة
const int MAX_LOCAL_LENGTH = 64;
const int MIN_TLD_LENGTH = 2;
bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}
bool isLetterOrDigit(char c) {
    return isLetter(c) || (c >= '0' && c <= '9');
}
bool isLocalChar(char c) {
    return isLetterOrDigit(c) || c == '.' || c == '_' || c == '-' || c == '+';
}
// يبحث عن @ الوحيدة ويرجع مكانها، او -1 اذا لم توجد او وجد اكثر من واحدة
int findSingleAt(const string& s) {
    int pos = -1;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '@') {
            if (pos != -1) return -1;
            pos = i;
        }
    }
    return pos;
}
// الجزء المحلي: من 1 الى 64 حرف مسموح، بدون نقطة في اوله او اخره، وبدون نقطتين متتاليتين
bool isValidLocal(const string& s, int to) {
    if (to < 1 || to > MAX_LOCAL_LENGTH) return false;
    if (s[0] == '.' || s[to - 1] == '.') return false;
    for (int i = 0; i < to; i++) {
        if (!isLocalChar(s[i])) return false;
        if (s[i] == '.' && s[i + 1] == '.') return false;
    }
    return true;
}
// مقطع واحد من النطاق: حروف وارقام و - ولا يبدأ او ينتهي بـ -
bool isValidLabel(const string& s, int from, int to) {
    if (from >= to) return false;
    if (s[from] == '-' || s[to - 1] == '-') return false;
    for (int i = from; i < to; i++)
        if (!isLetterOrDigit(s[i]) && s[i] != '-') return false;
    return true;
}
// الامتداد الاخير: حروف فقط وطوله 2 على الاقل
bool isValidTld(const string& s, int from, int to) {
    if (to - from < MIN_TLD_LENGTH) return false;
    for (int i = from; i < to; i++)
        if (!isLetter(s[i])) return false;
    return true;
}
// النطاق: مقطعان على الاقل بينهما نقطة
bool isValidDomain(const string& s, int from) {
    int n = (int)s.size(), labelStart = from, labels = 0;
    for (int i = from; i <= n; i++) {
        if (i == n || s[i] == '.') {
            if (!isValidLabel(s, labelStart, i)) return false;
            labels++;
            if (i == n) return labels >= 2 && isValidTld(s, labelStart, n);
            labelStart = i + 1;
        }
    }
    return false;
}
bool isValidEmail(const string& email) {
    int at = findSingleAt(email);
    if (at == -1) return false;
    return isValidLocal(email, at) && isValidDomain(email, at + 1);   // الجزء المحلي ثم النطاق
}
// دالة الاختبار البسيطة (باستخدام iostream فقط)
int passed = 0, failed = 0;
void check(const string& name, const string& input, bool expected) {
    bool actual = isValidEmail(input);
    if (actual == expected) {
        passed++;
        cout << "  [PASS] " << name << endl;
    } else {
        failed++;
        cout << "  [FAIL] " << name << "  input=\"" << input << "\""
             << "  expected=" << (expected ? "true" : "false")
             << "  actual="   << (actual   ? "true" : "false") << endl;
    }
}
int main() {
    // --- اختبارات الدورة 1 ---
    check("T1 valid simple email", "patient@mentcare.org", true);
    check("T2 empty string", "", false);
    check("T3 missing @", "patient.mentcare.org", false);
    // --- اختبارات الدورة 2 ---
    check("T4 two @ symbols", "pat@ient@mentcare.org", false);
    check("T5 empty local part", "@mentcare.org", false);
    check("T6 empty domain", "patient@", false);
    // --- اختبارات الدورة 3 ---
    check("T7 no dot in domain", "patient@mentcare", false);
    check("T8 domain starts with dot", "patient@.mentcare.org", false);
    check("T9 consecutive dots in domain", "patient@mentcare..org", false);
    check("T10 label starts with dash", "patient@-mentcare.org", false);
    check("T11 TLD shorter than 2", "patient@mentcare.o", false);
    check("T12 TLD with digits", "patient@mentcare.o2g", false);
    check("T13 illegal char in domain", "patient@ment_care.org", false);
    check("T14 valid subdomain", "dr.salem@mail.hospital.gov.ly", true);
    // --- اختبارات الدورة 4 ---
    check("T15 space in address", "ali ahmed@mentcare.org", false);
    check("T16 illegal char #", "pat#ient@mentcare.org", false);
    check("T17 local starts with dot", ".patient@mentcare.org", false);
    check("T18 local ends with dot", "patient.@mentcare.org", false);
    check("T19 consecutive dots in local", "pat..ient@mentcare.org", false);
    check("T20 local longer than 64", string(65, 'a') + "@mentcare.org", false);
    check("T21 valid complex email", "nurse_01+duty@health-center.com", true);
    cout << endl << "Passed: " << passed << "  Failed: " << failed << endl;
    return failed == 0 ? 0 : 1;
}
