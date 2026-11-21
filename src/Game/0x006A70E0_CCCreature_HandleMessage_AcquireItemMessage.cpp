// Candidate for 0x006A70E0 CCCreature::HandleMessage_AcquireItemMessage.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};

template<class T> class vector {
public:
    int pad[4];
    bool empty();
};
}

class LocString {
public:
    char pad[40];
    void* GetText();
};

namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, void* column);
};

class InvokeCallbackMessage {
public:
    int pad[22];
    InvokeCallbackMessage(std::wstring* movie, std::wstring* function, void* argument);
    ~InvokeCallbackMessage();
};
}

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class ItemMove {
public:
    unsigned char success;      // 0x00
    int pad0[(0x20 - 4) / 4];
    std::vector<void*> displaced;  // 0x20
    int pad1[(0x38 - 0x30) / 4];
    LocString message;          // 0x38
    void MoveItemsTo(void* holder);
    ~ItemMove();
};

class CCItem;

class ItemPossessor {
public:
    ItemMove MoveItemIn(CCItem* item);
};

class CCItem {
public:
    char pad0[0x4e8];
    void* holder;               // 0x4e8
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
    char pad0[0x158];
    void* guiSystem;            // 0x158
};

extern CClientExoApp* g_clientExoApp;
extern int g_inventoryFlags;
struct InventoryFlagRestore { int saved; InventoryFlagRestore(int bits) : saved(g_inventoryFlags) { g_inventoryFlags |= bits; } ~InventoryFlagRestore() { g_inventoryFlags = saved; } };

struct AcquireItemMessage {
    int pad0;
    unsigned int itemId;        // 0x04
};

class CCCreature {
public:
    char pad0[0x440];
    ItemPossessor possessor;    // 0x440
    bool HandleMessage_AcquireItemMessage(AcquireItemMessage* msg);
};

// FUNCTION: 0x006A70E0
bool CCCreature::HandleMessage_AcquireItemMessage(AcquireItemMessage* msg)
{
    CCItem* item = g_clientExoApp->GetItemById(msg->itemId);
    if (item != 0)
    {
    {
        std::wstring click(L"Click");
        GUI::GUIManager::Get()->PlayGUISound(0x12, &click);
    }
    InventoryFlagRestore restore(0x424);
    void* holder = item->holder;
    ItemMove move = possessor.MoveItemIn(item);
    if (move.success == 0)
    {
        {
        std::wstring flashFn(L"Inventory.FlashFullOverlay");
        std::wstring movie(L"inventory");
        Messages::Send(&GUI::InvokeCallbackMessage(&movie, &flashFn, move.message.GetText()), g_clientExoApp->guiSystem);
        }
        if (!move.displaced.empty())
        {
            move.MoveItemsTo(holder);
        }
    }
    return true;
    }
    return false;
}
