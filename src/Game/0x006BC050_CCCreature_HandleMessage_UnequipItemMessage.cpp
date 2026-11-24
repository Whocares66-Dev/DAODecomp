// Candidate for 0x006BC050 CCCreature::HandleMessage_UnequipItemMessage.


#include "GUI/InvokeCallbackMessage.h"
#include "GUI/GUIManager.h"
#include "ItemMove.h"
#include "CCItem.h"
#include "CClientExoApp.h"

namespace GUI { class DragonAgeGUISystem; }

namespace Messages {
bool Send(const GUI::InvokeCallbackMessage& param_1, GUI::DragonAgeGUISystem* param_2);
}

extern CClientExoApp* g_clientExoApp;

class Equipment;
struct UnequipMessage {
    int unk0;
    unsigned int itemId;        // +4
};

class CCCreature {
public:
    char pad0[0xbe0];
    SmartData::Attribute<Equipment*> equipment;    // 0xbe0
    ItemMove Unequip(CCItem* item);
    bool HandleMessage_UnequipItemMessage(UnequipMessage* msg);
};


// FUNCTION: 0x006BC050
bool CCCreature::HandleMessage_UnequipItemMessage(UnequipMessage* msg)
{
    CCItem* item = g_clientExoApp->GetItemById(msg->itemId);
    if (item != 0)
    {
        int iVar1 = item->GetSoundVariation();
        int iVar2 = item->GetBaseItemType();
        switch (iVar2)
        {
        case 4:
        {
            unsigned t = (iVar1 != 0 ? 0x18 : 0x1a);
            iVar1 = t;
            break;
        }
        case 3:
            iVar1 = 0x18;
            break;
        case 2:
        {
            unsigned t = (iVar1 == 0 ? 0x14 : 0x16);
            iVar1 = t;
            break;
        }
        case 5:
            iVar1 = 0x16;
            break;
        case 6:
            iVar1 = 0x1c;
            break;
        case 8:
            iVar1 = 0x4f;
            break;
        case 1:
            iVar1 = 0x11;
            break;
        case 7:
        default:
            iVar1 = 0x11;
            break;
        }
        {
            GUI::GUIManager::Get()->PlayGUISound(iVar1, L"Click");
        }
        ItemMove move = Unequip(item);
        if (move.success == 0)
        {
            Messages::Send(GUI::InvokeCallbackMessage(L"inventory", L"Inventory.FlashFullOverlay", *move.message.GetText()), (GUI::DragonAgeGUISystem*)g_clientExoApp->GetGUISystem());
        }
        equipment.NotifyObservers();
        return true;
    }
    return false;
}


