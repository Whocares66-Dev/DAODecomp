#define ITEMMOVE_EXTERNAL_LOCATION_TYPES
#include <ItemMove.h>
#include <ItemIteratorHandle.h>
#include <ItemIteratorImpl.h>

namespace std {
template<class K, class V> class map {
public:
    struct iterator {
        const map* owner;
        void* node;
        __forceinline bool operator!=(const iterator& rhs) const {
            if (!owner || owner != rhs.owner) _invalid_parameter_noinfo();
            return node != rhs.node;
        }
    };
    void* unk0;
    void* head;
    __forceinline iterator end() const { iterator it = {this, head}; return it; }
    // The result slot precedes the key in VC8's member calling convention.
    iterator* find(iterator* result, const K& key);
    V& operator[](const K& key);
};
}

static __forceinline ItemIteratorImpl* Iterator(const ItemIteratorHandle& it)
{
    return reinterpret_cast<ItemIteratorImpl*>(it.handle);
}

static __forceinline bool Valid(const ItemIteratorHandle& it)
{
    if (Iterator(it) && (unsigned char)Iterator(it)->IsValid())
        return true;
    return false;
}

static __forceinline unsigned int CurrentId(const ItemIteratorHandle& it)
{
    return it.handle ? Iterator(it)->CurrentId() : -1;
}

static __forceinline CCItem* Current(const ItemIteratorHandle& it)
{
    return it.handle ? Iterator(it)->Current() : 0;
}

static __forceinline void Next(const ItemIteratorHandle& it)
{
    if (it.handle)
        Iterator(it)->Next();
}

class ItemLocation {
public:
    static ItemMove MoveItemTo(CCItem* item, ItemLocation* loc, const ItemLocationKey* pos);
};

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    template<class T> T* const& GetValue() const;
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void NotifyObservers();
};
}

class CCItem {
public:
    int unk0;
    SmartData::Attribute id;
};
class CCCreature {
public:
    int unk0;
    SmartData::Attribute id;
    char pad8[0xbe0 - 8];
    SmartData::Attribute equipment;
};
class CCPlaceable {
public:
    char pad0[0x678];
    SmartData::Attribute inventory;
};

struct PartyStoredItem {
    unsigned int ownerId;
    int slot;
    int set;
};

extern unsigned int g_inventoryFlags;

class CCParty;
union CurrentEntry { unsigned int id; void* item; };

struct InventoryFlagsGuard {
    union {
        std::map<unsigned int, PartyStoredItem>::iterator found;
        unsigned int saved;
    };
    __forceinline InventoryFlagsGuard(CCParty* party, CCCreature* follower, ItemContainer* container, std::vector<void*>& list, CurrentEntry& currentEntry);
    __forceinline ~InventoryFlagsGuard() { g_inventoryFlags = saved; }
};

class CCParty {
public:
    char pad0[0x434];
    std::map<unsigned int, PartyStoredItem> storedItems;
    void ForScript_RestoreFollowerInventory(CCCreature* follower, CCPlaceable* storage);
};

__forceinline InventoryFlagsGuard::InventoryFlagsGuard(CCParty* party, CCCreature* follower, ItemContainer* container, std::vector<void*>& list, CurrentEntry& currentEntry)
{
    {
        ItemIteratorHandle it(container);
        while (Valid(it)) {
            currentEntry.id = CurrentId(it);
            std::map<unsigned int, PartyStoredItem>* m = &party->storedItems;
            if (*m->find(&found, currentEntry.id) != m->end()) {
                currentEntry.id = CurrentId(it);
                PartyStoredItem* item = &(*m)[currentEntry.id];
                unsigned int attr = follower->id.Get();
                if (item->ownerId == attr) {
                    currentEntry.item = Current(it);
                    list.push_back(currentEntry.item);
                }
            }
            Next(it);
        }
    }
    saved = g_inventoryFlags;
    g_inventoryFlags |= 0x100;
}

// FUNCTION: 0x00639290
void CCParty::ForScript_RestoreFollowerInventory(CCCreature* follower, CCPlaceable* storage)
{
    if (follower && storage) {
        struct {
            SmartData::Attribute* source;
            ItemLocation* destination;
            SmartData::Attribute* target;
        } locations;
        locations.source = &storage->inventory;
        ItemContainer* container = locations.source->GetValue<ItemContainer>();
        locations.target = &follower->equipment;
        locations.destination = locations.target->GetValue<ItemLocation>();
        CurrentEntry currentEntry;
        std::vector<void*> list(0);
        InventoryFlagsGuard guard(this, follower, container, list, currentEntry);
        for (unsigned int u = 0; u < list.Size(); ++u) {
            CCItem* current = static_cast<CCItem*>(list[u]);
            currentEntry.id = current->id.Get();
            PartyStoredItem* item = &storedItems[currentEntry.id];
            ItemLocationKey position;
            position.tail.slot = item->slot;
            position.tail.set = item->set;
            ItemLocation::MoveItemTo(current, locations.destination, &position);
        }
        locations.source->NotifyObservers();
        locations.target->NotifyObservers();
    }
}
