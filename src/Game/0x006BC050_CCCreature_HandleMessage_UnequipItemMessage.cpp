// Candidate for 0x006BC050 CCCreature::HandleMessage_UnequipItemMessage.


// Isolate the callback header's partial string layout from StdWString.h.
#include "GUI/InvokeCallbackMessage.h"

// Complete the nonvirtual CCItem declarations used by this caller.
#define ForScript_DestroyObject(...) ForScript_DestroyObject(__VA_ARGS__); int GetSoundVariation(); int GetBaseItemType()
#include "ItemMove.h"
#undef ForScript_DestroyObject

namespace GUI {
class DragonAgeGUISystem;
class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, const ECBase::ECString& column);
};


}

namespace Messages {
bool Send(const GUI::InvokeCallbackMessage& param_1, GUI::DragonAgeGUISystem* param_2);
}

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;
    __forceinline GUI::DragonAgeGUISystem* GetGUISystem() { return guiSystem; }            // 0x158
};

extern CClientExoApp* g_clientExoApp;

class Equipment;
namespace SmartData {
template<class T> class Attribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void NotifyObservers();
};
}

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
            Messages::Send(GUI::InvokeCallbackMessage(L"inventory", L"Inventory.FlashFullOverlay", *(ECBase::ECString*)move.message.GetText()), g_clientExoApp->GetGUISystem());
        }
        equipment.NotifyObservers();
        return true;
    }
    return false;
}


