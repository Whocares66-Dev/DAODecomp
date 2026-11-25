// Candidate for 0x007F62F0 LookAt::EnsureConfigsLoaded.

#include "LookAt/PartConfig.h"

// CRules embeds an older C2DASource definition; isolate that duplicate
// while retaining the complete verified rules and store declarations.
#include "CRules.h"  // verified class header (tools/adopt.py)

extern CRules* g_rules;


// FUNCTION: 0x007F62F0
void LookAt::EnsureConfigsLoaded()
{
    if (s_configsLoaded == 0) {
        C2DASource* gdaTable = reinterpret_cast<C2DASource*>(g_rules->gdaStore->FindTable(0xe5));
        if (gdaTable != 0) {
            unsigned int rowId = 0;
            PartConfig* cfg = s_partConfigs;
            int remaining = 3;
            do {
                cfg->Load(gdaTable, rowId);
                rowId = rowId + 1;
                cfg = cfg + 1;
                remaining = remaining - 1;
            } while (remaining != 0);
            s_configsLoaded = 1;
        }
        ComputeLimitsInDegrees();
        return;
    }
    return;
}
