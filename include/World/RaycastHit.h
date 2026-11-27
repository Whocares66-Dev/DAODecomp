#pragma once
// World::RaycastHit: the result of one world raycast (a record the ray queries fill and copy). No virtual functions. The
// copy assignment 0x0070B4F0 copies exactly these fields, so the record is at least 0x2C bytes (+0x28 is the last dword it
// writes); +0x0C, +0x19..+0x1B and anything past +0x2C are not proven (assignment skips them). What each field holds is not
// settled by the copy; no allocation proves the size, so no size assert.

#include "Math/Vector4f.h"
#include "World/HitResult.h"

namespace World {
class RaycastHit {
public:
    __forceinline RaycastHit() { reinterpret_cast<HitResult*>(this)->HitResult::HitResult(); }  // delegates to World::HitResult::HitResult
    RaycastHit(const RaycastHit& src);              // folded with operator= at 0x0070B4F0
    RaycastHit& operator=(const RaycastHit& src);  // 0x0070B4F0, ret 4: returns this

    Math::Vector4f unk0;   // +0x00 (copied as 3 floats, fld/fstp; 16-aligned, skips +0x0C)
    int unk10;             // +0x10
    int unk14;             // +0x14
    unsigned char unk18;   // +0x18
    int unk1C;             // +0x1C
    int unk20;             // +0x20
    int unk24;             // +0x24
    int unk28;             // +0x28
};
}
