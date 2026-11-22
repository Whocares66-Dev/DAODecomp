#include <intrin.h>
#define STDWSTRING_GS_BUFFER
#include "ItemMove.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
// ItemMove.h exposes only ItemLocation's static helper. These concrete
// locations use the RemoveByTag virtual at slot 3.
class Inventory : public ItemLocation {
public:
    virtual ~Inventory();
    virtual void unk4();
    virtual void unk8();
    virtual ItemMove RemoveByTag(void* tag, int count);
};
class Equipment : public ItemLocation {
public:
    virtual ~Equipment();
    virtual void unk4();
    virtual void unk8();
    virtual ItemMove RemoveByTag(void* tag, int count);
};
class Stub {
public:
    ItemLocation** GetAddress_0xC();
};
__declspec(noinline) ItemLocation** Stub::GetAddress_0xC() { return (ItemLocation**)this; }
class CCCreature {
public:
    char pad0[0x7a0];
    Stub equipment;
    char pad1[0xf];
    Stub inventory;
    ItemMove TakeItemsByTag(void* tag, int n);
};
// FUNCTION: 0x006B3410
ItemMove CCCreature::TakeItemsByTag(void* tag, int n)
{
    ItemMove taken = reinterpret_cast<Inventory*>(*inventory.GetAddress_0xC())->RemoveByTag(tag, n);
    if (taken.count < n) {
        _ReadWriteBarrier();
        ItemMove rest = reinterpret_cast<Equipment*>(*equipment.GetAddress_0xC())->RemoveByTag(tag, n - taken.count);
        return rest;
    }
    return taken;
}




