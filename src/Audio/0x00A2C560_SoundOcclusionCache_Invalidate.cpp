// Candidate for 0x00A2C560 SoundOcclusionCache::Invalidate.

#include "SoundOcclusionCache.h"

// FUNCTION: 0x00A2C560
void SoundOcclusionCache::Invalidate()
{
    occlusion0 = -1.0f;
    occlusion1 = -1.0f;
    occlusion2 = -1.0f;
    occlusion3 = -1.0f;
    occlusion4 = -1.0f;
    occlusion5 = -1.0f;
    occlusion6 = -1.0f;
    occlusion7 = -1.0f;
}
