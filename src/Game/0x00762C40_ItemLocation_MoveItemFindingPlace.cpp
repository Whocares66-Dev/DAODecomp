// ItemMove.h has the concrete result type but only a partial location API.
// Complete the method declarations without changing its layout.
#define MoveItemFindingPlace(item, dest) MoveItemFindingPlace(item, dest); \
    ItemLocationKey FindLocationForOrInvalid(void* itemPtr); \
    static ItemMove MoveItemTo(void* itemPtr, ItemLocation* holder, const ItemLocationKey& key)
#define STDWSTRING_GS_BUFFER
#include "ItemMove.h"
#undef MoveItemFindingPlace

// Isolate the older location and move declarations from the possessor API.
#include <windows.h>
namespace PossessorAPI {
#include "ItemPossessor.h"
}
using PossessorAPI::ItemPossessor;

extern unsigned int g_inventoryFlags;

class CClientExoApp {
public:
    void* GetItemPossessorById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

struct InventoryFlagGuard {
    unsigned int saved;
    InventoryFlagGuard(unsigned int bits) {
        saved = g_inventoryFlags;
        g_inventoryFlags = g_inventoryFlags | bits;
    }
    ~InventoryFlagGuard() {
        g_inventoryFlags = saved;
    }
};

// FUNCTION: 0x00762C40
ItemMove ItemLocation::MoveItemFindingPlace(void* item, ItemLocation* dest)
{
    if (item != 0) {
        InventoryFlagGuard guard(8);
        ItemMove moved = MoveItemTo(item, dest, dest->FindLocationForOrInvalid(item));
        if (dest != 0) {
            unsigned int ownerId = reinterpret_cast<const unsigned int*>(dest)[1];
            ItemPossessor* p = (ItemPossessor*)g_clientExoApp->GetItemPossessorById(ownerId);
            if (p != 0) {
                p->SendInventoryFullTelemetry(reinterpret_cast<bool*>(&moved));
            }
        }
        return moved;
    }
    return ItemMove();
}
