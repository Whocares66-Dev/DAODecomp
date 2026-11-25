#include "CRules.h"  // verified class header (tools/adopt.py)


extern CRules* g_rules;

#include "GdaTables.h"


// FUNCTION: 0x005CA710
int GdaTables::GetAnimState(int animId)
{
    int local;
    bool ok = g_rules->GetInt(0, animId, 0xe991bd51, &local);
    unsigned char b = (unsigned char)ok;
    if (b == 1) {
        return local;
    }
    return -1;
}
