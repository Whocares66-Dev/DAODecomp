#include "SoundOcclusionCache.h"

// FUNCTION: 0x00A2C560
void SoundOcclusionCache::Invalidate()
{
    entries[0].occlusion = -1.0f;
    entries[1].occlusion = -1.0f;
    entries[2].occlusion = -1.0f;
    entries[3].occlusion = -1.0f;
    entries[4].occlusion = -1.0f;
    entries[5].occlusion = -1.0f;
    entries[6].occlusion = -1.0f;
    entries[7].occlusion = -1.0f;
}

template<> ECBase::ECDynArray<Math::CollisionOutputParameter>::ECDynArray(unsigned int);

// FUNCTION: 0x00A2C5A0
SoundOcclusionCache::SoundOcclusionCache()
    : hits(0)
{
    entries[0].from.x = 0.0f;
    entries[0].from.y = 0.0f;
    entries[0].from.z = 0.0f;
    entries[0].to.x = 0.0f;
    entries[0].to.y = 0.0f;
    entries[0].to.z = 0.0f;
    entries[1].from.x = 0.0f;
    entries[1].from.y = 0.0f;
    entries[1].from.z = 0.0f;
    entries[1].to.x = 0.0f;
    entries[1].to.y = 0.0f;
    entries[1].to.z = 0.0f;
    entries[2].from.x = 0.0f;
    entries[2].from.y = 0.0f;
    entries[2].from.z = 0.0f;
    entries[2].to.x = 0.0f;
    entries[2].to.y = 0.0f;
    entries[2].to.z = 0.0f;
    entries[3].from.x = 0.0f;
    entries[3].from.y = 0.0f;
    entries[3].from.z = 0.0f;
    entries[3].to.x = 0.0f;
    entries[3].to.y = 0.0f;
    entries[3].to.z = 0.0f;
    entries[4].from.x = 0.0f;
    entries[4].from.y = 0.0f;
    entries[4].from.z = 0.0f;
    entries[4].to.x = 0.0f;
    entries[4].to.y = 0.0f;
    entries[4].to.z = 0.0f;
    entries[5].from.x = 0.0f;
    entries[5].from.y = 0.0f;
    entries[5].from.z = 0.0f;
    entries[5].to.x = 0.0f;
    entries[5].to.y = 0.0f;
    entries[5].to.z = 0.0f;
    entries[6].from.x = 0.0f;
    entries[6].from.y = 0.0f;
    entries[6].from.z = 0.0f;
    entries[6].to.x = 0.0f;
    entries[6].to.y = 0.0f;
    entries[6].to.z = 0.0f;
    entries[7].from.x = 0.0f;
    entries[7].from.y = 0.0f;
    entries[7].from.z = 0.0f;
    entries[7].to.x = 0.0f;
    entries[7].to.y = 0.0f;
    entries[7].to.z = 0.0f;
    unk0 = 0.0f;
    hits.resize(0x30);
}
