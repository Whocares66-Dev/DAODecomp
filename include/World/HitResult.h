#pragma once
// World::HitResult (sizeof 0x30, 16-aligned: the camera's pull-in sweep keeps one on the stack and the constructor
// 0x00648B10 sets it up): the answer of World::SweepCapsuleNearest. Offsets 0x0..0x1C from the constructor and the
// callers; 0x20..0x2F are read but not named by any matched file (the draft merged `flags` at +0x24).
#include <stddef.h>
namespace World {
__declspec(align(16)) class HitResult {
public:
    HitResult();  // 0x00648B10
    float unk0;  // +0x0 (zeroed as a float)
    float unk4;  // +0x4
    float unk8;  // +0x8
    int unkC;  // +0xC
    int type;  // +0x10 (constructor: 0)
    int id;  // +0x14 (constructor: -1)
    char unk18;  // +0x18 (constructor: 0)
    int unk1C;  // +0x1C (constructor: 0)
    int unk20;  // +0x20
    int flags;  // +0x24
    int unk28[2];  // +0x28
};
}
typedef char World__HitResult_size_0x30[sizeof(World::HitResult) == 0x30 ? 1 : -1];
typedef char World__HitResult_off_id[offsetof(World::HitResult, id) == 0x14 ? 1 : -1];
typedef char World__HitResult_off_unk1C[offsetof(World::HitResult, unk1C) == 0x1C ? 1 : -1];
