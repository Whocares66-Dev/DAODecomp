// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslUnknown_00442DD0.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/DebugImpl.h"
#include "ServiceHubImpl.h"
#include "Fesl/DefaultConnectionManager.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

void *__cdecl FUN_0041CDD0(unsigned, const char *, int);
void __cdecl FUN_0041CDE0(void *, int);

bool DAT_00C1D9FC = false;
bool DAT_00C1D9FD = false;
Fesl::AllocatorImpl *DAT_00C1D9E0 = 0;

// FUNCTION: 0x0041CB70 Fesl::AllocatorImpl::`scalar deleting destructor'

// FUNCTION: 0x0041CD80
void *Fesl::AllocatorImpl::vf07_Allocate(unsigned size, int flags)
{
    if (!pAllocFn)
        return 0;
    return pAllocFn(size, "", flags);
}

// FUNCTION: 0x0041CDB0
void Fesl::AllocatorImpl::vf08_Free(void *p, int flags)
{
    if (pFreeFn && p)
        pFreeFn(p, flags);
}

// Returns the allocator unchanged when it is copied.
// FUNCTION: 0x0041CE70
Fesl::InlinePtrVector::Allocator *Fesl::InlinePtrVector::Allocator::Init(const void *)
{
    return this;
}

// FUNCTION: 0x00422470
Fesl::AllocatorImpl *Fesl::Allocator::GetInstance()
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
        AllocatorImpl *p;
        if (alloc)
        {
            p = static_cast<AllocatorImpl *>(alloc(sizeof(AllocatorImpl), "AllocatorImpl::Init", 0));
            if (p)
            {
                p->pAllocFn = alloc;
                p->pFreeFn = freeFn;
                ::new (p) AllocatorImpl;
                DAT_00C1D9E0 = p;
                return;
            }
        }
        else
        {
            p = static_cast<AllocatorImpl *>(malloc(sizeof(AllocatorImpl)));
            if (p)
            {
                p->pAllocFn = FUN_0041CDD0;
                p->pFreeFn = FUN_0041CDE0;
                ::new (p) AllocatorImpl;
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
    Fesl::DefaultConnectionManager::FUN_00434FD0();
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

// FUNCTION: 0x0042C040
void FUN_0042C040(Fesl::Allocator::AllocFn allocFn, Fesl::Allocator::FreeFn freeFn)
{
    Fesl::Allocator::Init(allocFn, freeFn);
}

// Folded virtual methods on Fesl::AllocatorImpl.
void Fesl::AllocatorImpl::SetAllocFunction(void *(__cdecl *allocFn)(unsigned size, const char *what, int flags))
{
    pAllocFn = allocFn;
}

void Fesl::AllocatorImpl::SetFreeFunction(void(__cdecl *freeFn)(void *p, int flags))
{
    pFreeFn = freeFn;
}

int Fesl::AllocatorImpl::vf03()
{
    return 0;
}

int Fesl::AllocatorImpl::vf04()
{
    return 0;
}

void Fesl::AllocatorImpl::vf05(int)
{
}

void Fesl::AllocatorImpl::vf06(int)
{
}
