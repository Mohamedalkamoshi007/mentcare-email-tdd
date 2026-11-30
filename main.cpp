// الواجب 10: دالة التحقق من صحة البريد الالكتروني في نظام Mentcare (بريد المرضى)
// الطالب: محمد عبد الناصر
#include <iostream>
using namespace std;
// الدورة 4 (اخضر): اضفنا قواعد الجزء المحلي
bool isValidEmail(const string& email) {
    int at = -1, n = (int)email.size();
    for (int i = 0; i < n; i++) {
        if (email[i] == '@') {
            if (at != -1) return false;
            at = i;
        }
    }
    if (at <= 0 || at == n - 1) return false;
    // فحص الجزء المحلي: حروف وارقام و . _ - + فقط، بدون نقطة في اوله او اخره او نقطتين متتاليتين
    if (at > 64) return false;
    if (email[0] == '.' || email[at - 1] == '.') return false;
    for (int i = 0; i < at; i++) {
        char c = email[i];
        bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                  c == '.' || c == '_' || c == '-' || c == '+';
        if (!ok) return false;
        if (c == '.' && email[i + 1] == '.') return false;
    }
    // فحص النطاق: مقاطع بينها نقطة، كل مقطع حروف وارقام و - ولا يبدأ او ينتهي بـ -
    int dots = 0, labelStart = at + 1;
    for (int i = at + 1; i <= n; i++) {
        if (i == n || email[i] == '.') {
            if (i == labelStart) return false;
            if (email[labelStart] == '-' || email[i - 1] == '-') return false;
            if (i == n) {
                // الامتداد الاخير: حروف فقط وطوله 2 على الاقل
                if (dots == 0 || i - labelStart < 2) return false;
                for (int j = labelStart; j < i; j++)
                    if (!((email[j] >= 'a' && email[j] <= 'z') || (email[j] >= 'A' && email[j] <= 'Z'))) return false;
            } else {
                dots++;
            }
            labelStart = i + 1;
        } else {
            char c = email[i];
            if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-')) return false;
        }
    }
    return true;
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
