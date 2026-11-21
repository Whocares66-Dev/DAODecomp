#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct RefData { int pad[2]; LONG refs; };
struct Source { RefData* data; int unk4; GRefCountBaseImpl* unk8; };
typedef struct { int unk0; RefData* unk4; int unk8; GRefCountBaseImpl* unkC; void* FUN_00918840(Source*, int); } Context;
// Copies reference state and increments the appropriate reference counts.
// FUNCTION: 0x00918840
void* Context::FUN_00918840(Source* src, int value) {
    unk0 = value;
    unk4 = src->data;
    InterlockedExchangeAdd(&unk4->refs, 1);
    unk8 = src->unk4;
    unkC = src->unk8;
    if (!unk8 && unkC) unkC->AddRef();
    return this;
}
