#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"







extern CRules* g_rules;

class CAppearance {
public:
    char pad0[0x10];
    unsigned int bodyTintMask;  // +0x10
    ECBase::ECString GetBodyTintMaskFile();
};

// FUNCTION: 0x00748790
ECBase::ECString CAppearance::GetBodyTintMaskFile()
{
    if (bodyTintMask != 0) {
        CRules* rules = g_rules;
        GdaStore* store = rules->gdaStore;
        C2DASource* t = store->FindTable(0x52);
        if (t) {
            ECBase::ECString s;
            t->GetStringByRowId(bodyTintMask, 0xe7b466a0, &s);
            return s;
        }
    }
    return ECBase::ECString(L"");
}
