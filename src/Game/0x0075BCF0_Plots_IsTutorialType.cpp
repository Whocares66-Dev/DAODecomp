// Candidate for 0x0075BCF0 Plots::IsTutorialType. Check: python tools/daocheck.py <this file>

#include "CRules.h"  // verified class header (tools/adopt.py)






extern CRules* g_rules;

class Plots
{
public:
    static bool __stdcall IsTutorialType(int entryType);
};

// FUNCTION: 0x0075BCF0
bool __stdcall Plots::IsTutorialType(int entryType)
{
    int result = 0;
    C2DASource* table = g_rules->gdaStore->FindTable(0x6c);
    if (table != 0)
    {
        int* out = &result;
        table->GetIntByRowId(entryType, 0x12e4743c, out);
    }
    return result != 0;
}
