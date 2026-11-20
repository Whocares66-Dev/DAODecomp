#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
struct Ref { int unk0; int unk4; LONG count; };
struct Callback;
struct CallbackTable { void* unk0; void (__fastcall *invoke)(Callback*, int); };
struct Callback { int unk0; int unk4; CallbackTable* unk8; };
struct Context { Callback* unk0; Ref* unk4; Ref* unk8; };
// Releases two references and invokes the optional callback.
// FUNCTION: 0x00922AE0
void __fastcall FUN_00922AE0(Context* self) {
    Ref* p = self->unk8;
    if (! (InterlockedExchangeAdd(&p->count, -1) - 1)) GMemory::Free(p);
    p = self->unk4;
    if (! (InterlockedExchangeAdd(&p->count, -1) - 1)) GMemory::Free(p);
    if (self->unk0) self->unk0->unk8->invoke(self->unk0, 0);
}

