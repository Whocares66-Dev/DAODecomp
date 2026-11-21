#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

struct RefData { int unk0, unk4; LONG unk8; };
typedef struct {
    int unk0, unk4, unk8;
    RefData* unkC;
    float unk10;
    GRefCountBaseImpl* unk14;
    GRefCountBaseImpl* unk18;
    void* FUN_0099DE80(const void*);
} Object;
// Copies fields and increments the references held by the source object.
// FUNCTION: 0x0099DE80
void* Object::FUN_0099DE80(const void* p) {
    const Object* src = (const Object*)p;
    unk0 = 1;
    unk4 = src->unk4;
    unk8 = src->unk8;
    unkC = src->unkC;
    InterlockedExchangeAdd(&unkC->unk8, 1);
    unk10 = src->unk10;
    if (src->unk14) src->unk14->AddRef();
    unk14 = src->unk14;
    if (src->unk18) src->unk18->AddRef();
    unk18 = src->unk18;
    return this;
}
