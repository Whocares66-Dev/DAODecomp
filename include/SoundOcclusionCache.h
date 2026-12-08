#pragma once
// Drafted by tools/gen_headers.py for SoundOcclusionCache: verify and fix;
// every line is from what matched files prove. sizeof 0x1A0 (structs.csv /
// matched files), 0 virtual slots own, 0 overrides.
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>

class SoundOcclusionCache
{
  public:
    void Invalidate();     // 0x00A2C560
    SoundOcclusionCache(); // 0x00A2C5A0
    unsigned char Query(float *from, float *to, float *outValue,
                        float *outFlag); // 0x00A2C700

    float unk0;                                              // +0x0: the constructor stores 0.0f with fstp
    ECBase::ECDynArray<Math::CollisionOutputParameter> hits; // +0x4: its count constructor 0x005D1DA0 (the constructor)
    char pad_0014[0xC];                                      // +0x14 nothing proves a field here
    // +0x20: eight cached queries of 0x30 bytes (the constructor zeroes from/to
    // of each at +0x20 + 0x30 * i, Invalidate 0x00A2C560 stores -1 to the
    // occlusion at +0x40 + 0x30 * i)
    struct Entry
    {
        Vector3 from; // +0x00
        char pad_0C[4];
        Vector3 to; // +0x10
        char pad_1C[4];
        float occlusion; // +0x20
        char pad_24[0xC];
    };
    Entry entries[8]; // +0x20
};
typedef char SoundOcclusionCache_off_unk0[offsetof(SoundOcclusionCache, unk0) == 0x0 ? 1 : -1];
typedef char SoundOcclusionCache_off_hits[offsetof(SoundOcclusionCache, hits) == 0x4 ? 1 : -1];
typedef char SoundOcclusionCache_off_entries[offsetof(SoundOcclusionCache, entries) == 0x20 ? 1 : -1];
typedef char SoundOcclusionCache_Entry_size[sizeof(SoundOcclusionCache::Entry) == 0x30 ? 1 : -1];
typedef char SoundOcclusionCache_size[sizeof(SoundOcclusionCache) == 0x1A0 ? 1 : -1];
