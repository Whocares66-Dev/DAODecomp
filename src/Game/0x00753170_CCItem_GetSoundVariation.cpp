// Candidate for 0x00753170 CCItem::GetSoundVariation.

#include "CRules.h"  // verified class header (tools/adopt.py)






extern CRules* g_rules;

class CCItem {
public:
    virtual ~CCItem();
    int pad0[(0x464 - 4) / 4];
    unsigned short baseItem;
    int GetSoundVariation();
};

// FUNCTION: 0x00753170
int CCItem::GetSoundVariation()
{
    int result = 0;
    C2DASource* table = g_rules->gdaStore->FindTable(6);
    if (table != 0) {
        table->GetIntByRowId(baseItem, 0xec2488dc, &result);
    }
    return result;
}
