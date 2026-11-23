#include <windows.h>
#include "../../include/GRefCountBaseImpl.h"

extern int PTR_NoOp_00bf0dc4;

class GMemory {
public:
    static void __stdcall Free(void* ptr);
};

// From src/ThirdParty_Scaleform/0x00418F90_GRefCountBaseImpl_GRefCountBaseImpl.cpp
// FUNCTION: 0x00418F90
GRefCountBaseImpl::GRefCountBaseImpl()
{
    unkC = 0;
    if (*(volatile int*)&unk4 == 0x56471e89 && unk8 == (int)0x9fe1234a) {
        unk4 = 1;
        unk8 = 0xbf0dcc;
        return;
    }
    unk4 = 0;
    unk8 = 0xbf0dc4;
}

// From src/ThirdParty_Scaleform/0x00418FD0_GRefCountBaseImpl_GRefCountBaseImpl.cpp
// FUNCTION: 0x00418FD0
GRefCountBaseImpl::GRefCountBaseImpl(GRefCountImpl* a, GRefCountImpl* b)
{
    unkC = 0;
    if (*(volatile int*)&unk4 == 0x56471e89 && unk8 == (int)0x9fe1234a) {
        unk4 = 1;
        unk8 = (int)a;
        return;
    }
    unk4 = 0;
    if (b == 0)
        b = (GRefCountImpl*)&PTR_NoOp_00bf0dc4;
    unk8 = (int)b;
}

// From src/ThirdParty_Scaleform/0x00419020_GRefCountBaseImpl_GRefCountBaseImpl.cpp
// FUNCTION: 0x00419020
GRefCountBaseImpl::~GRefCountBaseImpl() throw()
{
    int* ref = unkC;
    if (ref != 0) {
        *((char*)ref + 4) = 0;
        ref = unkC;
        --*ref;
        if (*ref == 0)
            GMemory::Free(ref);
    }
}

// From src/ThirdParty_Scaleform/0x00419040_GRefCountBaseImpl_SetRefCountMode.cpp
// FUNCTION: 0x00419040
bool GRefCountBaseImpl::SetRefCountMode(unsigned int mode)
{
    if (unk8 == 0xbf0dc4)
        return false;
    switch (mode) {
    case 1:
        unk8 = 0xbf0dd4;
        return true;
    case 0:
        unk8 = 0xbf0dcc;
        return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x00419120_GRefCountBaseImpl_AddRef.cpp
// FUNCTION: 0x00419120
void GRefCountBaseImpl::AddRef()
{
    InterlockedExchangeAdd(&refCount, 1);
}
