// Candidate for 0x006A70E0 CCCreature::HandleMessage_AcquireItemMessage.

#include "AcquireItemMessage.h"
#include "CCCreature.h"
#include "ItemPossessor.h"
#include "ItemMove.h"
#include "CCItem.h"
#include "CClientExoApp.h"
#include "GUI/GUIManager.h"
#include "GUI/InvokeCallbackMessage.h"

// The exe calls the displaced list's empty out of line (0x0086BEE0).
namespace std {
template<> bool vector<void*>::empty() const;
}

namespace Messages {
bool Send(void* param_1, void* param_2);
}

extern CClientExoApp* g_clientExoApp;
extern int g_inventoryFlags;
struct InventoryFlagRestore { int saved; InventoryFlagRestore(int bits) : saved(g_inventoryFlags) { g_inventoryFlags |= bits; } ~InventoryFlagRestore() { g_inventoryFlags = saved; } };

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
    ItemLocation* holder = item->location;
    ItemMove result = MoveItemIn(item);
    if (result.success == 0)
    {
        {
        Messages::Send(&GUI::InvokeCallbackMessage(L"inventory", L"Inventory.FlashFullOverlay", *result.message.GetText()), g_clientExoApp->guiSystem);
        }
        if (!reinterpret_cast<std::vector<void*>&>(result.displaced).empty())
        {
            result.MoveItemsTo(holder);
        }
    }
    return true;
    }
    return false;
}
