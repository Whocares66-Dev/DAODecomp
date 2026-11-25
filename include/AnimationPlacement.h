#pragma once
// Drafted by tools/gen_headers.py for AnimationPlacement: verify and fix; every line is from what matched files prove.
// sizeof 0x2C (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
class Vec3f;

class AnimationPlacement {
public:
    AnimationPlacement();  // 0x007A23F0

    char unk0;  // +0x0
    char unk1;  // +0x1
    char pad_0002[0xE];  // +0x2 nothing proves a field here
    char pos[12];  // +0x10, type Vec3f has no real header yet: bytes
    float unk1C;  // +0x1C
    float unk20;  // +0x20
    float unk24;  // +0x24
    bool unk28;  // +0x28
    char pad_0029[0x3];  // +0x29 to the end, nothing proves a field
};
typedef char AnimationPlacement_off_unk0[offsetof(AnimationPlacement, unk0) == 0x0 ? 1 : -1];
typedef char AnimationPlacement_off_unk1[offsetof(AnimationPlacement, unk1) == 0x1 ? 1 : -1];
typedef char AnimationPlacement_off_pos[offsetof(AnimationPlacement, pos) == 0x10 ? 1 : -1];
typedef char AnimationPlacement_off_unk1C[offsetof(AnimationPlacement, unk1C) == 0x1C ? 1 : -1];
typedef char AnimationPlacement_off_unk20[offsetof(AnimationPlacement, unk20) == 0x20 ? 1 : -1];
typedef char AnimationPlacement_off_unk24[offsetof(AnimationPlacement, unk24) == 0x24 ? 1 : -1];
typedef char AnimationPlacement_off_unk28[offsetof(AnimationPlacement, unk28) == 0x28 ? 1 : -1];
typedef char AnimationPlacement_size[sizeof(AnimationPlacement) == 0x2C ? 1 : -1];
