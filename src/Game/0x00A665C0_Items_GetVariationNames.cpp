// Candidate for 0x00A665C0 Items::GetVariationNames. Check: python tools/daocheck.py <this file>

#include "CRules.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    wchar_t buf[8];
    int unk0;
    int size;
    int res;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    wstring& append(unsigned int count, wchar_t ch);
    wstring& append(const wstring& other);
};
}







extern CRules* g_rules;

namespace Items {
// FUNCTION: 0x00A665C0
bool __cdecl GetVariationNames(unsigned short baseItem, unsigned char variation, std::wstring* modelName, std::wstring* iconName) {
    bool result = false;
    if (variation > 0 && baseItem != 0) {
        int tableId;
        bool ok = g_rules->GetInt(6, baseItem, 0x43b54707, &tableId);
        result = ok;
        if (result) {
            result = false;
            GdaStore* store = g_rules->gdaStore;
            C2DASource* src = store->FindTable(tableId);
            if (src != 0) {
                std::wstring text;
                if (src->GetStringByRowId(variation, 0x5d092182, &text)) {
                    *modelName = text;
                }
                if (src->GetStringByRowId(variation, 0xab6204fb, &text)) {
                    modelName->append(1, L'_');
                    modelName->append(text);
                }
                if (src->GetStringByRowId(variation, 0x1cc6f842, &text)) {
                    modelName->append(text);
                }
                if (src->GetStringByRowId(variation, 0xbada7b0e, &text)) {
                    *iconName = text;
                }
                result = true;
            }
        }
    }
    if (iconName->size == 0) {
        g_rules->GetString(6, baseItem, 0xa980657e, iconName);
    }
    return result;
}
}
