#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
class ItemMove {
public:
    ItemMove();
    ItemMove(const ItemMove& other);
    ~ItemMove();
    char pad0[0x34];
    int count;
    char pad1[0x60 - 0x38];
};
class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void unk4();
    virtual void unk8();
    virtual ItemMove TakeByTag(void* tag, int count);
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
    ItemMove taken = (*inventory.GetAddress_0xC())->TakeByTag(tag, n);
    if (taken.count < n) {
        _ReadWriteBarrier();
        ItemMove rest = (*equipment.GetAddress_0xC())->TakeByTag(tag, n - taken.count);
        return rest;
    }
    return taken;
}




