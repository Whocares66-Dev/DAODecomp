#pragma once
// Drafted by tools/gen_headers.py for SoundOcclusionCache: verify and fix; every line is from what matched files prove.
// sizeof 0x1A0 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "Math/CollisionOutputParameter.h"
#include <vector>
#include <stddef.h>

class SoundOcclusionCache {
public:
    void Invalidate();  // 0x00A2C560
    SoundOcclusionCache();  // 0x00A2C5A0
    unsigned char Query(float *from, float *to, float *outValue, int *outFlag);  // 0x00A2C700

    int unk0;  // +0x0
    std::vector<Math::CollisionOutputParameter> hits;  // +0x4
    char pad_0014[0xC];  // +0x14 nothing proves a field here
    char entries[32];  // +0x20, type SoundOcclusionCache::Entry[8] has no real header yet: bytes
    float occlusion0;  // +0x40
    char pad_0044[0x2C];  // +0x44 nothing proves a field here
    float occlusion1;  // +0x70
    char pad_0074[0x2C];  // +0x74 nothing proves a field here
    float occlusion2;  // +0xA0
    char pad_00A4[0x2C];  // +0xA4 nothing proves a field here
    float occlusion3;  // +0xD0
    char pad_00D4[0x2C];  // +0xD4 nothing proves a field here
    float occlusion4;  // +0x100
    char pad_0104[0x2C];  // +0x104 nothing proves a field here
    float occlusion5;  // +0x130
    char pad_0134[0x2C];  // +0x134 nothing proves a field here
    float occlusion6;  // +0x160
    char pad_0164[0x2C];  // +0x164 nothing proves a field here
    float occlusion7;  // +0x190
    char pad_0194[0xC];  // +0x194 to the end, nothing proves a field
};
typedef char SoundOcclusionCache_off_unk0[offsetof(SoundOcclusionCache, unk0) == 0x0 ? 1 : -1];
typedef char SoundOcclusionCache_off_hits[offsetof(SoundOcclusionCache, hits) == 0x4 ? 1 : -1];
typedef char SoundOcclusionCache_off_entries[offsetof(SoundOcclusionCache, entries) == 0x20 ? 1 : -1];
typedef char SoundOcclusionCache_off_occlusion0[offsetof(SoundOcclusionCache, occlusion0) == 0x40 ? 1 : -1];
typedef char SoundOcclusionCache_off_occlusion1[offsetof(SoundOcclusionCache, occlusion1) == 0x70 ? 1 : -1];
typedef char SoundOcclusionCache_off_occlusion2[offsetof(SoundOcclusionCache, occlusion2) == 0xA0 ? 1 : -1];
typedef char SoundOcclusionCache_off_occlusion3[offsetof(SoundOcclusionCache, occlusion3) == 0xD0 ? 1 : -1];
typedef char SoundOcclusionCache_off_occlusion4[offsetof(SoundOcclusionCache, occlusion4) == 0x100 ? 1 : -1];
typedef char SoundOcclusionCache_off_occlusion5[offsetof(SoundOcclusionCache, occlusion5) == 0x130 ? 1 : -1];
typedef char SoundOcclusionCache_off_occlusion6[offsetof(SoundOcclusionCache, occlusion6) == 0x160 ? 1 : -1];
typedef char SoundOcclusionCache_off_occlusion7[offsetof(SoundOcclusionCache, occlusion7) == 0x190 ? 1 : -1];
typedef char SoundOcclusionCache_size[sizeof(SoundOcclusionCache) == 0x1A0 ? 1 : -1];
