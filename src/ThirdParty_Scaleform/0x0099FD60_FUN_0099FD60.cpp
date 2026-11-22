#include <stddef.h>
#include <windows.h>
#define _interlockedbittestandset crt_interlockedbittestandset
#define _interlockedbittestandreset crt_interlockedbittestandreset
#include <intrin.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "GFxFontData.h"  // verified class header (tools/adopt.py)
// The font resource header also declares compact views of its dependencies.
#define GFxFont ResourceFont
#define GFxResource FontResourceBase
#define GNewOverrideBase FontResourceNewBase
#include "GFxFontResource.h"  // verified class header (tools/adopt.py)
#undef GNewOverrideBase
#undef GFxResource
#undef GFxFont
int** __fastcall FUN_0090F280(int**);
void __fastcall FUN_00924950(int*);
struct Data { int a,b,c; int* d; float e; GFxFontResource* f; int g; };
struct Context { char pad[0x20]; Data* data; };
inline void* operator new(size_t, void* p) { return p; }
// Allocates a font resource and installs its wrapper.
// FUNCTION: 0x0099FD60
void __fastcall FUN_0099FD60(Context* self) {
 GFxFontData* p = (GFxFontData*)GMemory::Alloc(0x48);
 if (p) { p->unk4 = 0x56471e89; p->unk8 = 0x9fe1234a; p = new(p) GFxFontData; } else p = 0;
 GFxFontResource* r = (GFxFontResource*)GMemory::Alloc(0x2c);
 if (r) r = new(r) GFxFontResource((Font*)p, 0); else r = 0;
 Data* d = (Data*)GMemory::Alloc(0x1c);
 if (d) { d->a=1; d->b=0; d->c=0; FUN_0090F280(&d->d); d->e=1.0f; if(r) ((GRefCountBaseImpl*)r)->AddRef(); d->f=r; d->g=0; } else d = 0;
 if (self->data) FUN_00924950((int*)self->data);
 self->data=d;
 if(r) ((GFxResource*)r)->Release();
 if(p) ((RefOps*)p->unk8)->release(p, 0);
}

