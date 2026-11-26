#include "GFxResourceData/DataInterface.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)

extern int DAT_00C1B7B0;

struct CallbackTable { void *unk0; void (__fastcall *unk4)(void *, int); };
struct Callback { char unk0[8]; CallbackTable *unk8; };
struct Data { unsigned char flags; char pad1[3]; Callback *callback; int unk8; GFxResource *resource; };
// Releases the callback and resource held by the record when applicable.

struct GMatrix2D { void SetIdentity(); };
struct Arg { unsigned char* p; };
struct FUN_009CF450;
void __fastcall FUN_009CEDB0(FUN_009CF450*, Arg);
struct FUN_009CF450 {
    unsigned char unk0;
    unsigned char pad1[7];
    int unk8;
    int unkC;
    GMatrix2D matrix;
    FUN_009CF450* Init(unsigned char*);
};
// Initializes the fields and forwards the supplied pointer.

// From src/ThirdParty_Scaleform/0x009CE2C0_FUN_009CE2C0.cpp
// FUNCTION: 0x009CE2C0
void __fastcall FUN_009CE2C0(void* key, void*, GFxResourceData* out)
{
    out->GFxResourceData::GFxResourceData((GFxResourceData::DataInterface*)&DAT_00C1B7B0, key);
}

// From src/ThirdParty_Scaleform/0x009CEB60_FUN_009CEB60.cpp
// FUNCTION: 0x009CEB60
void __fastcall FUN_009CEB60(Data *p)
{
    if (p->flags & 0x10) {
        Callback *callback = p->callback;
        if (callback) callback->unk8->unk4(callback, 0);
    }
    if (!p->unk8 && p->resource)
        p->resource->Release();
}

// From src/ThirdParty_Scaleform/0x009CF450_FUN_009CF450.cpp
// FUNCTION: 0x009CF450
FUN_009CF450* FUN_009CF450::Init(unsigned char* param) {
    unk8 = 0;
    unkC = 0;
    matrix.SetIdentity();
    unk0 = 0;
    Arg a = { param };
    FUN_009CEDB0(this, a);
    return this;
}
