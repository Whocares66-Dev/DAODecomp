// Candidate for 0x006BC050 CCCreature::HandleMessage_UnequipItemMessage.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int buf[7];
};
}

class LocString {
public:
    int buf[7];
    void* GetText();
};

class CCItem {
public:
    int GetSoundVariation();
    int GetBaseItemType();
};

class ItemMove {
public:
    unsigned char success;      // 0x00
    char pad0[0x38 - 1];
    LocString message;          // 0x38
    int unk54[3];
    ~ItemMove();
};

namespace GUI {
class DragonAgeGUISystem;
class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, std::wstring* column);
};

class InvokeCallbackMessage {
public:
    InvokeCallbackMessage(const std::wstring& movie, const std::wstring& function, const std::wstring& argument);
    virtual ~InvokeCallbackMessage();
    int pad[(0x58 - 4)/4];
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
            std::wstring click(L"Click");
            GUI::GUIManager::Get()->PlayGUISound(iVar1, &click);
        }
        ItemMove move = Unequip(item);
        if (move.success == 0)
        {
            Messages::Send(GUI::InvokeCallbackMessage(L"inventory", L"Inventory.FlashFullOverlay", *(std::wstring*)move.message.GetText()), g_clientExoApp->GetGUISystem());
        }
        equipment.NotifyObservers();
        return true;
    }
    return false;
}


