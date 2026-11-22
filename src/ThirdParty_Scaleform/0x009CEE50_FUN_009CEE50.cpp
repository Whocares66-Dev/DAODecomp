#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)

struct State {
    void FUN_009CEB90(unsigned char);
    unsigned char unk0, unk1;
    char pad2[6];
    int unk8;
    GFxResource* unkC;
    float unk10[6];
};


// Initializes a resource and scales its six transform values.
// FUNCTION: 0x009CEE50
void __fastcall FUN_009CEE50(State* self, int, unsigned char flags, GFxResource* resource, const float* values)
{
    self->FUN_009CEB90(flags);
    self->unk1 = 2;
    self->unk10[0] = values[0];
    self->unk10[1] = values[1];
    self->unk10[2] = values[2];
    self->unk10[3] = values[3];
    self->unk10[4] = values[4];
    self->unk10[5] = values[5];
    self->unk10[0] *= 20.0;
    self->unk10[1] *= 20.0;
    self->unk10[2] *= 20.0;
    self->unk10[3] *= 20.0;
    self->unk10[4] *= 20.0;
    self->unk10[5] *= 20.0;
    if (resource) reinterpret_cast<GRefCountBaseImpl*>(resource)->AddRef();
    if (!self->unk8 && self->unkC) self->unkC->Release();
    self->unkC = resource;
    self->unk8 = 0;
}

