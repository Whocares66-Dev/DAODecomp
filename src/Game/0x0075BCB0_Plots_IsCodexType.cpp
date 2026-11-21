// Candidate for 0x0075BCB0 Plots::IsCodexType.

#include "CRules.h"  // verified class header (tools/adopt.py)






extern CRules* g_rules;

class Plots
{
public:
    static bool __stdcall IsCodexType(int entryType);
};

// FUNCTION: 0x0075BCB0
bool __stdcall Plots::IsCodexType(int entryType)
{
    int result = 0;
    C2DASource* table = g_rules->gdaStore->FindTable(0x6c);
    if (table)
    {
        table->GetIntByRowId(entryType, 0xeb84ee4d, &result);
    }
    return result != 0;
}
