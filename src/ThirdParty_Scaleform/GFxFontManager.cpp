#include "../../include/GFxFontManager.h"
#include <string.h>
class GMemory { public: static void __stdcall Free(void*); };
int** __fastcall FUN_0090F280(int**);

// From src/ThirdParty_Scaleform/0x0099FE30_FUN_0099FE30.cpp
// FUNCTION: 0x0099FE30
GFxFontManager::~GFxFontManager() throw() {
    _ReadWriteBarrier();
    if (unk30) unk30->FUN_00924950();
    RefCounted* p = reinterpret_cast<RefCounted*>(data.shared);
    if (InterlockedExchangeAdd(&p->unk8, -1) - 1 == 0) GMemory::Free(p);
    if (unk20) unk20->FUN_00924950();
    unk10.FUN_0099E960();
}

// From src/ThirdParty_Scaleform/0x009A0070_FUN_009A0070.cpp
// FUNCTION: 0x009A0070
GFxFontManager::GFxFontManager(GFxMovieDefImpl* movie, GFxFontManagerStates* states) throw()
{
    _ReadWriteBarrier();
    unk10.unk0 = 0;
    unk20 = 0;
    FontData* p = &data;
    FUN_0090F280(&p->shared);
    p->scale = 1.0f;
    p->mode = 4;
    memset(&unk30, 0, sizeof(unk30));
    unk10.unk4 = movie;
    unk10.unkC = states;
    unk10.unk8 = 0;
    FUN_0099FD60();
}

