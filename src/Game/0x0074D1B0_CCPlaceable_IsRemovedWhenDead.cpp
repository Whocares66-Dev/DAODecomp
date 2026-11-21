#include "CRules.h"  // verified class header (tools/adopt.py)
class C2DASource;







extern CRules* g_rules;

#include <CCPlaceable.h>

// FUNCTION: 0x0074D1B0
bool CCPlaceable::IsRemovedWhenDead()
{
    C2DASource* table = g_rules->gdaStore->FindTable(0x5d);
    bool result = false;
    if (table != 0) {
        int out = 0;
        table->GetIntByRowId(appearance, 0x1deaa1ea, &out);
        result = out != 0;
    }
    return result;
}
