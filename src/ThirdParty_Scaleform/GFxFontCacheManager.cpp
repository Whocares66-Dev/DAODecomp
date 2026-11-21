#include "../../include/GFxFontCacheManager.h"

inline void* operator new(unsigned int, void* p) throw() { return p; }

inline void operator delete(void*, void*) throw() {}

struct GMemory { static void* __stdcall Alloc(unsigned int size) throw(); static void __stdcall Free(void* ptr) throw();
};

// From src/ThirdParty_Scaleform/0x009746B0_FUN_009746B0.cpp
// FUNCTION: 0x009746B0
GFxFontCacheManager::GFxFontCacheManager(char flag) : GFxState(0x11)
{
    unk30 = flag;
    unk3C = 0x200;
    unk48 = 1;
    unk34 = 1.0f;
    unk40 = 0.28f;
    unk44 = 0.045f;
    void* m = GMemory::Alloc(0xa10);
    unk4C = m ? new (m) GFxFontCacheManagerImpl::RenEventHandler() : 0;
    FontCacheParams p;
    FUN_00972E80(&p);
}

// From src/ThirdParty_Scaleform/0x009778A0_FUN_009778A0.cpp
// FUNCTION: 0x009778A0
GFxFontCacheManager::~GFxFontCacheManager() { GFxFontResource::DisposeHandler* h = handler; if (h) { h->~DisposeHandler(); GMemory::Free(h); } }
