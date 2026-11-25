#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"







extern CRules* g_rules;

#include "CAppearance.h"


// FUNCTION: 0x007486C0
ECBase::ECString CAppearance::GetTattooMaskFile()
{
    if (tattoo) {
        CRules* rules = g_rules;
        GdaStore* store = rules->gdaStore;
        C2DASource* table = store->FindTable(0x51);
        if (table) {
            ECBase::ECString s;
            table->GetStringByRowId(tattoo, 0xe7b466a0, &s);
            return s;
        }
    }
    return ECBase::ECString(L"");
}
