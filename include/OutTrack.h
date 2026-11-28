#pragma once

#include <stddef.h>

namespace Animation
{
class ModelAnimationNode;
}

// ModelAnimation::BindTracks (0x008164C0) writes the pointer and clears the
// cache in 8-byte steps. BlendTreeRotation (0x00544700) reads both fields.
class OutTrack
{
  public:
    Animation::ModelAnimationNode *keys;
    unsigned short cache;
    char pad06[2];
};
typedef char OutTrack_size_check[sizeof(OutTrack) == 8 ? 1 : -1];
typedef char OutTrack_cache_offset_check[offsetof(OutTrack, cache) == 4 ? 1 : -1];
