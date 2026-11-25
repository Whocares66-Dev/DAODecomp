// Candidate for 0x007AF570 PartyTactics::ListBaseConditions. Check: python tools/daocheck.py <this file>

#include <vector>
#include "GdaStore.h"
#include "PartyTactics.h"
#include "C2DASource.h"  // verified class header (tools/adopt.py)



struct RulesData {
    int unk0;
    GdaStore* gdaStore;
};

extern RulesData* g_rules;


// FUNCTION: 0x007AF570
bool PartyTactics::ListBaseConditions(int target, void* out)
{
    bool result = false;
    C2DASource* a = g_rules->gdaStore->FindTable(0x8b);
    C2DASource* b = g_rules->gdaStore->FindTable(0x8c);
    if (a != 0 && b != 0) {
        unsigned int baseMask;
        baseMask = 0;
        if (b->GetIntByRowId(target, 0x12a02374, (int*)&baseMask) && baseMask != 0) {
            // Slot 0x14 returns the row count; the verified header leaves its return type void.
            int count = reinterpret_cast<int (__thiscall *)(C2DASource*)>((*reinterpret_cast<void***>(a))[5])(a);
            for (int i = 0; i < count; ++i) {
                unsigned int rowId;
                rowId = 0;
                a->GetIntByRowIndex(i, 0x66fbc936, (int*)&rowId);
                int c;
                unsigned int m;
                bool ok1 = a->GetIntByRowId(rowId, 0x2a1af533, &c);
                bool ok2 = a->GetIntByRowId(rowId, 0x77485db5, (int*)&m);
                if ((ok1 & ok2) && c != 0 && (baseMask & m) != 0 &&
                    PartyTactics::ListConditions(rowId, target, 0, 0)) {
                    result = true;
                    if (out == 0) {
                        return true;
                    }
                    ((std::vector<unsigned int>*)out)->push_back(rowId);
                }
            }
        }
    }
    return result;
}
