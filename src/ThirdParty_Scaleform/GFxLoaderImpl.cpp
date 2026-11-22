#include "../../include/GFxLoaderImpl.h"



class GLock { public: ~GLock(); };

void __fastcall FUN_009135f0(void*) throw();

// From src/ThirdParty_Scaleform/0x00914340_FUN_00914340.cpp
// FUNCTION: 0x00914340
GFxLoaderImpl::~GFxLoaderImpl() throw() {
    FUN_009135f0(this);
    ((GLock*)&unk2C)->GLock::~GLock();
    if (unk20) ((void (__fastcall *)(void*, int))unk20[2][1])(unk20, 0);
    if (unk1C) ((void (__fastcall *)(void*, int))unk1C[2][1])(unk1C, 0);
}

// From src/ThirdParty_Scaleform/0x009143C0_FUN_009143C0.cpp
// FUNCTION: 0x009143C0
void* GFxLoaderImpl::GetState()
{
    if (unk1C != 0) {
        return (char*)unk1C + 16;
    }
    return 0;
}

// FUNCTION: 0x009143A0 [thunk]:GFxLoaderImpl::`vector deleting destructor'
// FUNCTION: 0x009143B0 [thunk]:GFxLoaderImpl::`vector deleting destructor'
