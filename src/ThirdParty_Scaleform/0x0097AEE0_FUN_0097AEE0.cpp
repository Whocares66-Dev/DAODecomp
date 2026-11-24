#include "gfx/GRefCount.h"
#include "GFxImageFileInfoKeyData.h"
#include "GFxResourceData/DataInterface.h"
extern char DAT_00C19848;
struct KeyVtable { void* unk0; void (__fastcall *unk4)(GFxImageFileInfoKeyData*, int); };
// Creates resource data for image file information.
// FUNCTION: 0x0097AEE0
GFxResourceData* FUN_0097AEE0(GFxResourceData* out, int a, int b, int c) {
    GFxImageFileInfoKeyData* mem = (GFxImageFileInfoKeyData*)GMemory::Alloc(0x1c);
    GFxImageFileInfoKeyData* p;
    if (mem) {
        GRefCountBaseImpl::InitNewRefCountMem(mem);
        p = ::new(mem) GFxImageFileInfoKeyData((Ref*)a,(Ref*)b,(Ref*)c);
    } else p = 0;
    GFxResourceData::DataInterface* iface = (GFxResourceData::DataInterface*)&DAT_00C19848;
    out->GFxResourceData::GFxResourceData(iface, p);
    if (p) p->Release();
    return out;
}

