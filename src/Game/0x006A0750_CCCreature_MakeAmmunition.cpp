#include "CResRef.h"
#include "CCItem.h"
#include "CCCreature.h"
#include "SmartData/Attribute.h"
// Candidate for 0x006A0750 CCCreature::MakeAmmunition.

#include "CRules.h"  // verified class header (tools/adopt.py)
#include "CItem.h"  // verified class header (tools/adopt.py)
#include "VC8StringOperations.h"
#pragma pack(push, 1)

#pragma pack(pop)









extern CRules* g_rules;
extern unsigned int g_inventoryFlags;


// FUNCTION: 0x006A0750
void CCCreature::MakeAmmunition(int ammoBaseItem, CCItem* launcher, int weaponSet)
{
    if ((g_inventoryFlags & 0x200) == 0)
    {
        CCItem* item = new CCItem(-1, (int)ammoBaseItem);
        item->defaultAmmo.Set(true);
        item->droppable = 0;
        std::wstring str;
        g_rules->GetString(6, item->GetBaseItem(), 0x575cb751, &str);
        if (!str.empty())
        {
            __declspec(align(1)) CResRef resref(str);
            item->LoadTemplate(&resref, false, 0);
        }
        int tableId;
        g_rules->GetInt(6, launcher->GetBaseItem(), 0x43b54707, &tableId);
        GdaStore* store = g_rules->gdaStore;
        C2DASource* table = store->FindTable(tableId);
        if (table != 0)
        {
            int variation = 1;
            table->GetIntByRowId(launcher->GetAppearance(), 0xefce6d44, &variation);
            item->{vfptr}.SetVariation((unsigned char)variation);
        }
        Equip(item, 2, weaponSet);
    }
}
