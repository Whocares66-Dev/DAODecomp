#pragma once
// 0x1A0 bytes, embedded at SoundManager +0x130. Query copies aligned endpoints
// with movaps and advances 0x30 bytes per entry (0x00A2C814..0x00A2C834).
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "ECBase/ECDynArray.h"

class SoundOcclusionCache
{
  public:
    void Invalidate();     // 0x00A2C560
    SoundOcclusionCache(); // 0x00A2C5A0
    unsigned char Query(const Math::Vector4f *from, const Math::Vector4f *to, float *outOcclusion,
                        float *outReverb); // 0x00A2C700

    float unk0;                                              // +0x0: the constructor stores 0.0f with fstp
    ECBase::ECDynArray<Math::CollisionOutputParameter> hits; // +0x4: its count constructor 0x005D1DA0 (the constructor)

    // Only xyz is initialized. Invalidate marks each unused entry with -1.0f.
    struct Entry
    {
        Entry() : from(0.0f, 0.0f, 0.0f), to(0.0f, 0.0f, 0.0f)
        {
        }
        Math::Vector4f from; // +0x00
        Math::Vector4f to;   // +0x10
        float occlusion; // +0x20
    };
    Entry entries[8]; // +0x20
};
