// The shared ItemLocation declaration lacks this nonvirtual member. Supply its
// prototype locally without changing the layout or redeclaring the class.
#define MoveItemFindingPlace(item, dest) MoveItemFindingPlace(item, dest); void* AddItemFindingPlace(void* outRecord, void* object)
#include "ItemMove.h"
#undef MoveItemFindingPlace

extern unsigned int g_inventoryFlags;

class FlagGuard {
public:
    unsigned int saved;
    FlagGuard() : saved(g_inventoryFlags) { g_inventoryFlags = g_inventoryFlags | 0x46; }
    ~FlagGuard() { g_inventoryFlags = saved; }
};

class ListItemLocation : public ItemLocation {
public:
    virtual ~ListItemLocation();
    virtual void Add(void* a, void* b);
    virtual void* Remove(void* outRecord, void* item, int count);
    virtual void* RemoveByTag(void* outRecord, void* tag, int count);
    virtual void SaveItemList(void* structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void* save_struct, unsigned int field_id);
    virtual void LoadItemList(void* structReader, unsigned int listId);
    virtual void vf1C();
    virtual bool SameKey(int* a, int* b);
    virtual unsigned int GetItemByIndex(unsigned int index);
    virtual void ReAddItem(void* item);
    int ownerId;
};

// FUNCTION: 0x007CA770
void ListItemLocation::ReAddItem(void* item)
{
    FlagGuard guard;
    int raw[sizeof(ItemMove) / sizeof(int)];
    ItemMove* move = (ItemMove*)raw;
    Remove(move, item, -1);
    move->~ItemMove();
    reinterpret_cast<ItemLocation*>(this)->AddItemFindingPlace(move, item);
    move->~ItemMove();
}
