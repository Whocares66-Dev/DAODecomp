#include <intrin.h>
#include <new>
namespace GMemory { void* __stdcall Alloc(unsigned int); }
struct GRefCountBaseImpl;
struct GRefCountBaseImplVtable { void (__thiscall *add)(GRefCountBaseImpl*); void (__fastcall *release)(GRefCountBaseImpl*, int); };
struct GRefCountBaseImpl { int unk0; int unk4; GRefCountBaseImplVtable* unk8; };
struct GFxMovieDefBindStates : GRefCountBaseImpl { GFxMovieDefBindStates(const GFxMovieDefBindStates&) throw(); };
struct GFxLoadStates : GRefCountBaseImpl {
 int unkC;
 GFxMovieDefBindStates* unk10;
 GRefCountBaseImpl *unk14,*unk18,*unk1C,*unk20,*unk24,*unk28,*unk2C,*unk30,*unk34,*unk38,*unk3C;
 GFxLoadStates() throw();
 GFxLoadStates* FUN_0091F620();
};
#define COPY_FIELD(x) { GRefCountBaseImpl* p = x; if (p) p->unk8->add(p); if (result->x) result->x->unk8->release(result->x, 0); result->x = x; }
// Copies the load states while cloning the bind states.
// FUNCTION: 0x0091F620
GFxLoadStates* GFxLoadStates::FUN_0091F620() {
 void* a = GMemory::Alloc(0x30);
 GFxMovieDefBindStates* bind;
 if (a) { ((GRefCountBaseImpl*)a)->unk4 = 0x56471e89; ((GRefCountBaseImpl*)a)->unk8 = (GRefCountBaseImplVtable*)0x9fe1234a; bind = new(a) GFxMovieDefBindStates(*unk10); } else bind = 0;
 void* b = GMemory::Alloc(0x54);
 GFxLoadStates* result;
 if (b) {
  ((GRefCountBaseImpl*)b)->unk4 = 0x56471e89; ((GRefCountBaseImpl*)b)->unk8 = (GRefCountBaseImplVtable*)0x9fe1234a;
  result = new(b) GFxLoadStates;
 } else result = 0;
 if (result) {
   if (bind) { GRefCountBaseImplVtable* ops = bind->unk8; _ReadWriteBarrier(); ops->add(bind); }
   if (result->unk10) result->unk10->unk8->release(result->unk10, 0);
   result->unk10 = bind;
   COPY_FIELD(unk3C); COPY_FIELD(unk14); COPY_FIELD(unk1C); COPY_FIELD(unk20); COPY_FIELD(unk24); COPY_FIELD(unk18); COPY_FIELD(unk38); COPY_FIELD(unk2C); COPY_FIELD(unk30); COPY_FIELD(unk34); COPY_FIELD(unk28);
  }
 if (bind) bind->unk8->release(bind, 0);
 return result;
}






