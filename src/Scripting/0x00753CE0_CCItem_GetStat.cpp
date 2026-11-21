// Candidate for 0x00753CE0 CCItem::GetStat. Check: python tools/daocheck.py <this file>

#include "CRules.h"  // verified class header (tools/adopt.py)






extern CRules* g_rules;

class CCItem {
public:
    unsigned int GetStatColumnHash(int statId);
    int GetMaterialTypeMaterial();
    float GetStat(int statId);
    char pad0[0x464];
    unsigned short baseItem;
};

// FUNCTION: 0x00753CE0
float CCItem::GetStat(int statId)
{
    unsigned int columnHash = GetStatColumnHash(statId);
    float value = 0.0f;
    C2DASource* table = g_rules->gdaStore->FindTable(0x6e);
    if (table != 0) {
        table->GetFloatByRowId(baseItem, columnHash, &value);
    }
    float mult = 1.0f;
    int rowId = GetMaterialTypeMaterial();
    if (rowId != 0) {
        table = g_rules->gdaStore->FindTable(0x9f);
        if (table != 0) {
            table->GetFloatByRowId(rowId, columnHash, &mult);
        }
    }
    if (mult <= 0.0f) {
        mult = 1.0f;
    }
    return mult * value;
}
