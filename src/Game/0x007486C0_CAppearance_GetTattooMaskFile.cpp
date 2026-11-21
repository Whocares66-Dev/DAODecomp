#include "CRules.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    wchar_t buf[8];
    int pad[3];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
};
}






extern CRules* g_rules;

class CAppearance {
public:
    char pad0[0x18];
    unsigned char tattoo;  // +0x18

    std::wstring GetTattooMaskFile();
};

// FUNCTION: 0x007486C0
std::wstring CAppearance::GetTattooMaskFile()
{
    if (tattoo) {
        CRules* rules = g_rules;
        GdaStore* store = rules->gdaStore;
        C2DASource* table = store->FindTable(0x51);
        if (table) {
            std::wstring s;
            table->GetStringByRowId(tattoo, 0xe7b466a0, &s);
            return s;
        }
    }
    return std::wstring(L"");
}
