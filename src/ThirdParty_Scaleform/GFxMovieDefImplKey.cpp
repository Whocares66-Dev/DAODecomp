#include "../../include/GFxMovieDefImplKey.h"

namespace GMemory {
void* __stdcall Alloc(unsigned int);
}

// Concrete key interface storage, accessed through the canonical abstract base.
extern unsigned char DAT_00C17B84[];

__forceinline GFxMovieDefImplKey::GFxMovieDefImplKey(GRefCountBaseImpl* a, GRefCountBaseImpl* b) throw() : GRefCountBase<GFxMovieDefImplKey>() {
    if (a) a->AddRef();
    unk10 = a;
    if (b) { void** vt = *(void***)((char*)b + 8); ((void (__thiscall*)(void*))vt[0])(b); }
    unk14 = b;
    SetRefCountMode(1);
}

inline void* operator new(unsigned int, void* p) { return p; }

// From src/ThirdParty_Scaleform/0x00917EC0_FUN_00917EC0.cpp
// Creates resource data for a movie definition key.
// FUNCTION: 0x00917EC0
GFxResourceData* GFxMovieDefImplKey::FUN_00917EC0(GFxResourceData* out, GRefCountBaseImpl* a, GRefCountBaseImpl* b) {
    void* mem = GMemory::Alloc(0x18);
    GFxMovieDefImplKey* p;
    if (mem) {
        ((int*)mem)[1] = 0x56471e89;
        ((unsigned*)mem)[2] = 0x9fe1234a;
        p = new(mem) GFxMovieDefImplKey(a,b);
    } else p = 0;
    { void** vt = *(void***)&DAT_00C17B84; ((void (__thiscall*)(void*, void*))vt[1])(&DAT_00C17B84, p); }
    out->interfacePtr = reinterpret_cast<GFxResourceData::DataInterface*>(DAT_00C17B84);
    out->key = p;
    if (p) { void** vt = *(void***)((char*)p + 8); ((void (__fastcall*)(void*, int))vt[1])(p, 0); }
    return out;
}


