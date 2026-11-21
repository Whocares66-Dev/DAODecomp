#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)


struct Slot { GRefCountBaseImpl* ref; unsigned value; };
struct SlotOwner { volatile unsigned count; Slot* slots; int pad08[5]; volatile bool valid; void FUN_0090D660(GFxResource** out, unsigned index); void FUN_0091D7F0(GFxResource**, unsigned); };
// FUNCTION: 0x0090D660
void SlotOwner::FUN_0090D660(GFxResource** out, unsigned index) {
    if (valid && index < count) {
        Slot* slot = slots + index;
        if (slot->ref) slot->ref->AddRef();
        if (*out) (*out)->Release();
        *out = (GFxResource*)slot->ref;
        out[1] = (GFxResource*)slot->value;
        return;
    }
    FUN_0091D7F0(out, index);
}
