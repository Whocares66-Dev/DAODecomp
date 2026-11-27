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
