#include "../../include/GFxResourceLib.h"
// FUNCTION: 0x0090C1D0
GFxResourceLib::GFxResourceLib() throw() {
 _ReadWriteBarrier();
 unk14 = 0;
 SetRefCountMode(1);
 GFxResourceWeakLib* weak = (GFxResourceWeakLib*)GMemory::Alloc(0x2c);
 unk10 = (weak ? new (weak) GFxResourceWeakLib((int)this) : 0);
}
// FUNCTION: 0x0090C220
GFxResourceLib::~GFxResourceLib() throw() {
    if (unk10) {
        FUN_0090C070(unk10);
        unk10->unk8[1](unk10, 0);
    }
}
