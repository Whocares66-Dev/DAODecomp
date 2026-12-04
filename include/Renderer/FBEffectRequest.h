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
    FrameBufferEffect *owner; // +0x0
    ECBase::ECString file;    // +0x4
    ECBase::ECString effect;  // +0x20
};
} // namespace Renderer
