#include <intrin.h>
#include "ItemMove.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)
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
    ItemMove taken = (*inventory.GetAddress_0xC())->RemoveByTag(*static_cast<const ECBase::ECString*>(tag), n);
    if (taken.count < n) {
        _ReadWriteBarrier();
        ItemMove rest = (*equipment.GetAddress_0xC())->RemoveByTag(*static_cast<const ECBase::ECString*>(tag), n - taken.count);
        return rest;
    }
    return taken;
}




