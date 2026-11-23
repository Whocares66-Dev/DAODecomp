#include <windows.h>
#include "ItemIteratorHandle.h"
#include "ItemIteratorImpl.h"

namespace SmartData {
template<class T> class Attribute {
public:
    int unk0[4];
    T Get();
};
}

class Money {
public:
    char pad0[0x90];
    SmartData::Attribute<int> total;
    void Subtract(int amount);
};

class Inventory {
public:
    char pad0[0x28];
    SmartData::Attribute<Money*> money;
};

class Equipment {
public:
    int GetSetCount();
};

class CCItem {
public:
    char pad0[0x4b0];
    unsigned char unk4B0;
    static bool CreateItemsFromTemplate(void*, void*, int, void*);
};

__forceinline bool IteratorValid(const ItemIteratorHandle& it) { return it.handle ? ((ItemIteratorImpl*)it.handle)->IsValidBool() : false; }
__forceinline CCItem* IteratorCurrent(const ItemIteratorHandle& it) { return it.handle ? ((ItemIteratorImpl*)it.handle)->Current() : 0; }
__forceinline void IteratorNext(const ItemIteratorHandle& it) { if (it.handle) ((ItemIteratorImpl*)it.handle)->Next(); }

#include "ItemPossessor.h"

class CResRef {
public:
    int pad0[16]; char unk40;
    CResRef* FromWideCString(unsigned short* name);
};

namespace std {
template<class T> class vector {
public:
    int pad0[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

extern int g_emptyString;

class CCObject { public: virtual ~CCObject(); char pad4[0x440-4]; };
class CCPlaceable : public CCObject, public ItemPossessor {
public:
    char pad444[0x678-0x444];
    SmartData::Attribute<ItemLocation*> inventory;
};

class CCCreature {
public:
    char pad0[0xbe0];
    SmartData::Attribute<Equipment*> equipment;   // 0xBE0
    SmartData::Attribute<Inventory*> inventory;   // 0xBF0
    void DestroyMadeAmmo(int weaponSet);
    void MoveLootToBag(CCPlaceable* bag);
};

// FUNCTION: 0x006B9620
void CCCreature::MoveLootToBag(CCPlaceable* bag)
{
    SmartData::Attribute<Equipment*>* equipmentAttribute = &equipment;
    unsigned int weaponSet = 0;
    unsigned int count = (unsigned int)equipmentAttribute->Get()->GetSetCount();
    if (count > 0)
    {
        do
        {
            DestroyMadeAmmo(weaponSet);
            weaponSet = weaponSet + 1;
            count = (unsigned int)equipmentAttribute->Get()->GetSetCount();
        } while (weaponSet < count);
    }

    SmartData::Attribute<Inventory*>* inventoryAttribute = &inventory;
    {
        ItemIteratorHandle it1((ItemContainer*)inventoryAttribute->Get());
        while (IteratorValid(it1)) {
            if (IteratorCurrent(it1) && IteratorCurrent(it1)->unk4B0) {
                CCItem* item = IteratorCurrent(it1);
                ItemLocation* dest = bag->inventory.Get();
                ItemLocation::MoveItemFindingPlace(item, dest);
            }
            IteratorNext(it1);
        }
    }
    {
        // Preserve separate storage for the equipment iterator.
        struct { int : 32; ItemIteratorHandle iterator; } scope = {(ItemContainer*)equipment.Get()};
        ItemIteratorHandle& it2 = scope.iterator;
        while (IteratorValid(it2)) {
            if (IteratorCurrent(it2) && IteratorCurrent(it2)->unk4B0) {
                CCItem* item = IteratorCurrent(it2);
                ItemLocation* dest = bag->inventory.Get();
                ItemLocation::MoveItemFindingPlace(item, dest);
            }
            IteratorNext(it2);
        }
    }

    std::vector<void*> vec(0);
    int total = inventoryAttribute->Get()->money.Get()->total.Get();
    if (total > 0)
    {
        bool made;
        { CResRef r;
        r.FromWideCString((unsigned short*)L"gen_im_copper.uti");
        made = CCItem::CreateItemsFromTemplate(&r, &g_emptyString, total, &vec); }
        if (made)
        {
            bag->MoveItemListIn(&vec);
            inventoryAttribute->Get()->money.Get()->Subtract(total);
        }
    }
}

