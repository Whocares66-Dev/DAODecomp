extern unsigned int g_inventoryFlags;

class ItemMove {
public:
    char pad[96];
    ItemMove();
    ItemMove(const ItemMove& other);
    ~ItemMove();
};

struct ItemLocationKey {
    unsigned int f[6];
};

class ItemPossessor {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void Slot4(ItemMove* move);
};

class CClientExoApp {
public:
    void* GetItemPossessorById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ItemLocation {
public:
    virtual ~ItemLocation();
    unsigned int ownerId;
    ItemLocationKey FindLocationForOrInvalid(void* item);
    static ItemMove MoveItemTo(void* item, ItemLocation* dest, const ItemLocationKey& location);
    static ItemMove MoveItemFindingPlace(void* item, ItemLocation* dest);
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

// FUNCTION: 0x00762C40
ItemMove ItemLocation::MoveItemFindingPlace(void* item, ItemLocation* dest)
{
    if (item != 0) {
        InventoryFlagGuard guard(8);
        ItemMove moved = MoveItemTo(item, dest, dest->FindLocationForOrInvalid(item));
        if (dest != 0) {
            unsigned int ownerId = dest->ownerId;
            ItemPossessor* p = (ItemPossessor*)g_clientExoApp->GetItemPossessorById(ownerId);
            if (p != 0) {
                p->Slot4(&moved);
            }
        }
        return moved;
    }
    return ItemMove();
}
