#pragma once
#include "Animation/KeyTrack.h"
#include "Graphics/IMemoryFootprint.h"

#include <string.h>

namespace Animation
{
class ModelAnimationNode : public Graphics::IMemoryFootprint
{
  public:
    virtual ~ModelAnimationNode()
    {
    } // slot 0, 0x00815880
    virtual void GetMemoryFootprint(int *bytes,
                                    int *other); // override slot 1, matched, 0x00818640
    float *SampleRotation(float *out, unsigned short time, unsigned short *cache, const void *entry); // 0x008118D0
    ModelAnimationNode();
    void *GetKeys(); // 0x00818630 (folded; returns +0x10)
    const wchar_t *name;
    int ownsKeyData;
    int keyType;
    Animation::KeyTrack keyTrack; // +0x10, returned by GetKeys()
};
} // namespace Animation
