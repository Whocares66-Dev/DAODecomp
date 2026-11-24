#include "gfx/GRefCount.h"
#include "../../include/GFxResourceLib.h"
#include "../../include/GFxResourceWeakLib.h"

typedef void (__fastcall *WeakRelease)(GFxResourceWeakLib*, int);
struct WeakStorage { int unk0, unk4; WeakRelease* unk8; };

static __forceinline GFxResourceWeakLib* InitWeakStorage(GFxResourceWeakLib* weak) {
    ((WeakStorage*)weak)->unk4 = 0x56471e89;
    ((WeakStorage*)weak)->unk8 = (WeakRelease*)0x9fe1234a;
    return weak;
}

// FUNCTION: 0x0090C1D0
GFxResourceLib::GFxResourceLib() throw() {
    _ReadWriteBarrier();
    unk14 = 0;
    SetRefCountMode(1);
    GFxResourceWeakLib* weak = (GFxResourceWeakLib*)GMemory::Alloc(0x2c);
    unk10 = weak ? ::new(InitWeakStorage(weak)) GFxResourceWeakLib((int)this) : 0;
}
// FUNCTION: 0x0090C220
GFxResourceLib::~GFxResourceLib() throw() {
    if (unk10) {
        FUN_0090C070(unk10);
        ((WeakStorage*)unk10)->unk8[1](unk10, 0);
    }
}
