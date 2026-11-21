#include "CRules.h"  // verified class header (tools/adopt.py)






extern CRules* g_rules;

class GdaTables {
public:
    static int __cdecl GetDeathAnimation(unsigned int row, int unsync, int castColumn);
};

// FUNCTION: 0x005CA740
int __cdecl GdaTables::GetDeathAnimation(unsigned int row, int unsync, int castColumn)
{
    int result = 0;
    if (g_rules == 0) {
        return 0;
    }
    GdaStore* store = g_rules->gdaStore;
    C2DASource* t = store->FindTable(((char)unsync != 0) + 0x66);
    if (t != 0) {
        unsigned int mask = ((unsigned char)castColumn != 0) ? 0xffffffffu : 0u;
        t->GetIntByRowId(row, (mask & 0xd0fe5e09) + 0x2855abec, &result);
    }
    if (result == 0) {
        result = 0xfa;
    }
    return result;
}
