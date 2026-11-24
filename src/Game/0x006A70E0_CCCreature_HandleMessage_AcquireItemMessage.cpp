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

// GUI/InvokeCallbackMessage.h carries its own copy of the message base classes (to be replaced by the real
// Messages headers): kept apart from this file's Messages.
namespace CallbackMessageBase { using Messages::ClassInfo; }
#define Messages CallbackMessageBase
#include "GUI/InvokeCallbackMessage.h"
#undef Messages

namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, const ECBase::ECString& column);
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

// The constructor takes the names by address; the caller passes literals, so each is a temporary bound to the
// reference (below the message temporary, not a /GS buffer).

// FUNCTION: 0x006A70E0
bool CCCreature::HandleMessage_AcquireItemMessage(AcquireItemMessage* msg)
{
    CCItem* item = g_clientExoApp->GetItemById(msg->field_0x4);
    if (item != 0)
    {
    GUI::GUIManager::Get()->PlayGUISound(0x12, L"Click");
    InventoryFlagRestore restore(0x424);
    ItemLocation* holder = *reinterpret_cast<ItemLocation**>(reinterpret_cast<char*>(item) + 0x4e8);
    OpaqueItemMove result = GetPossessor()->MoveItemIn(item);
    ItemMove& move = reinterpret_cast<ItemMove&>(result);
    if (move.success == 0)
    {
        {
        Messages::Send(&GUI::InvokeCallbackMessage(L"inventory", L"Inventory.FlashFullOverlay", *reinterpret_cast<ECBase::ECString*>(move.message.GetText())), g_clientExoApp->guiSystem);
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
