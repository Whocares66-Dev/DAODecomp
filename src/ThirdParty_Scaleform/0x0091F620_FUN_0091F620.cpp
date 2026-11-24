#include <new>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxLoadStates.h"  // verified class header (tools/adopt.py)
#include "GFxMovieDefBindStates.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct GRefCountBaseImplVtable { void (__thiscall *add)(GRefCountBaseImpl*); void (__fastcall *release)(GRefCountBaseImpl*, int); };
#define OPS(p) ((GRefCountBaseImplVtable*)(p)->GRefCountBaseImpl::pRefCountImpl)
#define COPY_FIELD(x) { GRefCountBaseImpl* p = source->x.p; if (p) OPS(p)->add(p); if (result->x.p) OPS(result->x.p)->release(result->x.p, 0); result->x.p = source->x.p; }
// Copies the load states while cloning the bind states.
// FUNCTION: 0x0091F620
GFxLoadStates* __fastcall FUN_0091F620(GFxLoadStates* source) {
 void* a = GMemory::Alloc(sizeof(GFxMovieDefBindStates));
 GFxMovieDefBindStates* bind;
 if (a) { ((GRefCountBaseImpl*)a)->RefCount = GFC_REFCOUNT_KEY1; ((GRefCountBaseImpl*)a)->pRefCountImpl = (GRefCountImpl*)UPInt(GFC_REFCOUNT_KEY2); bind = ::new(a) GFxMovieDefBindStates(*source->unk10.p); } else bind = 0;
 void* b = GMemory::Alloc(sizeof(GFxLoadStates));
 GFxLoadStates* result;
 if (b) {
  ((GRefCountBaseImpl*)b)->RefCount = GFC_REFCOUNT_KEY1; ((GRefCountBaseImpl*)b)->pRefCountImpl = (GRefCountImpl*)UPInt(GFC_REFCOUNT_KEY2);
  result = ::new(b) GFxLoadStates;
 } else result = 0;
 if (result) {
   if (bind) { GRefCountBaseImplVtable* ops = OPS(bind); _ReadWriteBarrier(); ops->add(bind); }
   if (result->unk10.p) OPS(result->unk10.p)->release(result->unk10.p, 0);
   result->unk10.p = bind;
   COPY_FIELD(unk3C); COPY_FIELD(unk14); COPY_FIELD(unk1C); COPY_FIELD(unk20); COPY_FIELD(unk24); COPY_FIELD(unk18); COPY_FIELD(unk38); COPY_FIELD(unk2C); COPY_FIELD(unk30); COPY_FIELD(unk34); COPY_FIELD(unk28);
  }
 if (bind) OPS(bind)->release(bind, 0);
 return result;
}

