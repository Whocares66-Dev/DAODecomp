// Candidate for 0x006A70E0 CCCreature::HandleMessage_AcquireItemMessage.

#include "AcquireItemMessage.h"
#define ItemMove OpaqueItemMove
#define ItemLocation PossessorItemLocation
#include "ItemPossessor.h"
#undef ItemLocation
#undef ItemMove

// ItemPossessor supplies an opaque ItemMove. Use the detailed header for its fields.
#include "Multithreading/SynchSafePointerList.h"
#define vector ItemMoveVector
#include "ItemMove.h"
#undef vector

// Both headers describe the same returned object. Forward cleanup to the detailed type.
__forceinline OpaqueItemMove::~OpaqueItemMove()
{
    reinterpret_cast<ItemMove*>(this)->~ItemMove();
}

// The callback header describes the embedded string body and its padding separately.
#define wstring CallbackStringBody
#define Messages CallbackMessageBase
#include "GUI/InvokeCallbackMessage.h"
#undef Messages
#undef wstring

namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, void* column);
};
}

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
    char pad0[0x158];
    void* guiSystem;            // 0x158
};

extern CClientExoApp* g_clientExoApp;
extern int g_inventoryFlags;
struct InventoryFlagRestore { int saved; InventoryFlagRestore(int bits) : saved(g_inventoryFlags) { g_inventoryFlags |= bits; } ~InventoryFlagRestore() { g_inventoryFlags = saved; } };

class CCCreature {
public:
    char pad0[0x440];
    ItemPossessor* GetPossessor() { return reinterpret_cast<ItemPossessor*>(this + 1); }
    bool HandleMessage_AcquireItemMessage(AcquireItemMessage* msg);
};

// FUNCTION: 0x006A70E0
bool CCCreature::HandleMessage_AcquireItemMessage(AcquireItemMessage* msg)
{
    CCItem* item = g_clientExoApp->GetItemById(msg->field_0x4);
    if (item != 0)
    {
    {
        std::wstring click(L"Click");
        GUI::GUIManager::Get()->PlayGUISound(0x12, &click);
    }
    InventoryFlagRestore restore(0x424);
    ItemLocation* holder = *reinterpret_cast<ItemLocation**>(reinterpret_cast<char*>(item) + 0x4e8);
    OpaqueItemMove result = GetPossessor()->MoveItemIn(item);
    ItemMove& move = reinterpret_cast<ItemMove&>(result);
    if (move.success == 0)
    {
        {
        std::wstring flashFn(L"Inventory.FlashFullOverlay");
        std::wstring movie(L"inventory");
        Messages::Send(&GUI::InvokeCallbackMessage(reinterpret_cast<std::CallbackStringBody*>(&movie), reinterpret_cast<std::CallbackStringBody*>(&flashFn), reinterpret_cast<std::CallbackStringBody*>(move.message.GetText())), g_clientExoApp->guiSystem);
        }
        if (!reinterpret_cast<std::vector<void*>&>(move.displaced).empty())
        {
            move.MoveItemsTo(holder);
        }
    }
    return true;
    }
    return false;
}
