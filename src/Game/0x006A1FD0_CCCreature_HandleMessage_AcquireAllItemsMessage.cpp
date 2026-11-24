#include "AcquireAllItemsMessage.h"
#include "CCCreature.h"
#include "ItemPossessor.h"
#include "ItemMove.h"
#include "CClientExoApp.h"
#include "GUI/InvokeCallbackMessage.h"

namespace Messages { bool Send(const GUI::InvokeCallbackMessage&, void*); }
extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;
class InventoryFlagsGuard { public: unsigned int old; __forceinline InventoryFlagsGuard() : old(g_inventoryFlags) { g_inventoryFlags |= 0x424; } __forceinline ~InventoryFlagsGuard() { g_inventoryFlags = old; } };
// FUNCTION: 0x006A1FD0
unsigned char CCCreature::HandleMessage_AcquireAllItemsMessage(AcquireAllItemsMessage* msg) {
    InventoryFlagsGuard guard;
    ItemMove move = MoveAllItemsIn(msg->unk4);
    if (!move.success) {
        Messages::Send(GUI::InvokeCallbackMessage(L"inventory", L"Inventory.FlashFullOverlay", *move.message.GetText()), g_clientExoApp->guiSystem);
    }
    return move.success;
}
