#include "CRules.h"  // verified class header (tools/adopt.py)






extern CRules* g_rules;

class GdaTables {
public:
    static unsigned char GetAnimDisableLookAt(unsigned int animId);
};

// FUNCTION: 0x005CA660
unsigned char GdaTables::GetAnimDisableLookAt(unsigned int animId)
{
    unsigned char flag = 0;
    if (animId > 0 && g_rules != 0) {
        C2DASource* t = g_rules->gdaStore->FindTable(0);
        if (t != 0) {
            t->GetBoolByRowId(animId, 0x7ef3cc0, &flag);
        }
    }
    return flag;
}
