// Isolate the message header's padded, partial string declaration.
#define wstring InvokeCallbackWideString
#include "GUI/InvokeCallbackMessage.h"
#undef wstring

// Expose the existing alignment bytes so ItemMove retains its /GS treatment.
#define itemChanged itemChanged; char alignmentPadding[3]
#include "ItemMove.h"
#undef itemChanged
// Keep the complete ItemMove declaration for transfer results. The possessor
// header also carries older opaque dependency declarations.
typedef ItemMove InventoryTransferResult;
#define ItemMove PossessorItemMoveStorage
#define ItemLocation PossessorItemLocation
#define MoveAllItemsIn(...) UnusedMoveAllItemsIn(__VA_ARGS__); InventoryTransferResult MoveAllItemsIn(__VA_ARGS__)
#include "ItemPossessor.h"
#undef MoveAllItemsIn
#undef ItemLocation
#undef ItemMove
namespace Messages { bool Send(const GUI::InvokeCallbackMessage&, void*); }
class CClientExoApp { public: char pad0[0x158]; void* guiSystem; };
extern CClientExoApp* g_clientExoApp;
extern unsigned int g_inventoryFlags;
class AcquireAllItemsMsg { public: int unk0; unsigned int sourceId; };
class CCObject { public: virtual ~CCObject(); char pad4[0x43c]; };
class CCCreature : public CCObject, public ItemPossessor { public: unsigned char HandleMessage_AcquireAllItemsMessage(AcquireAllItemsMsg*); };
class InventoryFlagsGuard { public: unsigned int old; __forceinline InventoryFlagsGuard() : old(g_inventoryFlags) { g_inventoryFlags |= 0x424; } __forceinline ~InventoryFlagsGuard() { g_inventoryFlags = old; } };
// FUNCTION: 0x006A1FD0
unsigned char CCCreature::HandleMessage_AcquireAllItemsMessage(AcquireAllItemsMsg* msg) {
    InventoryFlagsGuard guard;
    ItemMove move = MoveAllItemsIn(msg->sourceId);
    if (!move.success) {
        std::wstring function(L"Inventory.FlashFullOverlay");
        std::wstring movie(L"inventory");
        Messages::Send(GUI::InvokeCallbackMessage((std::InvokeCallbackWideString*)&movie, (std::InvokeCallbackWideString*)&function, (std::InvokeCallbackWideString*)move.message.GetText()), g_clientExoApp->guiSystem);
    }
    return move.success;
}





