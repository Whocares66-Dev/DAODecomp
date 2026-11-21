#include "../../include/GFxFontCacheManagerImpl/RenEventHandler.h"

// From src/ThirdParty_Scaleform/0x00972970_FUN_00972970.cpp
// FUNCTION: 0x00972970
void GFxFontCacheManagerImpl::RenEventHandler::FUN_00972970(void* object, int event)
{
    unk4->FUN_00972910();
    if (event == 1 && unk4->unk0 && unk4->unk0 == object) {
        void* p = unk4->unk0;
        ((void (__thiscall *)(void*, void*))(*(void***)p)[32])(p, &unk4->unkC);
        unk4->unk0 = 0;
    }
}

GFxFontCacheManagerImpl::RenEventHandler* MakeRenEventHandler() {
    return new GFxFontCacheManagerImpl::RenEventHandler;
}
