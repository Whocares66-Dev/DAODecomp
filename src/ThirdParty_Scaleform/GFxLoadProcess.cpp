#include "../../include/GFxLoadProcess.h"



__forceinline int zero_init() { _ReadWriteBarrier(); return 0; }

class FUN_009173F0_owner {
public:
    void FUN_009173F0(int value);
};

class GFxLoadTask {
public:
    char pad0[0x24];
    FUN_009173F0_owner* owner;
};

class GFxLoadChild {
public:
    void FUN_00917250();
};

// From src/ThirdParty_Scaleform/0x0091EE90_FUN_0091EE90.cpp
// FUNCTION: 0x0091EE90
GFxLoadProcess::GFxLoadProcess(Input* a, Owner* b, int c) throw() : GFxLoaderTask(reinterpret_cast<UnkOwner*>(b), 0x20001), unk24(zero_init()), unk28((Ref*)zero_init()) {
 unk2EC=0; unk2F0=0; unk2F4=0; unk2F8=0; unk2FC=0; unk300=0; unk304=0; unk308=0; unk30C=0;
 unk20 = b->data ? b->data->value : 0;
 Ref* ref = a->ref; if (ref) ref->vt->addRef(ref);
 if (unk28) unk28->vt->release(unk28, 0);
 unk28=a->ref; unk2B8=c; unk2C=a; unk2E8=0; unk2B4=0; unk2E4=0; _ReadWriteBarrier();
 unk2F4 = (unk2F4 & 0x3fffffff) | 0x40000000;
 unk300 = (unk300 & 0x3fffffff) | 0x40000000;
 unk30C = (unk30C & 0x3fffffff) | 0x40000000; _ReadWriteBarrier();
 unk2BC=0; unk2C0=0; unk2C4=0; unk2C8=0; unk2CC=0; unk2D0=0; unk2D8=0; unk2D4=0; unk2E0=0; unk2DC=0; unk310=0;
}

// From src/ThirdParty_Scaleform/0x0091F000_FUN_0091F000.cpp
// FUNCTION: 0x0091F000
void GFxLoadProcess::vfunction2_for_GFxLoaderTask() {
    loader->FUN_0091D370(this, unk24);
}

// From src/ThirdParty_Scaleform/0x0091F010_FUN_0091F010.cpp
// FUNCTION: 0x0091F010
void GFxLoadProcess::vf08(char p) {
    if (p != 0) {
        child->FUN_00917250();
    }
    if (task != 0 && p == 0) {
        FUN_009173F0_owner* o = task->owner;
        if (o != 0) {
            o->FUN_009173F0(3);
        }
    }
}

// FUNCTION: 0x0091EFF0 [thunk]:GFxLoadProcess::`vector deleting destructor'
