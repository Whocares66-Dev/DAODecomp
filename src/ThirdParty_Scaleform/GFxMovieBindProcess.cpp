#include "../../include/GFxMovieBindProcess.h"

// From src/ThirdParty_Scaleform/0x00917B60_FUN_00917B60.cpp
// FUNCTION: 0x00917B60
GFxMovieBindProcess::GFxMovieBindProcess(int a, Input* b, int c) throw() : GFxLoaderTask(reinterpret_cast<UnkOwner*>(a), 0x20003) {
    unk1C = 0;
    unk20 = 0x90000;
    Ref* ref = b->ref;
    if (ref) ref->vt->addRef(ref);
    unk24 = b->ref;
    unk30 = c;
    unk28 = unk24->resource;
    unk2C = (unk28->f38() >> 4) & 1;
}

// From src/ThirdParty_Scaleform/0x00917BD0_FUN_00917BD0.cpp
// FUNCTION: 0x00917BD0
void GFxMovieBindProcess::vf08(char param) {
    FUN_009173F0_owner* p = task;
    if (p != 0) {
        if (param != 0) {
            p->flag = 1;
            return;
        }
        p->FUN_009173F0(3);
    }
}

// From src/ThirdParty_Scaleform/0x00917C00_FUN_00917C00.cpp
// FUNCTION: 0x00917C00
GFxMovieBindProcess::~GFxMovieBindProcess() throw() {
    FUN_009173F0_owner* p = unk24;
    if (p) {
        if (p->unk6C == 1) unk24->FUN_009173F0(3);
        p = unk24; if (p) ((void (__fastcall *)(FUN_009173F0_owner*, int))p->unk8[1])(p, 0);
        unk24 = 0;
    }
    p = unk24; if (p) ((void (__fastcall *)(FUN_009173F0_owner*, int))p->unk8[1])(p, 0);
}

// From src/ThirdParty_Scaleform/0x0091D2B0_FUN_0091D2B0.cpp
// FUNCTION: 0x0091D2B0
void GFxMovieBindProcess::vfunction2_for_GFxLoaderTask() {
    int r;
    do {
        r = FUN_0091C8D0();
    } while (r == 1);
}

