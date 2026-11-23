#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"
#include "SmartData/IAttribute.h"
#include "BuyItemMessage.h"

namespace SmartData {
template<class T> class Attribute {
public:
    __declspec(noinline) T Get() { return value; }
    int pad[3];
    T value;
};
}
class CCItem {
public:
    bool IsStackable();
    int pad[0x600/4];
    SmartData::Attribute<int> stackingGroupId;
    int pad610[(0x650-0x610)/4];
    SmartData::Attribute<bool> unk650;
};
class CCCreature;
class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int);
    CCItem* GetItemById(unsigned int);
};
extern CClientExoApp* g_clientExoApp;
class ItemRepository;
class Store {
public:
    bool BuyItem(CCCreature*, CCItem*, int);
    bool HandleMessage_BuyItemMessage(const BuyItemMessage* message);
    int pad[0x444/4];
    SmartData::Attribute<ItemRepository*> inventory;
};
static __forceinline bool IteratorValid(const ItemIteratorHandle& it) { return it.handle && reinterpret_cast<ItemIteratorImpl*>(it.handle)->IsValidBool(); }
static __forceinline CCItem* IteratorCurrent(const ItemIteratorHandle& it) { return it.handle ? reinterpret_cast<ItemIteratorImpl*>(it.handle)->Current() : 0; }
static __forceinline void IteratorNext(const ItemIteratorHandle& it) { if (it.handle) reinterpret_cast<ItemIteratorImpl*>(it.handle)->Next(); }
// FUNCTION: 0x007ED340
bool Store::HandleMessage_BuyItemMessage(const BuyItemMessage* message)
{
    CCCreature* creature = g_clientExoApp->GetCreatureById(message->creatureId);
    CCItem* item = g_clientExoApp->GetItemById(message->itemId);
    bool result = true;
    if (!creature || !item) result = false;
    else if (message->count > 1 && !item->IsStackable()) {
        int group = item->stackingGroupId.Get();
        int count = 0;
        ItemIteratorHandle it((ItemContainer*)inventory.Get());
        for (;; IteratorNext(it)) {
            if (!IteratorValid(it)) break;
            CCItem* c = IteratorCurrent(it);
            if (c->stackingGroupId.Get() == group) {
                c = IteratorCurrent(it);
                if (c->unk650.Get()) {
                    while (count < message->count) {
                        c = IteratorCurrent(it);
                        if (!BuyItem(creature, c, 1)) { result = false; break; }
                        ++count;
                    }
                    break;
                }
                c = IteratorCurrent(it);
                if (!BuyItem(creature, c, 1)) { result = false; break; }
                if (++count >= message->count) break;
            }

        }
    } else result = BuyItem(creature, item, message->count);
    ((SmartData::IAttribute*)&inventory)->NotifyObservers();
    return result;
}
