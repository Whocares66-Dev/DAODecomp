#include "GFxTask.h"

// From src/ThirdParty_Scaleform/0x0094DFB0_FUN_0094DFB0.cpp
// FUNCTION: 0x0094DFB0
void GFxTaskExt::FUN_0094DFB0()
{
    Ref *r = unk24;
    if (Dec(r) == 0)
        GMemory::Free(r);
    r = unk20;
    if (Dec(r) == 0)
        GMemory::Free(r);
    r = unk1C;
    if (Dec(r) == 0)
        GMemory::Free(r);
    if (unk18)
        unk18->unk8->unk4(unk18, 0);
    GFxTask::~GFxTask();
}

// From src/ThirdParty_Scaleform/0x0094F640_FUN_0094F640.cpp
// FUNCTION: 0x0094F640
void GFxTaskExt::FUN_0094F640()
{
    if (unk2C)
        unk2C->Release();
    Ref *p = unk28;
    if (!(InterlockedExchangeAdd(&p->count, -1) - 1))
        GMemory::Free(p);
    p = unk24;
    if (!(InterlockedExchangeAdd(&p->count, -1) - 1))
        GMemory::Free(p);
    p = unk20;
    if (!(InterlockedExchangeAdd(&p->count, -1) - 1))
        GMemory::Free(p);
    if (unk18)
        unk18->unk8->unk4(unk18, 0);
    GFxTask::~GFxTask();
}

// From src/ThirdParty_Scaleform/0x0094F9B0_FUN_0094F9B0.cpp
// FUNCTION: 0x0094F9B0
void GFxTaskExt::FUN_0094F9B0()
{
    if (unk24Object)
        unk24Object->unk8->unk4(unk24Object, 0);
    Ref *p = unk20;
    if (InterlockedExchangeAdd(&p->unk8, -1) - 1 == 0)
        GMemory::Free(p);
    p = unk1C;
    if (InterlockedExchangeAdd(&p->unk8, -1) - 1 == 0)
        GMemory::Free(p);
    if (unk18)
        unk18->unk8->unk4(unk18, 0);
    this->GFxTask::~GFxTask();
}
