extern unsigned int g_inventoryFlags;

class ItemMove {
public:
    ItemMove();
};

struct ItemLocationKey {
    unsigned int f[6];
};

class ItemLocation {
public:
    unsigned int ownerId;
    void* FindLocationForOrInvalid(void* out, void* item);
    static void* __cdecl TryAddItem(void* out_move, void* item, void* destination, void* location_record);
    static ItemMove* AddItemTo(ItemMove* out, void* item, ItemLocation* dest);
};


struct ItemLocationScratch {
    unsigned int tag;
    ItemLocationKey key;
};

struct InventoryFlagRestore {
    unsigned int saved;
    InventoryFlagRestore(unsigned int s) : saved(g_inventoryFlags) { g_inventoryFlags |= s; }
    ~InventoryFlagRestore() { g_inventoryFlags = saved; }
};

// FUNCTION: 0x00762B90
ItemMove* ItemLocation::AddItemTo(ItemMove* out, void* item, ItemLocation* dest)
{
    ItemLocationScratch local;
    local.tag = 0;
    if (item != 0) {
        InventoryFlagRestore restore(8);
        void* location_record = dest->FindLocationForOrInvalid(&local.key, item);
        TryAddItem(out, item, dest, location_record);
        return out;
    }
    out->ItemMove::ItemMove();
    return out;
}
