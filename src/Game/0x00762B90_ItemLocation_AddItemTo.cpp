#include "ItemMove.h"
extern unsigned int g_inventoryFlags;

// Operations not yet exposed by the verified ItemLocation declaration.
namespace {
class ItemLocation {
public:
    void* FindLocationForOrInvalid(void* out, void* item);
    static void* __cdecl TryAddItem(void* out_move, void* item, void* destination, void* location_record);
};
typedef ItemLocation ItemLocationAccess;
}


struct ItemLocationScratch {
    unsigned int tag;
    // The lookup fills the key; do not run the default key constructors here.
    unsigned int key[sizeof(ItemLocationKey) / sizeof(unsigned int)];
};

struct InventoryFlagRestore {
    unsigned int saved;
    InventoryFlagRestore(unsigned int s) : saved(g_inventoryFlags) { g_inventoryFlags |= s; }
    ~InventoryFlagRestore() { g_inventoryFlags = saved; }
};

// FUNCTION: 0x00762B90
ItemMove* AddItemTo(ItemMove* out, void* item, ::ItemLocation* dest)
{
    ItemLocationScratch local;
    local.tag = 0;
    if (item != 0) {
        InventoryFlagRestore restore(8);
        void* location_record = reinterpret_cast<ItemLocationAccess*>(dest)->FindLocationForOrInvalid(&local.key, item);
        ItemLocationAccess::TryAddItem(out, item, dest, location_record);
        return out;
    }
    out->ItemMove::ItemMove();
    return out;
}
