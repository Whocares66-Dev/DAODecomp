#include "SellItemMessage.h"
#include "ItemIteratorImpl.h"

namespace SmartData {
template<class T> class Attribute {
public:
    int pad0[3];
    T unkC;

    __declspec(noinline) T Get() { return unkC; }
};
}

class ItemContainer;
class CCCreature;

// ItemIteratorHandle.h exposes only the destructor slot of its iterator.
// The handle forwards these operations through the ItemIteratorImpl interface.
class ItemIteratorHandle {
public:
    ItemIteratorHandle(ItemContainer* container);
    ~ItemIteratorHandle();

    __forceinline bool Valid() { return handle && handle->IsValid(); }
    __forceinline CCItem* Current() { return handle ? handle->Current() : 0; }
    __forceinline void Next() { if (handle) handle->Next(); }

    ItemIteratorImpl* handle;
};

class CCItem {
public:
    bool IsStackable();

    char pad0[0x4e8];
    ItemContainer* location;
    char pad4EC[0x600 - 0x4ec];
    SmartData::Attribute<int> stackingGroupId;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
    CCItem* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class Store {
public:
    bool SellItem(CCCreature* creature, CCItem* item, int count);
    bool HandleMessage_SellItemMessage(const SellItemMessage* message);
};

// FUNCTION: 0x007EC740
bool Store::HandleMessage_SellItemMessage(const SellItemMessage* message)
{
    CCCreature* creature = g_clientExoApp->GetCreatureById(message->creatureId);
    union {
        CCItem* item;
        ItemContainer* location;
    };
    item = g_clientExoApp->GetItemById(message->itemId);
    if (!creature || !item) return false;
    if (message->count <= 1 || item->IsStackable())
        return SellItem(creature, item, message->count);

    int group = item->stackingGroupId.Get();
    int count = 0;
    location = item->location;
    ItemIteratorHandle it(location);
    for (;; it.Next()) {
        if (!it.Valid()) return true;
        CCItem* current = it.Current();
        if (current->stackingGroupId.Get() == group) {
            CCItem* sellItem = it.Current();
            if (!SellItem(creature, sellItem, 1)) break;
            if (++count >= message->count) return true;
        }
    }
    return false;
}

