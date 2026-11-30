// الواجب 10: دالة التحقق من صحة البريد الالكتروني في نظام Mentcare (بريد المرضى)
// الطالب: محمد عبد الناصر
#include <iostream>
using namespace std;
// الدورة 1 (اخضر): ابسط حل: البريد يجب ان يحتوي على @
bool isValidEmail(const string& email) {
    for (int i = 0; i < (int)email.size(); i++)
        if (email[i] == '@') return true;
    return false;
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
    cout << endl << "Passed: " << passed << "  Failed: " << failed << endl;
    return failed == 0 ? 0 : 1;
}
