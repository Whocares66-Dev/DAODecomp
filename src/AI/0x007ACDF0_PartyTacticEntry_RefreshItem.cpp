#include "PartyTacticEntry.h"
#include "CClientExoApp.h"
#include "CCItem.h"
#include "CResRef.h"
#include "ItemTemplate.h"

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x007ACDF0
void PartyTacticEntry::RefreshItem(bool flag)
{
    if (command.Get() == 7) {
        SmartData::Attribute<unsigned int>* cmdItem = &commandItem;
        if (cmdItem->Get() != (unsigned int)-1) {
            CCItem* item = g_clientExoApp->GetItemById(cmdItem->Get());
            if (item != 0) {
                itemResRef = item->wsA;
                itemTag = item->tagText;
                ECBase::ECString* text = item->nameAttribute.GetValueAddress()->GetText();
                itemName.Set(*text);
                itemIcon.Set(item->iconName);
                commandParam.Set(item->abilityId.Get());
            } else {
                cmdItem->Set((unsigned int)-1);
            }
        } else if (flag) {
            ECBase::ECString description;
            __declspec(align(1)) CResRef ref(itemResRef);
            int abilityId;
            ItemTemplate::ReadDisplay(
                &ref,
                itemName.GetValueAddress(),
                itemIcon.GetValueAddress(),
                &description,
                &abilityId);
        }
    } else {
        commandItem.Set((unsigned int)-1);
        itemName.Set(L"");
        itemIcon.Set(L"");
        itemResRef.Assign(L"");
        itemTag.Assign(L"");
    }
}
