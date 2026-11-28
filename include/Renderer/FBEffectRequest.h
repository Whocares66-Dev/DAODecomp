#pragma once

#include "ECBase/ECString.h"

namespace Renderer
{
class FBEffectRequest
{
  public:
    FBEffectRequest(int owner, const ECBase::ECString &file, const ECBase::ECString &effect);
    __forceinline ~FBEffectRequest()
    {
    }
    int owner;               // +0x0 own, 1 files
    ECBase::ECString file;   // +0x4 own, 1 files
    ECBase::ECString effect; // +0x20 own, 1 files
};
} // namespace Renderer
