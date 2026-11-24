#include "../../include/GFxLoaderImpl.h"

void __fastcall FUN_009135f0(void*) throw();

// From src/ThirdParty_Scaleform/0x00914340_FUN_00914340.cpp
// FUNCTION: 0x00914340
GFxLoaderImpl::~GFxLoaderImpl() throw() {
    FUN_009135f0(this);
}

// From src/ThirdParty_Scaleform/0x009143C0_FUN_009143C0.cpp
// FUNCTION: 0x009143C0
GFxSharedState* GFxLoaderImpl::GetSharedImpl() const
{
    if (unk1C != 0) {
        return (GFxSharedState*)((char*)unk1C.p + 16);
    }
    return 0;
}

// FUNCTION: 0x009143A0 [thunk]:GFxLoaderImpl::`vector deleting destructor'
// FUNCTION: 0x009143B0 [thunk]:GFxLoaderImpl::`vector deleting destructor'
