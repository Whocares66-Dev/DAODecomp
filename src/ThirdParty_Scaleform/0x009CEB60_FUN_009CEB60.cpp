#include "GFxResource.h"  // verified class header (tools/adopt.py)

struct CallbackTable { void *unk0; void (__fastcall *unk4)(void *, int); };
struct Callback { char unk0[8]; CallbackTable *unk8; };
struct Data { unsigned char flags; char pad1[3]; Callback *callback; int unk8; GFxResource *resource; };
// Releases the callback and resource held by the record when applicable.
// FUNCTION: 0x009CEB60
void __fastcall FUN_009CEB60(Data *p)
{
    if (p->flags & 0x10) {
        Callback *callback = p->callback;
        if (callback) callback->unk8->unk4(callback, 0);
    }
    if (!p->unk8 && p->resource)
        p->resource->Release();
}
