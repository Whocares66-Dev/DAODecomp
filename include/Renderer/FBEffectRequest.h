#pragma once

#include "ECBase/ECString.h"

namespace Renderer
{
class FrameBufferEffect;

class FBEffectRequest
{
  public:
    FBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file, const ECBase::ECString &effect);
    __forceinline ~FBEffectRequest()
    {
    }
    FrameBufferEffect *owner; // +0x0 own, 1 files
    ECBase::ECString file;    // +0x4 own, 1 files
    ECBase::ECString effect;  // +0x20 own, 1 files
};
} // namespace Renderer
