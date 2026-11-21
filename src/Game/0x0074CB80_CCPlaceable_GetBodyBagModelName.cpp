#include "CRules.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
    void operator=(wstring& other);
};
}






extern CRules* g_rules;

#define DAOH_NOUNION
#define DAOH_HAS_std_wstring
#include <CCPlaceable.h>

// FUNCTION: 0x0074CB80
void CCPlaceable::GetBodyBagModelName(void* out, void* creature)
{
    CacheBodyBagAppearanceType(creature);
    C2DASource* table = g_rules->gdaStore->FindTable(2);
    table->GetStringByRowId(bodyBagAppearanceType, 0xce39bfcd, out);
    std::wstring* s = (std::wstring*)out;
    if (((int*)out)[5] == 0) {
        *s = std::wstring("PLC_BonePile_01_0");
    }
}
