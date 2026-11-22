// Candidate for 0x006BC050 CCCreature::HandleMessage_UnequipItemMessage.


// Isolate the callback header's partial string layout from StdWString.h.
#define wstring InvokeCallbackWideString
#include "GUI/InvokeCallbackMessage.h"
#undef wstring

// Complete the nonvirtual CCItem declarations used by this caller.
#define ForScript_DestroyObject(...) ForScript_DestroyObject(__VA_ARGS__); int GetSoundVariation(); int GetBaseItemType()
#include "ItemMove.h"
#undef ForScript_DestroyObject

namespace GUI {
class DragonAgeGUISystem;
class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, std::wstring* column);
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

inline void* __cdecl operator new(unsigned int, void* p) { return p; }
struct BufferedItemMove {
    char storage[sizeof(ItemMove)];
    __forceinline BufferedItemMove(CCCreature* creature, CCItem* item) {
        new (storage) ItemMove(creature->Unequip(item));
    }
    __forceinline ~BufferedItemMove() { ((ItemMove*)storage)->~ItemMove(); }
    __forceinline ItemMove& get() { return *(ItemMove*)storage; }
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
            std::wstring click(L"Click");
            GUI::GUIManager::Get()->PlayGUISound(iVar1, &click);
        }
        BufferedItemMove bufferedMove(this, item);
        ItemMove& move = bufferedMove.get();
        if (move.success == 0)
        {
            std::wstring function(L"Inventory.FlashFullOverlay");
            std::wstring movie(L"inventory");
            Messages::Send(GUI::InvokeCallbackMessage((std::InvokeCallbackWideString*)&movie, (std::InvokeCallbackWideString*)&function, (std::InvokeCallbackWideString*)move.message.GetText()), g_clientExoApp->GetGUISystem());
        }
        equipment.NotifyObservers();
        return true;
    }
    return false;
}


