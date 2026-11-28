// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Allocator.h"
#include "Fesl/TitleParameters.h"
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0042F830.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

void *__cdecl FUN_0041CDD0(unsigned, const char *, int);
void __cdecl FUN_0041CDE0(void *, int);
extern Fesl::Allocator *DAT_00C1D9E0;
extern Fesl::TitleParameters *DAT_00C1DA08;
extern const char DAT_00ADFF52;

extern Fesl::Debug *DAT_00C1D9E8;
extern Fesl::FeslUnknown_0042F830 *DAT_00C1D9E4;
extern bool DAT_00C1D9FC, DAT_00C1D9FD;
void FUN_00434FD0();

// The body is empty: the deleting destructor 0x0041CB70 only restores the
// unmodelled base's vftable before freeing.
Fesl::Allocator::~Allocator()
{
}

// FUNCTION: 0x0041CD80
void *Fesl::Allocator::vf07_Allocate(unsigned size, int flags)
{
    if (!pAllocFn)
        return 0;
    return pAllocFn(size, &DAT_00ADFF52, flags);
}

// FUNCTION: 0x0041CDB0
void Fesl::Allocator::vf08_Free(void *p, int flags)
{
    if (pFreeFn && p)
        pFreeFn(p, flags);
}

// FUNCTION: 0x00422470
Fesl::Allocator *Fesl::Allocator::GetInstance()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    return DAT_00C1D9E0;
}

// FUNCTION: 0x004269C0
void Fesl::Allocator::Shutdown()
{
    if (DAT_00C1D9E0)
    {
        if (DAT_00C1DA08)
        {
            delete DAT_00C1DA08;
            DAT_00C1DA08 = 0;
        }
        DAT_00C1D9E0->pFreeFn(DAT_00C1D9E0, 0);
        DAT_00C1D9E0 = 0;
    }
}

// FUNCTION: 0x00426A10
void Fesl::Allocator::Init(AllocFn alloc, FreeFn freeFn)
{
    if (!DAT_00C1D9E0)
    {
        Allocator *p;
        if (alloc)
        {
            p = static_cast<Allocator *>(alloc(sizeof(Allocator), "AllocatorImpl::Init", 0));
            if (p)
            {
                p->pAllocFn = alloc;
                p->pFreeFn = freeFn;
                ::new (p) Allocator;
                DAT_00C1D9E0 = p;
                return;
            }
        }
        else
        {
            p = static_cast<Allocator *>(malloc(sizeof(Allocator)));
            if (p)
            {
                p->pAllocFn = FUN_0041CDD0;
                p->pFreeFn = FUN_0041CDE0;
                ::new (p) Allocator;
                DAT_00C1D9E0 = p;
                return;
            }
        }
        DAT_00C1D9E0 = 0;
    }
}

// FUNCTION: 0x00427E20
void FUN_00427E20()
{
    FUN_00434FD0();
    if (DAT_00C1D9E4)
    {
        delete DAT_00C1D9E4;
        DAT_00C1D9E4 = 0;
    }
    if (DAT_00C1DA08)
    {
        delete DAT_00C1DA08;
        DAT_00C1DA08 = 0;
    }
    if (DAT_00C1D9FD)
    {
        if (DAT_00C1D9E8)
            delete DAT_00C1D9E8;
        DAT_00C1D9E8 = 0;
    }
    if (DAT_00C1D9FC && DAT_00C1D9E0)
    {
        if (DAT_00C1DA08)
        {
            delete DAT_00C1DA08;
            DAT_00C1DA08 = 0;
        }
        DAT_00C1D9E0->GetFreeCallback()(DAT_00C1D9E0, 0);
        DAT_00C1D9E0 = 0;
    }
}

// Allocates storage for an array of 0x5C-byte requests.
// FUNCTION: 0x0042A2D0
void *__stdcall FUN_0042A2D0(unsigned count)
{
    if (count)
    {
        unsigned size = count * 0x5C;
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            return DAT_00C1D9E0->vf07_Allocate(size, 0);
        return malloc(size);
    }
    return 0;
}

// FUNCTION: 0x0042C040
void FUN_0042C040(Fesl::Allocator::AllocFn allocFn, Fesl::Allocator::FreeFn freeFn)
{
    Fesl::Allocator::Init(allocFn, freeFn);
}
