#include "CRules.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    wchar_t pad[14];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}






extern CRules* g_rules;

class CAppearance {
public:
    char pad0[0x10];
    unsigned int bodyTintMask;  // +0x10
    std::wstring GetBodyTintMaskFile();
};

// FUNCTION: 0x00748790
std::wstring CAppearance::GetBodyTintMaskFile()
{
    if (bodyTintMask != 0) {
        CRules* rules = g_rules;
        GdaStore* store = rules->gdaStore;
        C2DASource* t = store->FindTable(0x52);
        if (t) {
            std::wstring s;
            t->GetStringByRowId(bodyTintMask, 0xe7b466a0, &s);
            return s;
        }
    }
    return std::wstring(L"");
}
