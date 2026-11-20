// Candidate for 0x006BE330 CCCreature::HandleMessage_EquipItemMessage.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class CCItem {
public:
    int GetSoundVariation();
    int GetBaseItemType();
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;

namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, std::wstring* column);
};
}

struct EquipMessage {
    int unk0;
    unsigned int itemId;   // +4
    int value;             // +8
};

class InventoryFlagsGuard {
public:
    unsigned int saved;
    InventoryFlagsGuard() { saved = g_inventoryFlags; g_inventoryFlags |= 0x80; }
    ~InventoryFlagsGuard() { g_inventoryFlags = saved; }
};

class CCCreature {
public:
    bool Equip(CCItem* item, int value, int slot);
    bool HandleMessage_EquipItemMessage(EquipMessage* msg);
};

static __forceinline int SoundRow(int type, int sound)
{
    switch (type)
    {
    case 4:
        return (sound == 0) * 2 + 0x17;
    case 3:
        return 0x17;
    case 2:
        return (sound != 0) * 2 + 0x13;
    case 5:
        return 0x15;
    case 6:
        return 0x1b;
    case 8:
        return 0x4e;
    case 1:
        return 0xe;
    }
    return 0xe;
}

// FUNCTION: 0x006BE330
bool CCCreature::HandleMessage_EquipItemMessage(EquipMessage* msg)
{
    CCItem* item = (CCItem*)g_clientExoApp->GetItemById(msg->itemId);
    if (item != 0)
    {
        int sound = item->GetSoundVariation();
        int type = item->GetBaseItemType();
        int row;
        switch (type)
        {
        case 4:
            row = sound == 0 ? 0x19 : 0x17;
            break;
        case 3:
            row = 0x17;
            break;
        case 2:
            row = sound != 0 ? 0x15 : 0x13;
            break;
        case 5:
            row = 0x15;
            break;
        case 6:
            row = 0x1b;
            break;
        case 8:
            row = 0x4e;
            break;
        case 1:
            row = 0xe;
            break;
        default:
            row = 0xe;
            break;
        }
        InventoryFlagsGuard guard;
        if (Equip(item, msg->value, -1))
        {
            std::wstring click(L"Click");
            GUI::GUIManager::Get()->PlayGUISound(row, &click);
        }
        return true;
    }
    return false;
}
