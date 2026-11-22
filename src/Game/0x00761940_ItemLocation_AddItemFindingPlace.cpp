// ItemMove.h declares the static helper but not these two instance methods.
// Supplement the declaration in this TU without replacing the shared types
// or adding any data members or virtual slots to the header's class.
#define MoveItemFindingPlace(itemParam, destParam) \
    MoveItemFindingPlace(itemParam, destParam); \
    void* FindLocationForOrInvalid(void* out, void* item); \
    void* AddItemFindingPlace(void* out, void* item)
#include "ItemMove.h"
#undef MoveItemFindingPlace

extern unsigned int g_inventoryFlags;

struct LocationScratch {
    unsigned int tag;
    unsigned int key[sizeof(ItemLocationKey) / sizeof(unsigned int)];
};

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

// Only the Add slot of the instance vtable is needed here.
struct ItemLocationAddInterface {
    virtual ~ItemLocationAddInterface();
    virtual void Add(void* out, void* item, void* location);
};

// FUNCTION: 0x00761940
void* ItemLocation::AddItemFindingPlace(void* out, void* item)
{
    LocationScratch local;
    local.tag = 0;
    if (item != 0) {
        InventoryFlagGuard guard(8);
        reinterpret_cast<ItemLocationAddInterface*>(this)->Add(out, item, FindLocationForOrInvalid(&local.key, item));
    } else {
        ((ItemMove*)out)->ItemMove::ItemMove();
    }
    return out;
}
