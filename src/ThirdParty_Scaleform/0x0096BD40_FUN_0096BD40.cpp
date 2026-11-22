#include "GFxResource.h"  // verified class header (tools/adopt.py)
inline GFxResource::~GFxResource() {}
class GMemory { public: static void __stdcall Free(void*) throw(); };
struct Array { void* items; unsigned count; };
void __fastcall FUN_0095BA00(Array*) throw();
void __fastcall FUN_00918EF0(void*) throw();
class GFxSpriteDef : public GFxResource { public: int padC[2]; int unk14[3]; Array* unk20; unsigned unk24; unsigned unk28; void* unk2C; ~GFxSpriteDef(); virtual int vf08(); __forceinline bool Clear(); };
__forceinline bool GFxSpriteDef::Clear() {
    unsigned flags = unk28;
    unk24 = 0;
    unsigned mode = flags >> 30;
    if (mode && ((((unsigned char)(mode >> 1)) & 1) && ((flags & 0x3fffffff) > 0) || (mode & 1))) return false;
    unk28 &= 0xc0000000;
    if (unk20 != 0) GMemory::Free(unk20);
    unk20 = 0;
    return true;
}
// Destroys the sprite definition's arrays and resource data.
// FUNCTION: 0x0096BD40
GFxSpriteDef::~GFxSpriteDef() {
    unsigned i = 0;
    while (i < unk24) { FUN_0095BA00(&unk20[i]); ++i; }
    GMemory::Free(unk2C);
    if (!Clear()) {
        if (unk20 != 0) GMemory::Free(unk20);
    }
    FUN_00918EF0(unk14);
}
