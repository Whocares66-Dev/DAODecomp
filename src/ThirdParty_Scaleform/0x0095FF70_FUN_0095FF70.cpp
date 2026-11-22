#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResource.h"  // verified class header (tools/adopt.py)


struct ResourceData {
    char pad[16];
    int unk10;
    GFxResource* unk14;
    float unk18, unk1C, unk20, unk24, unk28, unk2C;
};
// Copies a resource reference and its associated float values.
// FUNCTION: 0x0095FF70
ResourceData* __fastcall FUN_0095FF70(ResourceData* self, void*, const ResourceData* other) {
    if (!other->unk10 && other->unk14) reinterpret_cast<GRefCountBaseImpl*>(other->unk14)->AddRef();
    if (!self->unk10 && self->unk14) self->unk14->Release();
    self->unk10 = other->unk10;
    self->unk14 = other->unk14;
    float a = other->unk1C, b = other->unk20, c = other->unk24;
    self->unk18 = other->unk18;
    self->unk1C = a; self->unk20 = b; self->unk24 = c;
    float d = other->unk2C;
    self->unk28 = other->unk28; self->unk2C = d;
    return self;
}
